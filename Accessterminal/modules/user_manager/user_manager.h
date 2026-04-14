#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <QObject>
#include <QList>
#include <QDateTime>
#include <QImage>

// 用户数据结构
struct UserInfo {
    int id;                     // 用户ID
    QString name;               // 用户姓名
    QString phone;              // 电话号码
    QByteArray faceFeature;     // 人脸特征
    QByteArray fingerTemplate;  // 指纹模板
    QImage faceImage;           // 人脸照片
    int fingerIndex;            // 指纹手指索引
    QDateTime registerTime;     // 注册时间
    bool isActive;              // 是否有效
};

// 用户管理模块
// 负责: 用户注册、查询、删除、数据持久化
class UserManager : public QObject
{
    Q_OBJECT

public:
    explicit UserManager(QObject *parent = nullptr);
    ~UserManager();

    // 初始化（加载数据库）
    bool initialize();
    // 释放资源（保存数据库）
    void release();

    // 用户注册
    bool registerUser(const UserInfo &user);
    bool registerUser(int id, const QString &name, const QString &phone = "");

    // 更新用户生物特征
    bool updateUserFace(int userId, const QByteArray &feature, const QImage &image);
    bool updateUserFinger(int userId, int fingerIndex, const QByteArray &templateData);

    // 删除用户
    bool deleteUser(int userId);
    bool deleteAllUsers();

    // 查询用户
    UserInfo getUser(int userId) const;
    UserInfo getUserByName(const QString &name) const;
    QList<UserInfo> getAllUsers() const;
    bool hasUser(int userId) const;

    // 统计信息
    int getUserCount() const;
    int getFaceCount() const;
    int getFingerCount() const;

signals:
    // 用户数据变化信号
    void userAdded(const UserInfo &user);
    void userUpdated(const UserInfo &user);
    void userDeleted(int userId);
    void dataChanged();

private:
    QList<UserInfo> m_users;    // 用户列表
    bool m_initialized;

    // 数据持久化
    bool loadFromDatabase();
    bool saveToDatabase();
    QString getDatabasePath() const;
};

#endif // USER_MANAGER_H
