#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <QObject>
#include <QTimer>
#include <QDateTime>

// 电源状态
enum PowerState {
    PowerState_Off,         // 关机
    PowerState_Booting,     // 开机中
    PowerState_On,          // 运行中
    PowerState_ShuttingDown // 关机中
};

// 电源管理模块
// 负责: 系统开关机、休眠唤醒、电源监控
class PowerManager : public QObject
{
    Q_OBJECT

public:
    explicit PowerManager(QObject *parent = nullptr);
    ~PowerManager();

    // 初始化
    bool initialize();
    void release();

    // 开关机
    bool powerOn();
    bool powerOff();
    bool reboot();

    // 休眠/唤醒
    bool sleep();
    bool wake();

    // 获取状态
    PowerState getState() const { return m_state; }
    bool isPoweredOn() const { return m_state == PowerState_On; }
    bool isPoweredOff() const { return m_state == PowerState_Off; }

    // 电源监控
    int getBatteryLevel() const;        // 电池电量 0-100
    bool isBatteryCharging() const;
    bool isPowerConnected() const;

    // 自动休眠设置
    void setAutoSleepEnabled(bool enabled) { m_autoSleepEnabled = enabled; }
    bool isAutoSleepEnabled() const { return m_autoSleepEnabled; }

    void setAutoSleepTimeout(int minutes);
    int getAutoSleepTimeout() const { return m_autoSleepTimeout; }

signals:
    void stateChanged(PowerState state);
    void poweredOn();
    void poweredOff();
    void goingToSleep();
    void wokeUp();
    void batteryLevelChanged(int level);
    void powerConnected(bool connected);
    void autoSleepWarning(int secondsRemaining);

private slots:
    void onAutoSleepTimer();
    void onBatteryTimer();

private:
    PowerState m_state;
    bool m_autoSleepEnabled;
    int m_autoSleepTimeout;     // 分钟
    QTimer *m_autoSleepTimer;
    QTimer *m_batteryTimer;
    int m_batteryLevel;
    bool m_isCharging;
    bool m_powerConnected;

    void setState(PowerState state);
    void resetAutoSleepTimer();
    int readBatteryLevel();     // 读取实际电池电量
    bool readPowerStatus();     // 读取电源连接状态
};

#endif // POWER_MANAGER_H
