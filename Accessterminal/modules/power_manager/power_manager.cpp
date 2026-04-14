#include "power_manager.h"
#include <QDebug>
#include <QProcess>

PowerManager::PowerManager(QObject *parent)
    : QObject(parent)
    , m_state(PowerState_Off)
    , m_autoSleepEnabled(false)
    , m_autoSleepTimeout(10)  // 默认10分钟
    , m_autoSleepTimer(new QTimer(this))
    , m_batteryTimer(new QTimer(this))
    , m_batteryLevel(100)
    , m_isCharging(false)
    , m_powerConnected(true)
{
    connect(m_autoSleepTimer, &QTimer::timeout, this, &PowerManager::onAutoSleepTimer);
    connect(m_batteryTimer, &QTimer::timeout, this, &PowerManager::onBatteryTimer);
}

PowerManager::~PowerManager()
{
    release();
}

bool PowerManager::initialize()
{
    qDebug() << "PowerManager: Initialized";

    // 启动电池监控定时器（每30秒检查一次）
    m_batteryTimer->start(30000);

    return true;
}

void PowerManager::release()
{
    m_autoSleepTimer->stop();
    m_batteryTimer->stop();
    qDebug() << "PowerManager: Released";
}

bool PowerManager::powerOn()
{
    if (m_state != PowerState_Off) {
        qDebug() << "PowerManager: Already powered on";
        return false;
    }

    setState(PowerState_Booting);
    qDebug() << "PowerManager: Powering on...";

    // 模拟开机过程
    QTimer::singleShot(3000, this, [this]() {
        setState(PowerState_On);
        emit poweredOn();

        // 启动自动休眠定时器
        if (m_autoSleepEnabled) {
            resetAutoSleepTimer();
        }
    });

    return true;
}

bool PowerManager::powerOff()
{
    if (m_state == PowerState_Off || m_state == PowerState_ShuttingDown) {
        return false;
    }

    setState(PowerState_ShuttingDown);
    qDebug() << "PowerManager: Shutting down...";

    // 停止定时器
    m_autoSleepTimer->stop();

    // 模拟关机过程
    QTimer::singleShot(2000, this, [this]() {
        setState(PowerState_Off);
        emit poweredOff();

        // 实际项目中可以调用系统关机命令
        // QProcess::execute("poweroff");
    });

    return true;
}

bool PowerManager::reboot()
{
    if (m_state != PowerState_On) {
        return false;
    }

    qDebug() << "PowerManager: Rebooting...";

    // 先关机再开机
    if (powerOff()) {
        QTimer::singleShot(3000, this, [this]() {
            powerOn();
        });
        return true;
    }

    return false;
}

bool PowerManager::sleep()
{
    if (m_state != PowerState_On) {
        return false;
    }

    qDebug() << "PowerManager: Going to sleep...";
    emit goingToSleep();

    // 停止自动休眠定时器
    m_autoSleepTimer->stop();

    // 实际项目中调用系统休眠命令
    // QProcess::execute("pm-suspend");

    return true;
}

bool PowerManager::wake()
{
    qDebug() << "PowerManager: Waking up...";
    emit wokeUp();

    // 重新启动自动休眠定时器
    if (m_autoSleepEnabled && m_state == PowerState_On) {
        resetAutoSleepTimer();
    }

    return true;
}

int PowerManager::getBatteryLevel() const
{
    return m_batteryLevel;
}

bool PowerManager::isBatteryCharging() const
{
    return m_isCharging;
}

bool PowerManager::isPowerConnected() const
{
    return m_powerConnected;
}

void PowerManager::setAutoSleepTimeout(int minutes)
{
    m_autoSleepTimeout = minutes;
    if (m_state == PowerState_On && m_autoSleepEnabled) {
        resetAutoSleepTimer();
    }
}

void PowerManager::setState(PowerState state)
{
    if (m_state != state) {
        m_state = state;
        emit stateChanged(state);

        switch (state) {
        case PowerState_Off:
            qDebug() << "PowerManager: State -> Off";
            break;
        case PowerState_Booting:
            qDebug() << "PowerManager: State -> Booting";
            break;
        case PowerState_On:
            qDebug() << "PowerManager: State -> On";
            break;
        case PowerState_ShuttingDown:
            qDebug() << "PowerManager: State -> ShuttingDown";
            break;
        }
    }
}

void PowerManager::resetAutoSleepTimer()
{
    m_autoSleepTimer->stop();

    if (m_autoSleepTimeout > 0 && m_state == PowerState_On) {
        // 在自动休眠前60秒发出警告
        int warningTime = 60000;  // 60秒
        int sleepTime = m_autoSleepTimeout * 60 * 1000;

        if (sleepTime > warningTime) {
            QTimer::singleShot(sleepTime - warningTime, this, [this]() {
                emit autoSleepWarning(60);
            });
            m_autoSleepTimer->start(sleepTime);
        } else {
            m_autoSleepTimer->start(sleepTime);
        }
    }
}

int PowerManager::readBatteryLevel()
{
    // TODO: 实际项目中读取系统电池信息
    // 例如读取 /sys/class/power_supply/BAT0/capacity

    // 模拟电量缓慢下降
    static int direction = -1;
    m_batteryLevel += direction;

    if (m_batteryLevel <= 20) {
        direction = 1;
        m_isCharging = true;
    } else if (m_batteryLevel >= 100) {
        direction = -1;
        m_isCharging = false;
    }

    return qBound(0, m_batteryLevel, 100);
}

bool PowerManager::readPowerStatus()
{
    // TODO: 实际项目中读取电源连接状态
    // 例如读取 /sys/class/power_supply/AC/online
    return m_powerConnected;
}

void PowerManager::onAutoSleepTimer()
{
    if (m_state == PowerState_On) {
        qDebug() << "PowerManager: Auto sleep triggered";
        sleep();
    }
}

void PowerManager::onBatteryTimer()
{
    int oldLevel = m_batteryLevel;
    bool oldConnected = m_powerConnected;

    m_batteryLevel = readBatteryLevel();
    m_powerConnected = readPowerStatus();

    if (m_batteryLevel != oldLevel) {
        emit batteryLevelChanged(m_batteryLevel);
    }

    if (m_powerConnected != oldConnected) {
        emit powerConnected(m_powerConnected);
    }

    // 低电量警告
    if (m_batteryLevel <= 20 && !m_isCharging) {
        qDebug() << "PowerManager: Low battery warning!" << m_batteryLevel << "%";
    }
}
