#include "camera.h"
#include "camera_v4l2.h"

#include <QDateTime>
#include <QDebug>
#include <QFileInfo>
#include <QFont>
#include <QPainter>

Camera::Camera(QObject *parent)
    : QObject(parent)
    , m_state(State_Stopped)
    , m_backend(new CameraV4L2(this))
    , m_testFrameTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
    , m_currentDevice("TEST_MODE")
    , m_useTestMode(false)
{
    // 测试帧输出频率：10fps 足够做占位和状态提示，且不会浪费太多 CPU。
    m_testFrameTimer->setInterval(100);

    // 自动重连频率：2 秒重试一次，兼顾响应速度与资源占用。
    m_reconnectTimer->setInterval(2000);

    connect(m_testFrameTimer, &QTimer::timeout,
            this, &Camera::onTestFrameTimeout);

    connect(m_reconnectTimer, &QTimer::timeout,
            this, &Camera::tryReconnectRealCamera);

    // 把真实后端输出的帧和错误，转发到包装层。
    connect(m_backend, &CameraV4L2::frameReady,
            this, &Camera::onBackendFrame);

    connect(m_backend, &CameraV4L2::fatalError,
            this, &Camera::onBackendError);
}

Camera::~Camera()
{
    stop();
}

void Camera::setState(CameraState newState)
{
    if (m_state == newState) {
        return;
    }

    m_state = newState;
    emit stateChanged(m_state);
}

QStringList Camera::buildCandidateDevices(const QString &preferredDevice) const
{
    // 候选列表策略：
    // 1. 先试用户传入的 preferredDevice；
    // 2. 再试常见的 /dev/video0 ~ /dev/video2；
    // 3. 自动去重，避免重复尝试同一节点。
    QStringList candidates;
    if (!preferredDevice.isEmpty()) {
        candidates << preferredDevice;
    }

    candidates << "/dev/video0" << "/dev/video1" << "/dev/video2";
    candidates.removeDuplicates();
    return candidates;
}

bool Camera::start(const QString &preferredDevice)
{
    qDebug() << "Camera::start called, requested device =" << preferredDevice;

    // 如果已经在运行，先完整停止，再重新起，避免保留旧状态。
    stop();

    m_preferredDevice = preferredDevice;
    setState(State_Starting);

    const QStringList candidates = buildCandidateDevices(preferredDevice);

    // 按顺序尝试真实摄像头。
    for (const QString &devicePath : candidates) {
        if (startRealCamera(devicePath)) {
            qDebug() << "Camera::start: real camera started successfully, device =" << devicePath;
            return true;
        }
    }

    // 所有真实节点都失败，则进入测试帧模式并开启自动重连。
    qDebug() << "Camera::start: all real camera candidates failed, fallback to test mode";
    startTestMode("Real camera open/start failed, fallback to test frame mode");
    return true;
}

bool Camera::startRealCamera(const QString &devicePath)
{
    qDebug() << "Camera::startRealCamera: trying device =" << devicePath;

    // 先确保后端处于干净状态。
    m_backend->release();

    // 第一步：打开并初始化设备。
    if (!m_backend->initialize(devicePath)) {
        qDebug() << "Camera::startRealCamera: initialize failed for device =" << devicePath;
        m_backend->release();
        return false;
    }

    // 第二步：设置帧率。
    // 分辨率已在 CameraV4L2::initDevice() 中完成设置，
    // 这里不再重复 setResolution，避免某些驱动返回 EBUSY。
    m_backend->setFrameRate(30);

    // 第三步：正式开始采集。
    if (!m_backend->start()) {
        qDebug() << "Camera::startRealCamera: start capture failed for device =" << devicePath;
        m_backend->release();
        return false;
    }

    // 成功后关闭测试帧与重连定时器。
    stopTestMode();
    m_reconnectTimer->stop();

    m_useTestMode = false;
    m_currentDevice = devicePath;
    setState(State_Running);

    emit switchedToRealCamera(devicePath);
    qDebug() << "Camera::startRealCamera: success, using real device =" << devicePath;
    return true;
}

