#ifndef CALL_MANAGER_H
#define CALL_MANAGER_H

#include <QObject>
#include <QTimer>
#include <QDateTime>

// 通话状态
enum CallState {
    CallState_Idle,         // 空闲
    CallState_Dialing,      // 拨号中
    CallState_Ringing,      // 响铃中
    CallState_Connected,    // 已接通
    CallState_Ended         // 已结束
};

// 通话记录
struct CallRecord {
    int id;
    QString caller;
    QString callee;
    QDateTime startTime;
    QDateTime endTime;
    int duration;           // 通话时长(秒)
    bool isIncoming;
    bool isMissed;
};

// 呼叫管理模块
// 负责: 拨打电话、接听电话、通话计时、通话记录
class CallManager : public QObject
{
    Q_OBJECT

public:
    explicit CallManager(QObject *parent = nullptr);
    ~CallManager();

    // 初始化
    bool initialize();
    void release();

    // 拨打电话
    bool dial(const QString &number);
    // 接听电话
    bool answer();
    // 挂断电话
    bool hangup();
    // 拒接来电
    bool reject();

    // 获取当前状态
    CallState getState() const { return m_state; }
    bool isInCall() const { return m_state == CallState_Connected; }
    bool isDialing() const { return m_state == CallState_Dialing; }
    bool isRinging() const { return m_state == CallState_Ringing; }

    // 获取当前通话信息
    QString getCurrentNumber() const { return m_currentNumber; }
    int getCallDuration() const;  // 获取当前通话时长

    // 通话记录
    QList<CallRecord> getCallHistory() const;
    void clearHistory();

signals:
    // 状态变化
    void stateChanged(CallState state);
    void callStarted(const QString &number);
    void callConnected();
    void callEnded(int duration);
    void callFailed(const QString &reason);

    // 来电信号
    void incomingCall(const QString &number);

    // 通话时长更新（每秒）
    void durationUpdated(int seconds);

private slots:
    void onDurationTimer();
    void onAutoHangup();

private:
    CallState m_state;
    QString m_currentNumber;
    QDateTime m_callStartTime;
    QTimer *m_durationTimer;    // 通话时长计时器
    QTimer *m_autoHangupTimer;  // 自动挂断定时器
    QList<CallRecord> m_history;

    void setState(CallState state);
    void addCallRecord();
};

#endif // CALL_MANAGER_H
