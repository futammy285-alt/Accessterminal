#include "user_manager.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QDataStream>

UserManager::UserManager(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
{
}

UserManager::~UserManager()
{
    release();
}

bool UserManager::initialize()
{
    if (m_initialized) {
        return true;
    }

    qDebug() << "UserManager: Initializing...";

    // 从数据库加载用户数据
    if (!loadFromDatabase()) {
        qDebug() << "UserManager: No existing database, starting fresh";
    }

    m_initialized = true;
    qDebug() << "UserManager: Initialized with" << m_users.size() << "users";
    return true;
}

void UserManager::release()
{
    if (!m_initialized) {
        return;
    }

    // 保存到数据库
    saveToDatabase();

    m_initialized = false;
    qDebug() << "UserManager: Released";
}

bool UserManager::registerUser(const UserInfo &user)
{
    // 检查ID是否已存在
    for (const auto &u : m_users) {
        if (u.id == user.id) {
            qDebug() << "UserManager: User ID already exists:" << user.id;
            return false;
        }
    }

    m_users.append(user);
    emit userAdded(user);
    emit dataChanged();

    qDebug() << "UserManager: Registered user" << user.name << "with ID" << user.id;
    return true;
}

bool UserManager::registerUser(int id, const QString &name, const QString &phone)
{
    UserInfo user;
    user.id = id;
    user.name = name;
    user.phone = phone;
    user.fingerIndex = -1;
    user.registerTime = QDateTime::currentDateTime();
    user.isActive = true;

    return registerUser(user);
}

bool UserManager::updateUserFace(int userId, const QByteArray &feature, const QImage &image)
{
    for (auto &user : m_users) {
        if (user.id == userId) {
            user.faceFeature = feature;
            user.faceImage = image;
            emit userUpdated(user);
            emit dataChanged();
            qDebug() << "UserManager: Updated face for user" << userId;
            return true;
        }
    }
    return false;
}

bool UserManager::updateUserFinger(int userId, int fingerIndex, const QByteArray &templateData)
{
    for (auto &user : m_users) {
        if (user.id == userId) {
            user.fingerIndex = fingerIndex;
            user.fingerTemplate = templateData;
            emit userUpdated(user);
            emit dataChanged();
            qDebug() << "UserManager: Updated finger for user" << userId;
            return true;
        }
    }
    return false;
}

bool UserManager::deleteUser(int userId)
{
    for (int i = 0; i < m_users.size(); ++i) {
        if (m_users[i].id == userId) {
            m_users.removeAt(i);
            emit userDeleted(userId);
            emit dataChanged();
            qDebug() << "UserManager: Deleted user" << userId;
            return true;
        }
    }
    return false;
}

bool UserManager::deleteAllUsers()
{
    m_users.clear();
    emit dataChanged();
    qDebug() << "UserManager: Deleted all users";
    return true;
}

UserInfo UserManager::getUser(int userId) const
{
    for (const auto &user : m_users) {
        if (user.id == userId) {
            return user;
        }
    }
    return UserInfo(); // 返回空对象
}

UserInfo UserManager::getUserByName(const QString &name) const
{
    for (const auto &user : m_users) {
        if (user.name == name) {
            return user;
        }
    }
    return UserInfo();
}

QList<UserInfo> UserManager::getAllUsers() const
{
    return m_users;
}

bool UserManager::hasUser(int userId) const
{
    for (const auto &user : m_users) {
        if (user.id == userId) {
            return true;
        }
    }
    return false;
}

int UserManager::getUserCount() const
{
    return m_users.size();
}

int UserManager::getFaceCount() const
{
    int count = 0;
    for (const auto &user : m_users) {
        if (!user.faceFeature.isEmpty()) {
            count++;
        }
    }
    return count;
}

int UserManager::getFingerCount() const
{
    int count = 0;
    for (const auto &user : m_users) {
        if (!user.fingerTemplate.isEmpty()) {
            count++;
        }
    }
    return count;
}

bool UserManager::loadFromDatabase()
{
    QString dbPath = getDatabasePath();
    QFile file(dbPath);

    if (!file.exists()) {
        return false;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "UserManager: Failed to open database file";
        return false;
    }

    QDataStream stream(&file);
    stream >> m_users;
    file.close();

    qDebug() << "UserManager: Loaded" << m_users.size() << "users from database";
    return true;
}

bool UserManager::saveToDatabase()
{
    QString dbPath = getDatabasePath();
    QFile file(dbPath);

    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "UserManager: Failed to create database file";
        return false;
    }

    QDataStream stream(&file);
    stream << m_users;
    file.close();

    qDebug() << "UserManager: Saved" << m_users.size() << "users to database";
    return true;
}

QString UserManager::getDatabasePath() const
{
    // 使用应用程序目录
    QString appDir = QDir::currentPath();
    return appDir + "/users.db";
}

// 序列化支持
QDataStream &operator<<(QDataStream &stream, const UserInfo &user)
{
    stream << user.id << user.name << user.phone;
    stream << user.faceFeature << user.fingerTemplate;
    stream << user.fingerIndex << user.registerTime << user.isActive;
    // 注意: QImage 需要特殊处理，这里简化
    return stream;
}

QDataStream &operator>>(QDataStream &stream, UserInfo &user)
{
    stream >> user.id >> user.name >> user.phone;
    stream >> user.faceFeature >> user.fingerTemplate;
    stream >> user.fingerIndex >> user.registerTime >> user.isActive;
    return stream;
}