void Camera::startTestMode(const QString &reason)
{
    // 如果已经在测试帧模式，就不用重复处理。
    if (!m_useTestMode) {
        qDebug() << "Camera::startTestMode:" << reason;
        emit switchedToTestMode(reason);
    }

    // 关闭真实后端，避免占用无效 fd。
    m_backend->release();

    m_useTestMode = true;
    m_currentDevice = "TEST_MODE";

    if (!m_testFrameTimer->isActive()) {
        m_testFrameTimer->start();
    }

    // 只要当前是测试帧模式，就持续尝试重连真实摄像头。
    if (!m_reconnectTimer->isActive()) {
        m_reconnectTimer->start();
    }

    // 即使是真摄像头失败，也让 UI 保持 Running，
    // 因为此时仍然能显示测试帧，界面体验更稳定。
    setState(State_Running);
}

void Camera::stopTestMode()
{
    if (m_testFrameTimer->isActive()) {
        m_testFrameTimer->stop();
    }
}

void Camera::stop()
{
    stopTestMode();
    m_reconnectTimer->stop();

    if (m_backend) {
        m_backend->release();
    }

    m_useTestMode = false;
    m_currentDevice = "TEST_MODE";
    setState(State_Stopped);
}

void Camera::onTestFrameTimeout()
{
    if (!m_useTestMode) {
        return;
    }

    emit frameCaptured(generateTestFrame());
}

void Camera::tryReconnectRealCamera()
{
    if (!m_useTestMode) {
        // 只有在测试帧模式下，才需要后台重连真实摄像头。
        return;
    }

    const QStringList candidates = buildCandidateDevices(m_preferredDevice);

    for (const QString &devicePath : candidates) {
        if (startRealCamera(devicePath)) {
            qDebug() << "Camera::tryReconnectRealCamera: reconnected to device =" << devicePath;
            return;
        }
    }
}

void Camera::onBackendFrame(const QImage &frame)
{
    // 只要收到真实后端帧，就说明当前真实采集正常。
    if (frame.isNull()) {
        return;
    }

    if (m_useTestMode) {
        // 理论上切回真实摄像头后，这里不应该还处于测试帧模式；
        // 为了稳妥，收到真实帧后再强制清一次状态。
        m_useTestMode = false;
        stopTestMode();
        m_reconnectTimer->stop();
    }

    setState(State_Running);
    emit frameCaptured(frame);
}

void Camera::onBackendError(const QString &message)
{
    // 真实后端运行中如果出现 ENODEV、DQBUF 失败、STREAMOFF 失败等，
    // 统一在这里切回测试帧，然后等待自动重连。
    qWarning() << "Camera backend error:" << message;
    emit error(message);

    startTestMode("Backend runtime error, fallback to test frame mode");
}

QImage Camera::generateTestFrame() const
{
    // 测试帧用于以下场景：
    // 1. 板子刚启动，摄像头还没插好；
    // 2. USB 摄像头热拔出；
    // 3. 摄像头运行中出现异常，等待自动重连；
    // 4. 便于你快速区分当前是真画面还是假画面。
    QImage image(640, 480, QImage::Format_RGB888);
    image.fill(QColor(18, 18, 18));

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 外框
    painter.setPen(QPen(QColor(0, 180, 0), 2));
    painter.drawRect(image.rect().adjusted(10, 10, -10, -10));

    // 十字线，方便观察画面区域。
    const int cx = image.width() / 2;
    const int cy = image.height() / 2;
    painter.drawLine(cx - 50, cy, cx + 50, cy);
    painter.drawLine(cx, cy - 50, cx, cy + 50);

    // 主标题
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(QRect(0, 120, image.width(), 40),
                     Qt::AlignHCenter | Qt::AlignVCenter,
                     "Camera Preview");

    // 状态说明
    painter.setFont(QFont("Arial", 14));
    painter.drawText(QRect(0, 170, image.width(), 30),
                     Qt::AlignHCenter | Qt::AlignVCenter,
                     "Waiting for real camera / Auto reconnecting");

    // 时间戳，方便确认帧是动态刷新的。
    painter.setPen(QColor(0, 255, 0));
    painter.setFont(QFont("Arial", 12));
    painter.drawText(QRect(0, 220, image.width(), 25),
                     Qt::AlignHCenter | Qt::AlignVCenter,
                     QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz"));

    // 当前设备提示
    painter.setPen(QColor(180, 180, 180));
    painter.drawText(QRect(0, 260, image.width(), 25),
                     Qt::AlignHCenter | Qt::AlignVCenter,
                     QString("Current backend: %1").arg(m_currentDevice));

    painter.end();
    return image;
}

