#ifndef FACE_RECOGNITION_OPENCV_H
#define FACE_RECOGNITION_OPENCV_H

#include "face_recognition.h"
#include <opencv2/opencv.hpp>

class FaceRecognitionOpenCV : public FaceRecognition
{
    Q_OBJECT

public:
    explicit FaceRecognitionOpenCV(QObject *parent = nullptr);
    ~FaceRecognitionOpenCV();

    // 初始化
    bool initialize();
    void release();

    // 开始识别
    void startRecognition();
    void stopRecognition();

    // 处理帧
    void processFrame(const QImage &frame);

    // 开始注册
    void startRegistration(int userId, const QString &userName);
    void stopRegistration();
    void cancelRegistration() { stopRegistration(); }

private:
    // OpenCV相关
    cv::CascadeClassifier m_faceCascade;

    // 识别参数
    double m_scaleFactor;
    int m_minNeighbors;
    cv::Size m_minSize;

    // 运行状态
    bool m_isRunning;
    bool m_faceModuleEnabled;

    // 注册相关
    bool m_isRegistering;
    int m_registerUserId;
    QString m_registerUserName;
    std::vector<cv::Mat> m_registerFaces;
    std::vector<int> m_registerLabels;

    // 辅助方法
    cv::Mat qImageToCvMat(const QImage &image);
    QImage cvMatToQImage(const cv::Mat &mat);
    void detectFaces(cv::Mat &frame);
    void recognizeFace(const cv::Mat &face, const cv::Rect &faceRect);
    void trainRecognizer();
};

#endif // FACE_RECOGNITION_OPENCV_H

