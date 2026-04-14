#ifndef FACE_RECOGNITION_H
#define FACE_RECOGNITION_H

#include <QObject>
#include <QImage>
#include <QList>
#include <QDateTime>

// 人脸数据结构
struct FaceData {
    int id;                     // 用户ID
    QString name;               // 用户姓名
    QByteArray feature;         // 人脸特征数据
    QImage faceImage;           // 人脸图像
    QDateTime registerTime;     // 注册时间
};

// 识别结果结构
struct FaceRecognitionResult {
    bool success;               // 是否识别成功
    int userId;                 // 识别到的用户ID
    QString userName;           // 识别到的用户名
    float confidence;           // 置信度 (0-100)
    QRect faceRect;             // 人脸位置
};

// 人脸识别模块
// 负责: 人脸检测、特征提取、人脸比对、用户管理
class FaceRecognition : public QObject
{
    Q_OBJECT

public:
    explicit FaceRecognition(QObject *parent = nullptr);
    ~FaceRecognition();

    // 模块状态
    enum RecognitionState {
        State_Idle,             // 空闲
        State_Detecting,        // 检测中
        State_Recognizing,      // 识别中
        State_Registering,      // 注册中
        State_Error             // 错误
    };

    // 初始化模块
    bool initialize();
    // 释放资源
    void release();
    // 是否已初始化
    bool isInitialized() const { return m_initialized; }

    // 开始识别模式
    void startRecognition();
    // 停止识别
    void stopRecognition();
    // 开始注册模式
    void startRegistration(int userId, const QString &userName);
    // 停止注册
    void stopRegistration();

    // 处理视频帧
    void processFrame(const QImage &frame);

    // 用户管理
    bool registerFace(int userId, const QString &userName, const QImage &faceImage);
    bool deleteFace(int userId);
    bool deleteAllFaces();
    QList<FaceData> getAllFaces() const;
    bool hasFace(int userId) const;

    // 设置置信度阈值
    void setConfidenceThreshold(float threshold) { m_confidenceThreshold = threshold; }
    float confidenceThreshold() const { return m_confidenceThreshold; }

signals:
    // 检测到人脸
    void faceDetected(const QRect &faceRect);
    // 识别成功
    void recognitionSuccess(int userId, const QString &userName, float confidence);
    // 识别失败
    void recognitionFailed();
    // 注册完成
    void registrationCompleted(bool success, int userId, const QString &message);
    // 状态变化
    void stateChanged(RecognitionState state);
    // 处理后的帧(带标记)
    void processedFrame(const QImage &frame);

private:
    bool m_initialized;
    RecognitionState m_state;
    float m_confidenceThreshold;

    // 人脸数据库 (内存存储，实际项目应使用数据库)
    QList<FaceData> m_faceDatabase;

    // 临时注册数据
    int m_registerUserId;
    QString m_registerUserName;
    int m_registerFrameCount;

    // 内部方法
    QRect detectFace(const QImage &frame);
    QByteArray extractFeature(const QImage &faceImage);
    FaceRecognitionResult compareFeature(const QByteArray &feature);
    float calculateSimilarity(const QByteArray &f1, const QByteArray &f2);
};

#endif // FACE_RECOGNITION_H
