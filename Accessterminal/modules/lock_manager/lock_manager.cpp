#include "lock_manager.h"
#include <QDebug>

LockManager::LockManager(QObject *parent)
    : QObject(parent)
    , m_state(LockState_Unlocked)
    , m_autoLockEnabled(true)
    , m_autoLockTimeout(5)  // 默认5分钟
    , m_autoLockTimer(new QTimer(this))
    , m_warningTimer(new QTimer(this))
{
    connect(m_autoLockTimer, &QTimer::timeout, this, &LockManager::onAutoLockTimer);
    connect(m_warningTimer, &QTimer::timeout, this, &LockManager::onWarningTimer);
}

LockManager::~LockManager()
{
    release();
}

bool LockManager::initialize()
{
    qDebug() << "LockManager: Initialized";
    m_lastActivity = QDateTime::currentDateTime();
    return true;
}

void LockManager::release()
{
    m_autoLockTimer->stop();
    m_warningTimer->stop();
    qDebug() << "LockManager: Released";
}

bool LockManager::lock()
{
    if (m_state == LockState_Locked) {
        return true;
    }

    setState(LockState_Locked);
    m_autoLockTimer->stop();
    m_warningTimer->stop();

    addHistoryRecord(true, UnlockMethod_None);

    qDebug() << "LockManager: System locked";
    emit locked();

    return true;
}

bool LockManager::unlock(UnlockMethod method)
{
    if (m_state == LockState_Unlocked) {
        return true;
    }

    // 验证解锁方式
    if (method == UnlockMethod_Password) {
        // 密码验证在调用方完成
    }

    setState(LockState_Unlocked);
    m_lastActivity = QDateTime::currentDateTime();

    // 重新启动自动锁定定时器
    if (m_autoLockEnabled) {
        resetAutoLockTimer();
    }

    addHistoryRecord(false, method);

    qDebug() << "LockManager: System unlocked, method:" << method;
    emit unlocked(method);

    return true;
}

bool LockManager::tempUnlock(UnlockMethod method)
{
    if (m_state != LockState_Locked) {
        return false;
    }

    // 临时解锁（通过生物识别）
    setState(LockState_TempUnlock);
    m_lastActivity = QDateTime::currentDateTime();

    addHistoryRecord(false, method);

    qDebug() << "LockManager: System temp unlocked, method:" << method;
    emit unlocked(method);

    // 临时解锁后，如果启用自动锁定，重新启动定时器
    if (m_autoLockEnabled) {
        resetAutoLockTimer();
    }

    return true;
}

void LockManager::setAutoLockTimeout(int minutes)
{
    m_autoLockTimeout = minutes;
    if (m_state == LockState_Unlocked && m_autoLockEnabled) {
        resetAutoLockTimer();
    }
}

bool LockManager::setPassword(const QString &oldPassword, const QString &newPassword)
{
    // 如果已有密码，需要验证旧密码
    if (!m_password.isEmpty() && oldPassword != m_password) {
        qDebug() << "LockManager: Old password incorrect";
        return false;
    }

    m_password = newPassword;
    qDebug() << "LockManager: Password set successfully";
    return true;
}

bool LockManager::verifyPassword(const QString &password)
{
    return password == m_password;
}

QList<LockManager::LockRecord> LockManager::getLockHistory() const
{
    return m_history;
}

void LockManager::setState(LockState state)
{
    if (m_state != state) {
        m_state = state;
        emit stateChanged(state);

        switch (state) {
        case LockState_Unlocked:
            qDebug() << "LockManager: State -> Unlocked";
            break;
        case LockState_Locked:
            qDebug() << "LockManager: State -> Locked";
            break;
        case LockState_TempUnlock:
            qDebug() << "LockManager: State -> TempUnlock";
            break;
        }
    }
}

void LockManager::resetAutoLockTimer()
{
    m_autoLockTimer->stop();
    m_warningTimer->stop();

    if (m_autoLockTimeout > 0) {
        // 在自动锁定前30秒发出警告
        int warningTime = 30000;  // 30秒
        int lockTime = m_autoLockTimeout * 60 * 1000;  // 转换为毫秒

        if (lockTime > warningTime) {
            m_autoLockTimer->start(lockTime - warningTime);
            m_warningTimer->start(lockTime - warningTime);
        } else {
            m_autoLockTimer->start(lockTime);
        }
    }
}

void LockManager::addHistoryRecord(bool isLock, UnlockMethod method)
{
    LockRecord record;
    record.timestamp = QDateTime::currentDateTime();
    record.isLock = isLock;
    record.method = method;

    m_history.append(record);

    // 限制历史记录数量
    if (m_history.size() > 100) {
        m_history.removeFirst();
    }
}

void LockManager::onAutoLockTimer()
{
    if (m_state == LockState_Unlocked || m_state == LockState_TempUnlock) {
        qDebug() << "LockManager: Auto lock triggered";
        lock();
        emit autoLockTriggered();
    }
}

void LockManager::onWarningTimer()
{
    // 启动警告倒计时
    emit autoLockWarning(30);  // 30秒后锁定

    // 启动30秒定时器，到时后锁定
    m_autoLockTimer->stop();
    m_autoLockTimer->start(30000);
}
