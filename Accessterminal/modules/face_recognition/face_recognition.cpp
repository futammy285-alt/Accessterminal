#include "face_recognition.h"
#include <QPainter>
#include <QDebug>

FaceRecognition::FaceRecognition(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
    , m_state(State_Idle)
    , m_confidenceThreshold(70.0f)
    , m_registerFrameCount(0)
{
}

FaceRecognition::~FaceRecognition()
{
    release();
}

bool FaceRecognition::initialize()
{
    if (m_initialized) {
        return true;
    }

    // TODO: 加载人脸识别模型
    // 例如: OpenCV DNN, dlib, 或专用SDK(如虹软、商汤等)
    qDebug() << "FaceRecognition: Initializing...";

    // 加载已保存的人脸数据
    // TODO: 从数据库或文件加载

    m_initialized = true;
    qDebug() << "FaceRecognition: Initialized successfully";
    return true;
}

void FaceRecognition::release()
{
    if (!m_initialized) {
        return;
    }

    // TODO: 释放模型资源
    // 保存人脸数据到数据库

    m_initialized = false;
    m_state = State_Idle;
    qDebug() << "FaceRecognition: Released";
}

void FaceRecognition::startRecognition()
{
    if (!m_initialized) {
        emit stateChanged(State_Error);
        return;
    }

    m_state = State_Recognizing;
    emit stateChanged(m_state);
    qDebug() << "FaceRecognition: Started recognition mode";
}

void FaceRecognition::stopRecognition()
{
    m_state = State_Idle;
    emit stateChanged(m_state);
    qDebug() << "FaceRecognition: Stopped recognition";
}

void FaceRecognition::startRegistration(int userId, const QString &userName)
{
    if (!m_initialized) {
        emit registrationCompleted(false, userId, "Module not initialized");
        return;
    }

    m_registerUserId = userId;
    m_registerUserName = userName;
    m_registerFrameCount = 0;
    m_state = State_Registering;
    emit stateChanged(m_state);
    qDebug() << "FaceRecognition: Started registration for" << userName;
}

void FaceRecognition::stopRegistration()
{
    m_state = State_Idle;
    emit stateChanged(m_state);
}

void FaceRecognition::processFrame(const QImage &frame)
{
    if (!m_initialized || m_state == State_Idle) {
        return;
    }

    // 复制帧用于绘制
    QImage processedFrame = frame.copy();
    QPainter painter(&processedFrame);
    painter.setPen(QPen(Qt::green, 3));

    // 人脸检测
    QRect faceRect = detectFace(frame);

    if (!faceRect.isEmpty()) {
        // 绘制人脸框
        painter.drawRect(faceRect);
        emit faceDetected(faceRect);

        // 提取人脸区域
        QImage faceImage = frame.copy(faceRect);

        if (m_state == State_Recognizing) {
            // 识别模式
            QByteArray feature = extractFeature(faceImage);
            FaceRecognitionResult result = compareFeature(feature);

            if (result.success && result.confidence >= m_confidenceThreshold) {
                // 绘制识别结果
                painter.setPen(QPen(Qt::blue, 3));
                painter.drawRect(faceRect);
                painter.setPen(Qt::yellow);
                painter.setFont(QFont("Arial", 16, QFont::Bold));
                painter.drawText(faceRect.topLeft() + QPoint(0, -10),
                                 QString("%1 (%2%)").arg(result.userName).arg(result.confidence, 0, 'f', 1));

                emit recognitionSuccess(result.userId, result.userName, result.confidence);
            } else {
                painter.setPen(Qt::red);
                painter.setFont(QFont("Arial", 12));
                painter.drawText(faceRect.topLeft() + QPoint(0, -10), "Unknown");
                emit recognitionFailed();
            }
        }
        else if (m_state == State_Registering) {
            // 注册模式
            painter.setPen(QPen(Qt::yellow, 3));
            painter.drawRect(faceRect);
            painter.setPen(Qt::green);
            painter.setFont(QFont("Arial", 14));
            painter.drawText(faceRect.topLeft() + QPoint(0, -10),
                             QString("Registering: %1").arg(m_registerUserName));

            // 采集多帧进行注册
            m_registerFrameCount++;
            if (m_registerFrameCount >= 10) {
                QByteArray feature = extractFeature(faceImage);
                bool success = registerFace(m_registerUserId, m_registerUserName, faceImage);
                emit registrationCompleted(success, m_registerUserId,
                                           success ? "Registration successful" : "Registration failed");
                stopRegistration();
            }
        }
    }

    painter.end();
    emit this->processedFrame(processedFrame);
}

QRect FaceRecognition::detectFace(const QImage &frame)
{
    // TODO: 使用实际的人脸检测算法
    // 例如: OpenCV Haar Cascade, DNN, dlib HOG/SVM等

    // 模拟检测 - 返回中心区域
    int w = frame.width() / 3;
    int h = frame.height() / 3;
    int x = (frame.width() - w) / 2;
    int y = (frame.height() - h) / 2;

    // 随机偏移模拟检测变化
    static int offset = 0;
    offset = (offset + 1) % 20;
    x += offset - 10;
    y += offset - 10;

    return QRect(x, y, w, h);
}

QByteArray FaceRecognition::extractFeature(const QImage &faceImage)
{
    // TODO: 使用实际的人脸特征提取算法
    // 例如: FaceNet, dlib face recognition, 或专用SDK

    // 模拟特征提取 - 生成128维特征向量
    QByteArray feature;
    feature.resize(128 * sizeof(float));
    float *data = reinterpret_cast<float*>(feature.data());

    // 生成随机特征(实际项目中使用真实算法)
    for (int i = 0; i < 128; ++i) {
        data[i] = static_cast<float>(qrand()) / RAND_MAX;
    }

    return feature;
}

FaceRecognitionResult FaceRecognition::compareFeature(const QByteArray &feature)
{
    FaceRecognitionResult result;
    result.success = false;
    result.confidence = 0.0f;

    if (m_faceDatabase.isEmpty()) {
        return result;
    }

    // 与数据库中的所有人脸进行比对
    float maxSimilarity = 0.0f;
    int bestMatchId = -1;
    QString bestMatchName;

    for (const FaceData &face : m_faceDatabase) {
        float similarity = calculateSimilarity(feature, face.feature);
        if (similarity > maxSimilarity) {
            maxSimilarity = similarity;
            bestMatchId = face.id;
            bestMatchName = face.name;
        }
    }

    if (maxSimilarity >= m_confidenceThreshold / 100.0f) {
        result.success = true;
        result.userId = bestMatchId;
        result.userName = bestMatchName;
        result.confidence = maxSimilarity * 100.0f;
    }

    return result;
}

float FaceRecognition::calculateSimilarity(const QByteArray &f1, const QByteArray &f2)
{
    // TODO: 使用余弦相似度或欧氏距离计算特征相似度
    // 模拟相似度计算
    if (f1.size() != f2.size()) {
        return 0.0f;
    }

    // 模拟返回一个随机相似度(实际项目中使用真实计算)
    return 0.5f + static_cast<float>(qrand()) / RAND_MAX * 0.5f;
}

bool FaceRecognition::registerFace(int userId, const QString &userName, const QImage &faceImage)
{
    // 检查是否已存在
    for (const FaceData &face : m_faceDatabase) {
        if (face.id == userId) {
            qDebug() << "FaceRecognition: User ID already exists:" << userId;
            return false;
        }
    }

    // 提取特征
    QByteArray feature = extractFeature(faceImage);

    // 添加到数据库
    FaceData newFace;
    newFace.id = userId;
    newFace.name = userName;
    newFace.feature = feature;
    newFace.faceImage = faceImage;
    newFace.registerTime = QDateTime::currentDateTime();

    m_faceDatabase.append(newFace);

    qDebug() << "FaceRecognition: Registered user" << userName << "with ID" << userId;
    return true;
}

bool FaceRecognition::deleteFace(int userId)
{
    for (int i = 0; i < m_faceDatabase.size(); ++i) {
        if (m_faceDatabase[i].id == userId) {
            m_faceDatabase.removeAt(i);
            qDebug() << "FaceRecognition: Deleted user with ID" << userId;
            return true;
        }
    }
    return false;
}

bool FaceRecognition::deleteAllFaces()
{
    m_faceDatabase.clear();
    qDebug() << "FaceRecognition: Deleted all faces";
    return true;
}

QList<FaceData> FaceRecognition::getAllFaces() const
{
    return m_faceDatabase;
}

bool FaceRecognition::hasFace(int userId) const
{
    for (const FaceData &face : m_faceDatabase) {
        if (face.id == userId) {
            return true;
        }
    }
    return false;
}
