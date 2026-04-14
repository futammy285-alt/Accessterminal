#ifndef FINGER_RECOGNITION_H
#define FINGER_RECOGNITION_H

#include <QObject>
#include <QByteArray>
#include <QList>
#include <QDateTime>

// 指纹数据结构
struct FingerData {
    int id;                     // 用户ID
    QString name;               // 用户姓名
    QByteArray templateData;    // 指纹模板数据
    int fingerIndex;            // 手指索引(0-9表示不同手指)
    QDateTime registerTime;     // 注册时间
};

// 识别结果结构
struct FingerRecognitionResult {
    bool success;               // 是否识别成功
    int userId;                 // 识别到的用户ID
    QString userName;           // 识别到的用户名
    int fingerIndex;            // 匹配到的手指
    int score;                  // 匹配分数 (0-100)
};

// 指纹识别模块
// 负责: 指纹采集、特征提取、指纹比对、用户管理
class FingerRecognition : public QObject
{
    Q_OBJECT

public:
    explicit FingerRecognition(QObject *parent = nullptr);
    ~FingerRecognition();

    // 模块状态
    enum RecognitionState {
        State_Idle,             // 空闲
        State_WaitingFinger,    // 等待手指
        State_Capturing,        // 采集中
        State_Processing,       // 处理中
        State_Registering,      // 注册中
        State_Error             // 错误
    };

    // 初始化模块
    bool initialize(const QString &port = "/dev/ttyUSB0");
    // 释放资源
    void release();
    // 是否已初始化
    bool isInitialized() const { return m_initialized; }

    // 开始识别模式
    void startRecognition();
    // 停止识别
    void stopRecognition();
    // 开始注册模式
    void startRegistration(int userId, const QString &userName, int fingerIndex = 0);
    // 停止注册
    void stopRegistration();

    // 用户管理
    bool registerFinger(int userId, const QString &userName, int fingerIndex, const QByteArray &templateData);
    bool deleteFinger(int userId, int fingerIndex = -1);
    bool deleteAllFingers();
    QList<FingerData> getAllFingers() const;
    bool hasFinger(int userId, int fingerIndex = -1) const;

    // 获取指纹库容量信息
    int getTemplateCount() const { return m_fingerDatabase.size(); }
    int getMaxTemplateCount() const { return 1000; } // 根据硬件调整

signals:
    // 检测到手指
    void fingerDetected();
    // 手指离开
    void fingerRemoved();
    // 识别成功
    void recognitionSuccess(int userId, const QString &userName, int score);
    // 识别失败
    void recognitionFailed();
    // 注册进度
    void registrationProgress(int step, int total, const QString &message);
    // 注册完成
    void registrationCompleted(bool success, int userId, const QString &message);
    // 状态变化
    void stateChanged(RecognitionState state);
    // 错误信号
    void error(const QString &message);

private slots:
    void onPollFinger();

private:
    bool m_initialized;
    RecognitionState m_state;

    // 指纹数据库
    QList<FingerData> m_fingerDatabase;

    // 临时注册数据
    int m_registerUserId;
    QString m_registerUserName;
    int m_registerFingerIndex;
    int m_registerStep;
    QList<QByteArray> m_registerTemplates;

    // 串口/设备相关
    QString m_devicePort;
    int m_deviceFd;

    // 定时器用于轮询指纹
    class QTimer *m_pollTimer;

    // 内部方法
    bool openDevice();
    void closeDevice();
    bool isFingerPresent();
    QByteArray captureFinger();
    QByteArray extractTemplate(const QByteArray &rawData);
    FingerRecognitionResult compareTemplate(const QByteArray &templateData);
    int calculateMatchScore(const QByteArray &t1, const QByteArray &t2);
};

#endif // FINGER_RECOGNITION_H
