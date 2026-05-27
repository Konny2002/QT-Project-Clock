#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "pomodorotimer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class CircularProgress;
class QLabel;
class QPushButton;
class QToolButton;
class QSystemTrayIcon;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onTick(int remainingSecs, double progress);
    void onSessionChanged(SessionType session, int totalSecs);
    void onStateChanged(TimerState state);
    void onCycleCountChanged(int completedWork, int currentInSet);
    void onSessionCompleted(SessionType finished, SessionType next);
    void onStartClicked();
    void onResetClicked();
    void onSkipClicked();
    void openSettings();

private:
    static QString formatMMSS(int secs);
    static QColor  accentForSession(SessionType s);
    static QString labelForSession(SessionType s);
    void           primeUI();
    void           updateStartButton();

    Ui::MainWindow   *ui;
    PomodoroTimer    *m_timer;
    CircularProgress *m_ring;
    QLabel           *m_cycleLabel;
    QPushButton      *m_startBtn;
    QPushButton      *m_resetBtn;
    QPushButton      *m_skipBtn;
    QToolButton      *m_settingsBtn;
    QSystemTrayIcon  *m_tray = nullptr;
};

#endif // MAINWINDOW_H
