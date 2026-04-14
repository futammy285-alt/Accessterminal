#ifndef CAMERA_H
#define CAMERA_H

#include <QObject>
#include <QImage>
#include <QTimer>
#include <QStringList>

class CameraV4L2;

class Camera : public QObject
{
    Q_OBJECT

public:
    explicit Camera(QObject *parent = nullptr);
    ~Camera();

    enum CameraState {
        State_Stopped,
        State_Starting,
        State_Running,
        State_Error
    };
    Q_ENUM(CameraState)

    bool start(const QString &preferredDevice = "/dev/video0");
    void stop();

    CameraState state() const { return m_state; }
    bool isRunning() const { return m_state == State_Running; }
    QString currentDevice() const { return m_currentDevice; }
    bool isUsingTestFrame() const { return m_useTestMode; }

signals:
    void frameCaptured(const QImage &frame);
    void stateChanged(CameraState state);
    void error(const QString &message);
    void switchedToTestMode(const QString &reason);
    void switchedToRealCamera(const QString &devicePath);

private slots:
    void onTestFrameTimeout();
    void tryReconnectRealCamera();
    void onBackendFrame(const QImage &frame);
    void onBackendError(const QString &message);

private:
    void setState(CameraState newState);
    QStringList buildCandidateDevices(const QString &preferredDevice) const;
    bool startRealCamera(const QString &devicePath);
    void startTestMode(const QString &reason);
    void stopTestMode();
    QImage generateTestFrame() const;

private:
    CameraState m_state;
    CameraV4L2 *m_backend;
    QTimer *m_testFrameTimer;
    QTimer *m_reconnectTimer;
    QString m_preferredDevice;
    QString m_currentDevice;
    bool m_useTestMode;
};

#endif // CAMERA_H

