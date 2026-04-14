#include "face_recognition_opencv.h"
#include <QDebug>
#include <QFile>

FaceRecognitionOpenCV::FaceRecognitionOpenCV(QObject *parent)
    : FaceRecognition(parent)
    , m_scaleFactor(1.1)
    , m_minNeighbors(5)
    , m_minSize(30, 30)
    , m_isRunning(false)
    , m_faceModuleEnabled(false)
    , m_isRegistering(false)
    , m_registerUserId(0)
{
}

FaceRecognitionOpenCV::~FaceRecognitionOpenCV()
{
    release();
}

bool FaceRecognitionOpenCV::initialize()
{
    qDebug() << "FaceRecognitionOpenCV: Initializing...";

    // 加载人脸检测分类器
    const QString cascadePath = "./haarcascade_frontalface_default.xml";
    if (!QFile::exists(cascadePath)) {
        qWarning() << "FaceRecognitionOpenCV: Cascade file not found:" << cascadePath;
        return false;
    }

    if (!m_faceCascade.load(cascadePath.toStdString())) {
        qWarning() << "FaceRecognitionOpenCV: Failed to load cascade classifier";
        return false;
    }

    // 方案A：先不启用 opencv_face，只保留人脸检测流程
    m_faceModuleEnabled = false;

    m_isRunning = false;
    m_isRegistering = false;
    m_registerFaces.clear();
    m_registerLabels.clear();

    qDebug() << "FaceRecognitionOpenCV: Initialized successfully (detect-only mode)";
    return true;
}

void FaceRecognitionOpenCV::release()
{
    m_isRunning = false;
    m_isRegistering = false;
    m_registerFaces.clear();
    m_registerLabels.clear();

    qDebug() << "FaceRecognitionOpenCV: Released";
}

void FaceRecognitionOpenCV::startRecognition()
{
    qDebug() << "FaceRecognitionOpenCV: Start recognition";
    m_isRegistering = false;
    m_isRunning = true;
}

void FaceRecognitionOpenCV::stopRecognition()
{
    qDebug() << "FaceRecognitionOpenCV: Stop recognition";
    m_isRunning = false;
    m_isRegistering = false;
    m_registerFaces.clear();
    m_registerLabels.clear();
}

void FaceRecognitionOpenCV::stopRegistration()
{
    qDebug() << "FaceRecognitionOpenCV: Stop registration";
    m_isRegistering = false;
    m_registerFaces.clear();
    m_registerLabels.clear();
}

void FaceRecognitionOpenCV::processFrame(const QImage &frame)
{
    if (!m_isRunning) {
        return;
    }

    try {
        cv::Mat cvFrame = qImageToCvMat(frame);
        if (cvFrame.empty()) {
            return;
        }

        detectFaces(cvFrame);

        QImage processed = cvMatToQImage(cvFrame);
        if (!processed.isNull()) {
            emit processedFrame(processed);
        }

    } catch (const cv::Exception &e) {
        qWarning() << "FaceRecognitionOpenCV: Error processing frame:" << e.what();
    }
}

void FaceRecognitionOpenCV::startRegistration(int userId, const QString &userName)
{
    qDebug() << "FaceRecognitionOpenCV: Start registration for user" << userId << userName;

    m_isRegistering = true;
    m_isRunning = true;
    m_registerUserId = userId;
    m_registerUserName = userName;
    m_registerFaces.clear();
    m_registerLabels.clear();
}

cv::Mat FaceRecognitionOpenCV::qImageToCvMat(const QImage &image)
{
    if (image.isNull()) {
        return cv::Mat();
    }

    switch (image.format()) {
    case QImage::Format_RGB32:
    case QImage::Format_ARGB32:
    case QImage::Format_ARGB32_Premultiplied: {
        cv::Mat src(image.height(),
                    image.width(),
                    CV_8UC4,
                    const_cast<uchar*>(image.constBits()),
                    image.bytesPerLine());
        cv::Mat dst;
        cv::cvtColor(src, dst, cv::COLOR_BGRA2BGR);
        return dst;
    }

    case QImage::Format_RGB888: {
        cv::Mat src(image.height(),
                    image.width(),
                    CV_8UC3,
                    const_cast<uchar*>(image.constBits()),
                    image.bytesPerLine());
        cv::Mat dst;
        cv::cvtColor(src, dst, cv::COLOR_RGB2BGR);
        return dst;
    }

    case QImage::Format_Grayscale8: {
        cv::Mat src(image.height(),
                    image.width(),
                    CV_8UC1,
                    const_cast<uchar*>(image.constBits()),
                    image.bytesPerLine());
        return src.clone();
    }

    default: {
        QImage converted = image.convertToFormat(QImage::Format_RGB888);
        cv::Mat src(converted.height(),
                    converted.width(),
                    CV_8UC3,
                    const_cast<uchar*>(converted.constBits()),
                    converted.bytesPerLine());
        cv::Mat dst;
        cv::cvtColor(src, dst, cv::COLOR_RGB2BGR);
        return dst;
    }
    }
}

QImage FaceRecognitionOpenCV::cvMatToQImage(const cv::Mat &mat)
{
    if (mat.empty()) {
        return QImage();
    }

    switch (mat.type()) {
    case CV_8UC3: {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_RGB888);
        return image.rgbSwapped().copy();
    }

    case CV_8UC1: {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_Grayscale8);
        return image.copy();
    }

    case CV_8UC4: {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_ARGB32);
        return image.copy();
    }

    default:
        qWarning() << "FaceRecognitionOpenCV: Unsupported mat type:" << mat.type();
        return QImage();
    }
}

void FaceRecognitionOpenCV::detectFaces(cv::Mat &frame)
{
    if (frame.empty()) {
        return;
    }

    cv::Mat gray;
    if (frame.channels() == 3) {
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    } else if (frame.channels() == 4) {
        cv::cvtColor(frame, gray, cv::COLOR_BGRA2GRAY);
    } else {
        gray = frame.clone();
    }

    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> faces;
    m_faceCascade.detectMultiScale(gray, faces, m_scaleFactor, m_minNeighbors, 0, m_minSize);

    for (const cv::Rect &faceRect : faces) {
        cv::rectangle(frame, faceRect, cv::Scalar(255, 0, 0), 2);

        QRect qFaceRect(faceRect.x, faceRect.y, faceRect.width, faceRect.height);
        emit faceDetected(qFaceRect);

        cv::Mat faceROI = gray(faceRect).clone();
        cv::resize(faceROI, faceROI, cv::Size(100, 100));

        if (m_isRegistering) {
            m_registerFaces.push_back(faceROI);
            m_registerLabels.push_back(m_registerUserId);

            if (m_registerFaces.size() >= 5) {
                trainRecognizer();
                m_isRegistering = false;
            }
        } else {
            recognizeFace(faceROI, faceRect);
        }
    }
}

void FaceRecognitionOpenCV::recognizeFace(const cv::Mat &face, const cv::Rect &faceRect)
{
    Q_UNUSED(face);
    Q_UNUSED(faceRect);

    // 方案A：未启用 opencv_face，先不做人脸识别
    emit recognitionFailed();
}

void FaceRecognitionOpenCV::trainRecognizer()
{
    // 方案A：未启用 opencv_face，先不做人脸注册训练
    emit registrationCompleted(false,
                               m_registerUserId,
                               QStringLiteral("当前构建未启用opencv_face，已关闭人脸识别训练功能"));
}

