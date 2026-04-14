#include "camera_v4l2.h"

#include <QDebug>
#include <QFileInfo>
#include <QtGlobal>

#ifdef Q_OS_LINUX
#include <cerrno>
#include <cstring>
#endif

CameraV4L2::CameraV4L2(QObject *parent)
    : QObject(parent)
    , m_fd(-1)
    , m_devicePath("/dev/video0")
    , m_isStreaming(false)
    , m_width(640)
    , m_height(480)
    , m_frameRate(30)
    , m_captureTimer(new QTimer(this))
#ifdef Q_OS_LINUX
    , m_buffers(nullptr)
    , m_bufferCount(0)
#endif
{
    connect(m_captureTimer, &QTimer::timeout,
            this, &CameraV4L2::captureFrame);
}

CameraV4L2::~CameraV4L2()
{
    release();
}

QStringList CameraV4L2::candidateDevices(const QString &preferredDevice) const
{
    QStringList devices;
    if (!preferredDevice.isEmpty()) {
        devices << preferredDevice;
    }

    devices << "/dev/video0" << "/dev/video1" << "/dev/video2";
    devices.removeDuplicates();
    return devices;
}

bool CameraV4L2::initialize(const QString &preferredDevice)
{
#ifdef Q_OS_LINUX
    qDebug() << "CameraV4L2::initialize called, preferredDevice =" << preferredDevice;

    release();

    const QStringList devices = candidateDevices(preferredDevice);

    for (const QString &devicePath : devices) {
        if (!openDevice(devicePath)) {
            continue;
        }

        if (initDevice()) {
            qDebug() << "CameraV4L2: initialized successfully, device =" << m_devicePath;
            return true;
        }

        closeDevice();
        uninitDevice();
    }

    emit fatalError(QString("CameraV4L2: initialize failed, no usable device. preferred=%1")
                    .arg(preferredDevice));
    return false;
#else
    Q_UNUSED(preferredDevice)
    emit fatalError("CameraV4L2: Not supported on this platform");
    return false;
#endif
}

void CameraV4L2::release()
{
#ifdef Q_OS_LINUX
    stop();
    stopCapture();
    uninitDevice();
    closeDevice();
    qDebug() << "CameraV4L2::release finished, device =" << m_devicePath;
#endif
}

bool CameraV4L2::start()
{
#ifdef Q_OS_LINUX
    if (m_fd == -1) {
        emit fatalError(QString("CameraV4L2: start failed, device not initialized: %1")
                        .arg(m_devicePath));
        return false;
    }

    if (!startCapture()) {
        return false;
    }

    const int interval = qMax(1, 1000 / qMax(1, m_frameRate));
    m_captureTimer->start(interval);

    qDebug() << "CameraV4L2: started capture, device =" << m_devicePath
             << ", fps =" << m_frameRate
             << ", timer interval =" << interval << "ms";
    return true;
#else
    return false;
#endif
}

void CameraV4L2::stop()
{
    if (m_captureTimer->isActive()) {
        m_captureTimer->stop();
    }

#ifdef Q_OS_LINUX
    stopCapture();
#endif

    qDebug() << "CameraV4L2: stopped, device =" << m_devicePath;
}

bool CameraV4L2::setResolution(int width, int height)
{
    m_width = width;
    m_height = height;

#ifdef Q_OS_LINUX
    if (m_fd == -1) {
        emit fatalError(QString("CameraV4L2::setResolution failed, device not open: %1")
                        .arg(m_devicePath));
        return false;
    }

    if (m_isStreaming) {
        qWarning() << "CameraV4L2::setResolution skipped because device is streaming";
        return false;
    }

    std::memset(&m_format, 0, sizeof(m_format));
    m_format.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_format.fmt.pix.width = static_cast<unsigned int>(width);
    m_format.fmt.pix.height = static_cast<unsigned int>(height);
    m_format.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
    m_format.fmt.pix.field = V4L2_FIELD_NONE;

    if (xioctl(m_fd, VIDIOC_S_FMT, &m_format) == -1) {
        qWarning() << "CameraV4L2::setResolution failed, errno =" << errno
                   << ", message =" << strerror(errno);
        return false;
    }

    m_width = static_cast<int>(m_format.fmt.pix.width);
    m_height = static_cast<int>(m_format.fmt.pix.height);

    qDebug() << "CameraV4L2: set resolution request =" << width << "x" << height
             << ", actual =" << m_width << "x" << m_height;
    return true;
#else
    return false;
#endif
}

bool CameraV4L2::setFrameRate(int fps)
{
    m_frameRate = qMax(1, fps);

    if (m_captureTimer->isActive()) {
        const int interval = qMax(1, 1000 / m_frameRate);
        m_captureTimer->start(interval);
    }

    qDebug() << "CameraV4L2: frame rate set to" << m_frameRate << "fps";
    return true;
}

