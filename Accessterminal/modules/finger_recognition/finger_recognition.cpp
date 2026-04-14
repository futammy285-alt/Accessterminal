#include "finger_recognition.h"
#include <QDebug>
#include <QTimer>
#include <QThread>

FingerRecognition::FingerRecognition(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
    , m_state(State_Idle)
    , m_registerUserId(-1)
    , m_registerFingerIndex(0)
    , m_registerStep(0)
    , m_deviceFd(-1)
    , m_pollTimer(new QTimer(this))
{
    connect(m_pollTimer, &QTimer::timeout, this, &FingerRecognition::onPollFinger);
}

FingerRecognition::~FingerRecognition()
{
    release();
}

bool FingerRecognition::initialize(const QString &port)
{
    if (m_initialized) {
        return true;
    }

    m_devicePort = port;

    // TODO: 初始化指纹模块
    // 例如: R308, FPC1020, AS608等指纹模块
    qDebug() << "FingerRecognition: Initializing on port" << port;

    // 尝试打开设备
    if (!openDevice()) {
        qDebug() << "FingerRecognition: Failed to open device, running in simulation mode";
        // 模拟模式下继续运行
    }

    // 加载已保存的指纹数据
    // TODO: 从数据库或文件加载

    m_initialized = true;
    qDebug() << "FingerRecognition: Initialized successfully";
    return true;
}

void FingerRecognition::release()
{
    if (!m_initialized) {
        return;
    }

    stopRecognition();
    closeDevice();

    // 保存指纹数据到数据库

    m_initialized = false;
    m_state = State_Idle;
    qDebug() << "FingerRecognition: Released";
}

bool FingerRecognition::openDevice()
{
    // TODO: 实际串口通信代码
    // 配置波特率、数据位、停止位等
    m_deviceFd = 1; // 模拟成功
    return true;
}

void FingerRecognition::closeDevice()
{
    if (m_deviceFd >= 0) {
        // TODO: 关闭串口
        m_deviceFd = -1;
    }
}

void FingerRecognition::startRecognition()
{
    if (!m_initialized) {
        emit stateChanged(State_Error);
        return;
    }

    m_state = State_WaitingFinger;
    emit stateChanged(m_state);

    // 启动轮询定时器
    m_pollTimer->start(100); // 100ms轮询一次

    qDebug() << "FingerRecognition: Started recognition mode";
}

void FingerRecognition::stopRecognition()
{
    m_pollTimer->stop();
    m_state = State_Idle;
    emit stateChanged(m_state);
    qDebug() << "FingerRecognition: Stopped recognition";
}

void FingerRecognition::startRegistration(int userId, const QString &userName, int fingerIndex)
{
    if (!m_initialized) {
        emit registrationCompleted(false, userId, "Module not initialized");
        return;
    }

    m_registerUserId = userId;
    m_registerUserName = userName;
    m_registerFingerIndex = fingerIndex;
    m_registerStep = 0;
    m_registerTemplates.clear();
    m_state = State_Registering;
    emit stateChanged(m_state);
    emit registrationProgress(0, 3, "Please place your finger");

    // 启动轮询
    m_pollTimer->start(100);

    qDebug() << "FingerRecognition: Started registration for" << userName << "finger" << fingerIndex;
}

void FingerRecognition::stopRegistration()
{
    m_pollTimer->stop();
    m_state = State_Idle;
    m_registerStep = 0;
    m_registerTemplates.clear();
    emit stateChanged(m_state);
}

void FingerRecognition::onPollFinger()
{
    if (!m_initialized) {
        return;
    }

    bool fingerPresent = isFingerPresent();

    if (m_state == State_WaitingFinger) {
        if (fingerPresent) {
            m_state = State_Capturing;
            emit stateChanged(m_state);
            emit fingerDetected();

            // 采集指纹
            QByteArray rawData = captureFinger();
            QByteArray templateData = extractTemplate(rawData);

            m_state = State_Processing;
            emit stateChanged(m_state);

            // 比对
            FingerRecognitionResult result = compareTemplate(templateData);

            if (result.success) {
                emit recognitionSuccess(result.userId, result.userName, result.score);
            } else {
                emit recognitionFailed();
            }

            m_state = State_WaitingFinger;
            emit stateChanged(m_state);
        }
    }
    else if (m_state == State_Registering) {
        if (fingerPresent && m_registerStep < 3) {
            // 采集当前步骤的指纹
            QByteArray rawData = captureFinger();
            QByteArray templateData = extractTemplate(rawData);
            m_registerTemplates.append(templateData);

            m_registerStep++;
            emit registrationProgress(m_registerStep, 3,
                                      QString("Step %1/3 complete, remove finger").arg(m_registerStep));

            // 等待手指离开
            while (isFingerPresent()) {
                QThread::msleep(50);
            }
            emit fingerRemoved();

            if (m_registerStep < 3) {
                emit registrationProgress(m_registerStep, 3, "Please place the same finger again");
            } else {
                // 注册完成，合并模板
                QByteArray mergedTemplate = m_registerTemplates[0]; // 简化处理
                bool success = registerFinger(m_registerUserId, m_registerUserName,
                                              m_registerFingerIndex, mergedTemplate);
                emit registrationCompleted(success, m_registerUserId,
                                           success ? "Registration successful" : "Registration failed");
                stopRegistration();
            }
        }
    }
}

bool FingerRecognition::isFingerPresent()
{
    // TODO: 实际硬件检测
    // 模拟随机检测
    static int counter = 0;
    counter++;
    return (counter % 50) == 0; // 偶尔检测到手指
}

QByteArray FingerRecognition::captureFinger()
{
    // TODO: 从指纹模块读取原始图像数据
    qDebug() << "FingerRecognition: Capturing finger...";

    // 模拟数据
    QByteArray data;
    data.resize(256 * 288); // 标准指纹图像大小
    data.fill(128);
    return data;
}

QByteArray FingerRecognition::extractTemplate(const QByteArray &rawData)
{
    // TODO: 使用指纹算法提取特征模板
    // 例如: 使用指纹模块内置算法或开源算法

    // 模拟模板
    QByteArray templateData;
    templateData.resize(512); // 标准模板大小
    templateData.fill(0);

    // 填充一些随机数据
    for (int i = 0; i < 512; ++i) {
        templateData[i] = static_cast<char>(qrand() % 256);
    }

    return templateData;
}

FingerRecognitionResult FingerRecognition::compareTemplate(const QByteArray &templateData)
{
    FingerRecognitionResult result;
    result.success = false;
    result.score = 0;

    if (m_fingerDatabase.isEmpty()) {
        return result;
    }

    // 与数据库中的所有指纹进行比对
    int maxScore = 0;
    int bestMatchId = -1;
    QString bestMatchName;
    int bestFingerIndex = 0;

    for (const FingerData &finger : m_fingerDatabase) {
        int score = calculateMatchScore(templateData, finger.templateData);
        if (score > maxScore) {
            maxScore = score;
            bestMatchId = finger.id;
            bestMatchName = finger.name;
            bestFingerIndex = finger.fingerIndex;
        }
    }

    // 阈值判断
    if (maxScore >= 60) { // 60分及格线
        result.success = true;
        result.userId = bestMatchId;
        result.userName = bestMatchName;
        result.fingerIndex = bestFingerIndex;
        result.score = maxScore;
    }

    return result;
}

int FingerRecognition::calculateMatchScore(const QByteArray &t1, const QByteArray &t2)
{
    // TODO: 使用实际的指纹比对算法
    // 计算两个模板的相似度分数

    if (t1.size() != t2.size()) {
        return 0;
    }

    // 模拟计算 - 实际项目中使用真实算法
    int matchCount = 0;
    int total = qMin(t1.size(), t2.size());

    for (int i = 0; i < total; ++i) {
        if (t1[i] == t2[i]) {
            matchCount++;
        }
    }

    // 返回0-100的分数
    int score = (matchCount * 100) / total;

    // 添加随机性模拟真实场景
    score += (qrand() % 20) - 10;
    return qBound(0, score, 100);
}

bool FingerRecognition::registerFinger(int userId, const QString &userName,
                                        int fingerIndex, const QByteArray &templateData)
{
    // 检查是否已存在
    for (const FingerData &finger : m_fingerDatabase) {
        if (finger.id == userId && finger.fingerIndex == fingerIndex) {
            qDebug() << "FingerRecognition: Finger already exists for user" << userId;
            return false;
        }
    }

    // 添加到数据库
    FingerData newFinger;
    newFinger.id = userId;
    newFinger.name = userName;
    newFinger.templateData = templateData;
    newFinger.fingerIndex = fingerIndex;
    newFinger.registerTime = QDateTime::currentDateTime();

    m_fingerDatabase.append(newFinger);

    qDebug() << "FingerRecognition: Registered finger for user" << userName << "ID" << userId;
    return true;
}

bool FingerRecognition::deleteFinger(int userId, int fingerIndex)
{
    for (int i = 0; i < m_fingerDatabase.size(); ++i) {
        if (m_fingerDatabase[i].id == userId) {
            if (fingerIndex < 0 || m_fingerDatabase[i].fingerIndex == fingerIndex) {
                m_fingerDatabase.removeAt(i);
                qDebug() << "FingerRecognition: Deleted finger for user ID" << userId;
                return true;
            }
        }
    }
    return false;
}

bool FingerRecognition::deleteAllFingers()
{
    m_fingerDatabase.clear();
    qDebug() << "FingerRecognition: Deleted all fingers";
    return true;
}

QList<FingerData> FingerRecognition::getAllFingers() const
{
    return m_fingerDatabase;
}

bool FingerRecognition::hasFinger(int userId, int fingerIndex) const
{
    for (const FingerData &finger : m_fingerDatabase) {
        if (finger.id == userId) {
            if (fingerIndex < 0 || finger.fingerIndex == fingerIndex) {
                return true;
            }
        }
    }
    return false;
}
