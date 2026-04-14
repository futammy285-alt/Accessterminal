#include "call_manager.h"
#include <QDebug>

CallManager::CallManager(QObject *parent)
    : QObject(parent)
    , m_state(CallState_Idle)
    , m_durationTimer(new QTimer(this))
    , m_autoHangupTimer(new QTimer(this))
{
    connect(m_durationTimer, &QTimer::timeout, this, &CallManager::onDurationTimer);
    connect(m_autoHangupTimer, &QTimer::timeout, this, &CallManager::onAutoHangup);
}

CallManager::~CallManager()
{
    release();
}

bool CallManager::initialize()
{
    qDebug() << "CallManager: Initialized";
    return true;
}

void CallManager::release()
{
    if (m_state != CallState_Idle) {
        hangup();
    }
    qDebug() << "CallManager: Released";
}

bool CallManager::dial(const QString &number)
{
    if (m_state != CallState_Idle) {
        qDebug() << "CallManager: Cannot dial, current state is not idle";
        emit callFailed("当前正在通话中");
        return false;
    }

    if (number.isEmpty()) {
        emit callFailed("号码不能为空");
        return false;
    }

    m_currentNumber = number;
    setState(CallState_Dialing);

    qDebug() << "CallManager: Dialing" << number;

    // 模拟拨号过程
    QTimer::singleShot(2000, this, [this]() {
        // 模拟接通
        setState(CallState_Connected);
        m_callStartTime = QDateTime::currentDateTime();
        m_durationTimer->start(1000);  // 每秒更新时长

        // 启动自动挂断定时器（10分钟超时）
        m_autoHangupTimer->start(600000);

        emit callConnected();
    });

    return true;
}

bool CallManager::answer()
{
    if (m_state != CallState_Ringing) {
        qDebug() << "CallManager: Cannot answer, not ringing";
        return false;
    }

    setState(CallState_Connected);
    m_callStartTime = QDateTime::currentDateTime();
    m_durationTimer->start(1000);

    qDebug() << "CallManager: Call answered";
    emit callConnected();

    return true;
}

bool CallManager::hangup()
{
    if (m_state == CallState_Idle) {
        return false;
    }

    // 停止定时器
    m_durationTimer->stop();
    m_autoHangupTimer->stop();

    // 计算通话时长
    int duration = getCallDuration();

    // 保存通话记录
    addCallRecord();

    qDebug() << "CallManager: Call ended, duration:" << duration << "seconds";

    emit callEnded(duration);
    setState(CallState_Ended);

    // 延迟后回到空闲状态
    QTimer::singleShot(1000, this, [this]() {
        setState(CallState_Idle);
        m_currentNumber.clear();
    });

    return true;
}

bool CallManager::reject()
{
    if (m_state != CallState_Ringing) {
        return false;
    }

    qDebug() << "CallManager: Call rejected";
    setState(CallState_Ended);

    // 添加未接来电记录
    CallRecord record;
    record.caller = m_currentNumber;
    record.startTime = QDateTime::currentDateTime();
    record.isIncoming = true;
    record.isMissed = true;
    record.duration = 0;
    m_history.append(record);

    QTimer::singleShot(1000, this, [this]() {
        setState(CallState_Idle);
        m_currentNumber.clear();
    });

    return true;
}

int CallManager::getCallDuration() const
{
    if (m_state != CallState_Connected || !m_callStartTime.isValid()) {
        return 0;
    }

    return m_callStartTime.secsTo(QDateTime::currentDateTime());
}

QList<CallRecord> CallManager::getCallHistory() const
{
    return m_history;
}

void CallManager::clearHistory()
{
    m_history.clear();
    qDebug() << "CallManager: Call history cleared";
}

void CallManager::setState(CallState state)
{
    if (m_state != state) {
        m_state = state;
        emit stateChanged(state);

        switch (state) {
        case CallState_Idle:
            qDebug() << "CallManager: State -> Idle";
            break;
        case CallState_Dialing:
            qDebug() << "CallManager: State -> Dialing";
            emit callStarted(m_currentNumber);
            break;
        case CallState_Ringing:
            qDebug() << "CallManager: State -> Ringing";
            break;
        case CallState_Connected:
            qDebug() << "CallManager: State -> Connected";
            break;
        case CallState_Ended:
            qDebug() << "CallManager: State -> Ended";
            break;
        }
    }
}

void CallManager::addCallRecord()
{
    CallRecord record;
    record.caller = m_currentNumber;
    record.startTime = m_callStartTime;
    record.endTime = QDateTime::currentDateTime();
    record.duration = getCallDuration();
    record.isIncoming = false;
    record.isMissed = false;

    m_history.append(record);

    // 限制历史记录数量
    if (m_history.size() > 100) {
        m_history.removeFirst();
    }
}

void CallManager::onDurationTimer()
{
    int duration = getCallDuration();
    emit durationUpdated(duration);
}

void CallManager::onAutoHangup()
{
    qDebug() << "CallManager: Auto hangup due to timeout";
    hangup();
}