void CameraV4L2::captureFrame()
{
#ifdef Q_OS_LINUX
    if (m_fd == -1) {
        return;
    }

    readFrame();
#endif
}

#ifdef Q_OS_LINUX

int CameraV4L2::xioctl(int fd, unsigned long request, void *arg)
{
    int result = -1;
    do {
        result = ioctl(fd, request, arg);
    } while (result == -1 && errno == EINTR);
    return result;
}

bool CameraV4L2::openDevice(const QString &devicePath)
{
    m_devicePath = devicePath;

    if (!QFileInfo::exists(m_devicePath)) {
        const QString message = QString("CameraV4L2: device does not exist: %1").arg(m_devicePath);
        qWarning() << message;
        return false;
    }

    m_fd = open(m_devicePath.toLocal8Bit().constData(), O_RDWR | O_NONBLOCK, 0);
    if (m_fd == -1) {
        const QString message = QString("CameraV4L2: open failed, device=%1, errno=%2, message=%3")
                                    .arg(m_devicePath)
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        return false;
    }

    qDebug() << "CameraV4L2: opened device successfully:" << m_devicePath << ", fd =" << m_fd;
    return true;
}

bool CameraV4L2::initDevice()
{
    v4l2_capability cap;
    std::memset(&cap, 0, sizeof(cap));

    if (xioctl(m_fd, VIDIOC_QUERYCAP, &cap) == -1) {
        const QString message = QString("CameraV4L2: VIDIOC_QUERYCAP failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    qDebug() << "CameraV4L2: driver =" << reinterpret_cast<const char *>(cap.driver)
             << ", card =" << reinterpret_cast<const char *>(cap.card)
             << ", bus_info =" << reinterpret_cast<const char *>(cap.bus_info);

    if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
        emit fatalError("CameraV4L2: device does not support video capture");
        return false;
    }

    if (!(cap.capabilities & V4L2_CAP_STREAMING)) {
        emit fatalError("CameraV4L2: device does not support streaming");
        return false;
    }

    std::memset(&m_format, 0, sizeof(m_format));
    m_format.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_format.fmt.pix.width = static_cast<unsigned int>(m_width);
    m_format.fmt.pix.height = static_cast<unsigned int>(m_height);
    m_format.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
    m_format.fmt.pix.field = V4L2_FIELD_NONE;

    if (xioctl(m_fd, VIDIOC_S_FMT, &m_format) == -1) {
        const QString message = QString("CameraV4L2: VIDIOC_S_FMT failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    m_width = static_cast<int>(m_format.fmt.pix.width);
    m_height = static_cast<int>(m_format.fmt.pix.height);

    qDebug() << "CameraV4L2: actual format = width" << m_width
             << "height" << m_height
             << "pixelformat"
             << QString("0x%1").arg(m_format.fmt.pix.pixelformat, 8, 16, QLatin1Char('0')).toUpper()
             << "bytesperline" << m_format.fmt.pix.bytesperline
             << "sizeimage" << m_format.fmt.pix.sizeimage;

    std::memset(&m_reqbuf, 0, sizeof(m_reqbuf));
    m_reqbuf.count = 4;
    m_reqbuf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_reqbuf.memory = V4L2_MEMORY_MMAP;

    if (xioctl(m_fd, VIDIOC_REQBUFS, &m_reqbuf) == -1) {
        const QString message = QString("CameraV4L2: VIDIOC_REQBUFS failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    if (m_reqbuf.count < 2) {
        emit fatalError("CameraV4L2: insufficient buffer memory");
        return false;
    }

    m_bufferCount = static_cast<int>(m_reqbuf.count);
    m_buffers = new Buffer[m_bufferCount];
    std::memset(m_buffers, 0, sizeof(Buffer) * m_bufferCount);

    for (int i = 0; i < m_bufferCount; ++i) {
        v4l2_buffer buf;
        std::memset(&buf, 0, sizeof(buf));
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = static_cast<unsigned int>(i);

        if (xioctl(m_fd, VIDIOC_QUERYBUF, &buf) == -1) {
            const QString message = QString("CameraV4L2: VIDIOC_QUERYBUF failed, index=%1, errno=%2, message=%3")
                                        .arg(i)
                                        .arg(errno)
                                        .arg(strerror(errno));
            qWarning() << message;
            emit fatalError(message);
            return false;
        }

        m_buffers[i].length = buf.length;
        m_buffers[i].start = mmap(nullptr,
                                  buf.length,
                                  PROT_READ | PROT_WRITE,
                                  MAP_SHARED,
                                  m_fd,
                                  buf.m.offset);

        if (m_buffers[i].start == MAP_FAILED) {
            m_buffers[i].start = nullptr;
            const QString message = QString("CameraV4L2: mmap failed, index=%1, errno=%2, message=%3")
                                        .arg(i)
                                        .arg(errno)
                                        .arg(strerror(errno));
            qWarning() << message;
            emit fatalError(message);
            return false;
        }

        qDebug() << "CameraV4L2: mmap buffer" << i
                 << "length =" << m_buffers[i].length
                 << "addr =" << m_buffers[i].start;
    }

    return true;
}

bool CameraV4L2::startCapture()
{
    if (m_isStreaming) {
        return true;
    }

    for (int i = 0; i < m_bufferCount; ++i) {
        v4l2_buffer buf;
        std::memset(&buf, 0, sizeof(buf));
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = static_cast<unsigned int>(i);

        if (xioctl(m_fd, VIDIOC_QBUF, &buf) == -1) {
            const QString message = QString("CameraV4L2: VIDIOC_QBUF failed, index=%1, errno=%2, message=%3")
                                        .arg(i)
                                        .arg(errno)
                                        .arg(strerror(errno));
            qWarning() << message;
            emit fatalError(message);
            return false;
        }
    }

    v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (xioctl(m_fd, VIDIOC_STREAMON, &type) == -1) {
        const QString message = QString("CameraV4L2: VIDIOC_STREAMON failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    m_isStreaming = true;
    qDebug() << "CameraV4L2: stream ON, device =" << m_devicePath;
    return true;
}

bool CameraV4L2::stopCapture()
{
    if (m_fd == -1 || !m_isStreaming) {
        return true;
    }

    v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (xioctl(m_fd, VIDIOC_STREAMOFF, &type) == -1) {
        qWarning() << "CameraV4L2: VIDIOC_STREAMOFF failed, errno =" << errno
                   << ", message =" << strerror(errno);
    }

    m_isStreaming = false;
    return true;
}

void CameraV4L2::uninitDevice()
{
    if (m_buffers) {
        for (int i = 0; i < m_bufferCount; ++i) {
            if (m_buffers[i].start) {
                munmap(m_buffers[i].start, m_buffers[i].length);
                m_buffers[i].start = nullptr;
                m_buffers[i].length = 0;
            }
        }

        delete[] m_buffers;
        m_buffers = nullptr;
    }

    m_bufferCount = 0;
}

void CameraV4L2::closeDevice()
{
    if (m_fd != -1) {
        close(m_fd);
        m_fd = -1;
    }
}

QImage CameraV4L2::convertYUYVtoRGB(const unsigned char *data, int width, int height) const
{
    QImage image(width, height, QImage::Format_RGB888);

    auto clamp = [](int value) -> int {
        return qBound(0, value, 255);
    };

    for (int y = 0; y < height; ++y) {
        const unsigned char *line = data + y * width * 2;
        for (int x = 0; x < width; x += 2) {
            const int base = x * 2;
            const int y0 = line[base + 0];
            const int u  = line[base + 1];
            const int y1 = line[base + 2];
            const int v  = line[base + 3];

            const int c0 = y0 - 16;
            const int c1 = y1 - 16;
            const int d = u - 128;
            const int e = v - 128;

            int r = clamp((298 * c0 + 409 * e + 128) >> 8);
            int g = clamp((298 * c0 - 100 * d - 208 * e + 128) >> 8);
            int b = clamp((298 * c0 + 516 * d + 128) >> 8);
            image.setPixel(x, y, qRgb(r, g, b));

            if (x + 1 < width) {
                r = clamp((298 * c1 + 409 * e + 128) >> 8);
                g = clamp((298 * c1 - 100 * d - 208 * e + 128) >> 8);
                b = clamp((298 * c1 + 516 * d + 128) >> 8);
                image.setPixel(x + 1, y, qRgb(r, g, b));
            }
        }
    }

    return image;
}

bool CameraV4L2::readFrame()
{
    v4l2_buffer buf;
    std::memset(&buf, 0, sizeof(buf));
    buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    buf.memory = V4L2_MEMORY_MMAP;

    if (xioctl(m_fd, VIDIOC_DQBUF, &buf) == -1) {
        if (errno == EAGAIN) {
            return false;
        }

        const QString message = QString("CameraV4L2: VIDIOC_DQBUF failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    if (buf.index >= static_cast<unsigned int>(m_bufferCount) || !m_buffers[buf.index].start) {
        const QString message = QString("CameraV4L2: invalid buffer index: %1").arg(buf.index);
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    const int width = static_cast<int>(m_format.fmt.pix.width);
    const int height = static_cast<int>(m_format.fmt.pix.height);

    const unsigned char *yuyvData =
            static_cast<const unsigned char *>(m_buffers[buf.index].start);

    QImage image = convertYUYVtoRGB(yuyvData, width, height);
    emit frameReady(image);

    if (xioctl(m_fd, VIDIOC_QBUF, &buf) == -1) {
        const QString message = QString("CameraV4L2: VIDIOC_QBUF(requeue) failed, errno=%1, message=%2")
                                    .arg(errno)
                                    .arg(strerror(errno));
        qWarning() << message;
        emit fatalError(message);
        return false;
    }

    return true;
}
#endif

