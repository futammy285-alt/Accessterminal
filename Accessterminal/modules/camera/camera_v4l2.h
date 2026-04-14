#ifndef CAMERA_V4L2_H
#define CAMERA_V4L2_H

#include <QObject>
#include <QImage>
#include <QTimer>
#include <QString>
#include <QStringList>

#ifdef Q_OS_LINUX
#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#endif

class CameraV4L2 : public QObject
{
    Q_OBJECT

public:
    explicit CameraV4L2(QObject *parent = nullptr);
    ~CameraV4L2();

    // 初始化并尝试打开设备
    bool initialize(const QString &preferredDevice = "/dev/video0");

    // 释放所有资源
    void release();

    // 开始采集
    bool start();

    // 停止采集
    void stop();

    // 设置分辨率（在 start 前调用更稳妥）
    bool setResolution(int width, int height);

    // 设置帧率
    bool setFrameRate(int fps);

    // 当前设备
    QString currentDevice() const { return m_devicePath; }

    // 是否已打开
    bool isOpened() const { return m_fd >= 0; }

    // 是否正在采集
    bool isStreaming() const { return m_isStreaming; }

signals:
    // 成功读到一帧图像
    void frameReady(const QImage &frame);

    // 致命错误（例如设备掉线）
    void fatalError(const QString &message);

private slots:
    // 定时取帧
    void captureFrame();

private:
#ifdef Q_OS_LINUX
    struct Buffer {
        void *start;
        size_t length;
    };
#endif

private:
    // 找出候选设备列表
    QStringList candidateDevices(const QString &preferredDevice) const;

#ifdef Q_OS_LINUX
    // 低层辅助函数
    bool openDevice(const QString &devicePath);
    bool initDevice();
    bool startCapture();
    bool stopCapture();
    void uninitDevice();
    void closeDevice();
    bool readFrame();

    // ioctl 包装，自动处理中断
    int xioctl(int fd, unsigned long request, void *arg);

    // YUYV 转 RGB 图像
    QImage convertYUYVtoRGB(const unsigned char *data, int width, int height) const;
#endif

private:
    int m_fd;                   // 设备 fd
    QString m_devicePath;       // 当前设备路径
    bool m_isStreaming;         // 是否已 stream on

    int m_width;                // 目标宽度
    int m_height;               // 目标高度
    int m_frameRate;            // 目标帧率

    QTimer *m_captureTimer;     // 定时取帧

#ifdef Q_OS_LINUX
    struct v4l2_format m_format;
    struct v4l2_requestbuffers m_reqbuf;
    Buffer *m_buffers;
    int m_bufferCount;
#endif
};

#endif // CAMERA_V4L2_H

