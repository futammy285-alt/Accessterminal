#ifndef LOCK_MANAGER_H
#define LOCK_MANAGER_H

#include <QObject>
#include <QTimer>
#include <QDateTime>

// 锁定状态
enum LockState {
    LockState_Unlocked,     // 未锁定
    LockState_Locked,       // 已锁定
    LockState_TempUnlock    // 临时解锁（通过生物识别）
};

// 解锁方式
enum UnlockMethod {
    UnlockMethod_None,
    UnlockMethod_Password,      // 密码解锁
    UnlockMethod_Face,          // 人脸解锁
    UnlockMethod_Finger,        // 指纹解锁
    UnlockMethod_Remote         // 远程解锁
};

// 锁定管理模块
// 负责: 系统锁定/解锁、自动锁定、解锁方式管理
class LockManager : public QObject
{
    Q_OBJECT

public:
    explicit LockManager(QObject *parent = nullptr);
    ~LockManager();

    // 初始化
    bool initialize();
    void release();

    // 锁定/解锁
    bool lock();
    bool unlock(UnlockMethod method = UnlockMethod_None);
    bool tempUnlock(UnlockMethod method);  // 临时解锁（生物识别成功后）

    // 获取状态
    LockState getState() const { return m_state; }
    bool isLocked() const { return m_state == LockState_Locked; }
    bool isUnlocked() const { return m_state == LockState_Unlocked; }

    // 自动锁定设置
    void setAutoLockEnabled(bool enabled) { m_autoLockEnabled = enabled; }
    bool isAutoLockEnabled() const { return m_autoLockEnabled; }

    void setAutoLockTimeout(int minutes);  // 设置自动锁定时间（分钟）
    int getAutoLockTimeout() const { return m_autoLockTimeout; }

    // 密码管理
    bool setPassword(const QString &oldPassword, const QString &newPassword);
    bool verifyPassword(const QString &password);
    bool hasPassword() const { return !m_password.isEmpty(); }

    // 锁定记录
    struct LockRecord {
        QDateTime timestamp;
        bool isLock;            // true=锁定, false=解锁
        UnlockMethod method;
        QString user;
    };
    QList<LockRecord> getLockHistory() const;

signals:
    void stateChanged(LockState state);
    void locked();
    void unlocked(UnlockMethod method);
    void autoLockWarning(int secondsRemaining);  // 自动锁定前警告
    void autoLockTriggered();

private slots:
    void onAutoLockTimer();
    void onWarningTimer();

private:
    LockState m_state;
    QString m_password;
    bool m_autoLockEnabled;
    int m_autoLockTimeout;      // 分钟
    QTimer *m_autoLockTimer;
    QTimer *m_warningTimer;
    QDateTime m_lastActivity;
    QList<LockRecord> m_history;

    void setState(LockState state);
    void resetAutoLockTimer();
    void addHistoryRecord(bool isLock, UnlockMethod method);
};

#endif // LOCK_MANAGER_H
