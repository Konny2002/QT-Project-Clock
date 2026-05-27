#include "pomodorotimer.h"

PomodoroTimer::PomodoroTimer(QObject *parent)
    : QObject(parent)
    , m_tick(new QTimer(this))
{
    m_tick->setInterval(1000);
    m_tick->setTimerType(Qt::PreciseTimer);
    connect(m_tick, &QTimer::timeout, this, &PomodoroTimer::onTick);
    loadSession(SessionType::Work);
}

void PomodoroTimer::setDurations(int workMin, int shortMin, int longMin, int cyclesUntilLong)
{
    m_workSecs        = workMin  * 60;
    m_shortSecs       = shortMin * 60;
    m_longSecs        = longMin  * 60;
    m_cyclesUntilLong = cyclesUntilLong;
    if (m_state == TimerState::Idle)
        loadSession(m_session);
}

void PomodoroTimer::start()
{
    if (m_state == TimerState::Running) return;
    if (m_state == TimerState::Idle)
        loadSession(SessionType::Work);
    m_state = TimerState::Running;
    m_tick->start();
    emit stateChanged(m_state);
}

void PomodoroTimer::pause()
{
    if (m_state != TimerState::Running) return;
    m_tick->stop();
    m_state = TimerState::Paused;
    emit stateChanged(m_state);
}

void PomodoroTimer::resume()
{
    if (m_state != TimerState::Paused) return;
    m_state = TimerState::Running;
    m_tick->start();
    emit stateChanged(m_state);
}

void PomodoroTimer::reset()
{
    m_tick->stop();
    m_completedWorkSessions = 0;
    m_state = TimerState::Idle;
    loadSession(SessionType::Work);
    emit stateChanged(m_state);
    emit cycleCountChanged(0, 1);
}

void PomodoroTimer::skip()
{
    if (m_state == TimerState::Idle) return;
    m_tick->stop();
    advanceSession();
}

double PomodoroTimer::progress() const
{
    if (m_totalSecs == 0) return 0.0;
    return 1.0 - double(m_remainingSecs) / double(m_totalSecs);
}

int PomodoroTimer::currentCycleInSet() const
{
    return (m_completedWorkSessions % m_cyclesUntilLong) + 1;
}

void PomodoroTimer::onTick()
{
    --m_remainingSecs;
    emit tick(m_remainingSecs, progress());
    if (m_remainingSecs <= 0)
        advanceSession();
}

void PomodoroTimer::advanceSession()
{
    m_tick->stop();
    SessionType finished = m_session;
    SessionType next;

    if (finished == SessionType::Work) {
        ++m_completedWorkSessions;
        next = (m_completedWorkSessions % m_cyclesUntilLong == 0)
                   ? SessionType::LongBreak
                   : SessionType::ShortBreak;
    } else {
        next = SessionType::Work;
    }

    emit sessionCompleted(finished, next);

    loadSession(next);
    m_state = TimerState::Paused;
    emit stateChanged(m_state);
    emit cycleCountChanged(m_completedWorkSessions, currentCycleInSet());
}

void PomodoroTimer::loadSession(SessionType s)
{
    m_session       = s;
    m_totalSecs     = secsForSession(s);
    m_remainingSecs = m_totalSecs;
    emit sessionChanged(s, m_totalSecs);
}

int PomodoroTimer::secsForSession(SessionType s) const
{
    switch (s) {
    case SessionType::Work:       return m_workSecs;
    case SessionType::ShortBreak: return m_shortSecs;
    case SessionType::LongBreak:  return m_longSecs;
    }
    return m_workSecs;
}
