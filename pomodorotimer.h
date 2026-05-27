#ifndef POMODOROTIMER_H
#define POMODOROTIMER_H

#include <QObject>
#include <QTimer>

enum class SessionType { Work, ShortBreak, LongBreak };
enum class TimerState  { Idle, Running, Paused };

class PomodoroTimer : public QObject
{
    Q_OBJECT
public:
    explicit PomodoroTimer(QObject *parent = nullptr);

    void start();
    void pause();
    void resume();
    void reset();
    void skip();

    void setDurations(int workMin, int shortMin, int longMin, int cyclesUntilLong);

    int         remainingSecs()    const { return m_remainingSecs; }
    int         totalSecs()        const { return m_totalSecs; }
    double      progress()         const;
    SessionType session()          const { return m_session; }
    TimerState  state()            const { return m_state; }
    int         completedWork()    const { return m_completedWorkSessions; }
    int         currentCycleInSet()const;

signals:
    void tick(int remainingSecs, double progress);
    void sessionChanged(SessionType newSession, int totalSecs);
    void stateChanged(TimerState newState);
    void sessionCompleted(SessionType finished, SessionType next);
    void cycleCountChanged(int completedWork, int currentInSet);

private slots:
    void onTick();

private:
    void advanceSession();
    void loadSession(SessionType s);
    int  secsForSession(SessionType s) const;

    QTimer* m_tick;

    int m_workSecs        = 25 * 60;
    int m_shortSecs       = 5  * 60;
    int m_longSecs        = 15 * 60;
    int m_cyclesUntilLong = 4;

    int m_completedWorkSessions = 0;
    int m_remainingSecs         = 0;
    int m_totalSecs             = 0;

    SessionType m_session = SessionType::Work;
    TimerState  m_state   = TimerState::Idle;
};

#endif // POMODOROTIMER_H
