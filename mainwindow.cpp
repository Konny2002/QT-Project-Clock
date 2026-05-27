#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "circularprogress.h"
#include "settingsdialog.h"

#include <QApplication>
#include <QFile>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPainter>
#include <QPushButton>
#include <QSettings>
#include <QSystemTrayIcon>
#include <QToolButton>
#include <QVBoxLayout>

static QIcon makeTrayIcon()
{
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setBrush(QColor("#E06C75"));
    p.setPen(Qt::NoPen);
    p.drawEllipse(4, 4, 56, 56);
    p.setBrush(QColor("#1E2127"));
    p.drawEllipse(20, 20, 24, 24);
    return QIcon(pm);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_timer(new PomodoroTimer(this))
{
    ui->setupUi(this);
    setWindowTitle(tr("Pomodoro"));

    // Load stylesheet
    QFile qss(QStringLiteral(":/styles.qss"));
    if (qss.open(QIODevice::ReadOnly))
        qApp->setStyleSheet(QString::fromUtf8(qss.readAll()));

    // Load persisted settings
    QSettings settings(QStringLiteral("Clock"), QStringLiteral("Pomodoro"));
    const int workMin   = settings.value("workMin",   25).toInt();
    const int shortMin  = settings.value("shortMin",   5).toInt();
    const int longMin   = settings.value("longMin",   15).toInt();
    const int cycles    = settings.value("cycles",     4).toInt();
    m_timer->setDurations(workMin, shortMin, longMin, cycles);

    // Build central widget
    auto *central = new QWidget;
    central->setObjectName("centralWidget");
    central->setAttribute(Qt::WA_StyledBackground, true);

    auto *titleLabel = new QLabel(tr("POMODORO"));
    titleLabel->setObjectName("titleLabel");

    m_settingsBtn = new QToolButton;
    m_settingsBtn->setObjectName("settingsBtn");
    m_settingsBtn->setText(QStringLiteral("⚙"));
    m_settingsBtn->setToolTip(tr("Settings"));
    m_settingsBtn->setCursor(Qt::PointingHandCursor);

    auto *topBar = new QHBoxLayout;
    topBar->setContentsMargins(0, 0, 0, 0);
    topBar->addWidget(titleLabel);
    topBar->addStretch();
    topBar->addWidget(m_settingsBtn);

    m_ring = new CircularProgress;

    auto *ringRow = new QHBoxLayout;
    ringRow->addStretch();
    ringRow->addWidget(m_ring);
    ringRow->addStretch();

    m_cycleLabel = new QLabel;
    m_cycleLabel->setObjectName("cycleLabel");
    m_cycleLabel->setAlignment(Qt::AlignCenter);

    m_startBtn = new QPushButton(tr("Start"));
    m_startBtn->setObjectName("startBtn");
    m_startBtn->setCursor(Qt::PointingHandCursor);
    m_resetBtn = new QPushButton(tr("Reset"));
    m_resetBtn->setCursor(Qt::PointingHandCursor);
    m_skipBtn  = new QPushButton(tr("Skip"));
    m_skipBtn->setCursor(Qt::PointingHandCursor);

    auto *controls = new QHBoxLayout;
    controls->addStretch();
    controls->addWidget(m_startBtn);
    controls->addSpacing(8);
    controls->addWidget(m_resetBtn);
    controls->addSpacing(8);
    controls->addWidget(m_skipBtn);
    controls->addStretch();

    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(28, 22, 28, 24);
    root->setSpacing(14);
    root->addLayout(topBar);
    root->addLayout(ringRow, /*stretch=*/1);
    root->addWidget(m_cycleLabel);
    root->addSpacing(6);
    root->addLayout(controls);

    setCentralWidget(central);
    resize(460, 620);

    // Connections
    connect(m_timer, &PomodoroTimer::tick,             this, &MainWindow::onTick);
    connect(m_timer, &PomodoroTimer::sessionChanged,   this, &MainWindow::onSessionChanged);
    connect(m_timer, &PomodoroTimer::stateChanged,     this, &MainWindow::onStateChanged);
    connect(m_timer, &PomodoroTimer::cycleCountChanged,this, &MainWindow::onCycleCountChanged);
    connect(m_timer, &PomodoroTimer::sessionCompleted, this, &MainWindow::onSessionCompleted);

    connect(m_startBtn,    &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(m_resetBtn,    &QPushButton::clicked, this, &MainWindow::onResetClicked);
    connect(m_skipBtn,     &QPushButton::clicked, this, &MainWindow::onSkipClicked);
    connect(m_settingsBtn, &QToolButton::clicked, this, &MainWindow::openSettings);

    // System tray
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        m_tray = new QSystemTrayIcon(makeTrayIcon(), this);
        m_tray->setToolTip(tr("Pomodoro"));
        m_tray->show();
        connect(m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason r){
            if (r == QSystemTrayIcon::Trigger) {
                showNormal();
                raise();
                activateWindow();
            }
        });
    } else {
        setWindowIcon(makeTrayIcon());
    }

    // Seed UI
    primeUI();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::primeUI()
{
    onSessionChanged(m_timer->session(), m_timer->totalSecs());
    onCycleCountChanged(m_timer->completedWork(), m_timer->currentCycleInSet());
    updateStartButton();
}

QString MainWindow::formatMMSS(int secs)
{
    if (secs < 0) secs = 0;
    const int m = secs / 60;
    const int s = secs % 60;
    return QString("%1:%2")
        .arg(m, 2, 10, QChar('0'))
        .arg(s, 2, 10, QChar('0'));
}

QColor MainWindow::accentForSession(SessionType s)
{
    switch (s) {
    case SessionType::Work:       return QColor("#E06C75");
    case SessionType::ShortBreak: return QColor("#56B6C2");
    case SessionType::LongBreak:  return QColor("#61AFEF");
    }
    return QColor("#E06C75");
}

QString MainWindow::labelForSession(SessionType s)
{
    switch (s) {
    case SessionType::Work:       return tr("WORK");
    case SessionType::ShortBreak: return tr("SHORT BREAK");
    case SessionType::LongBreak:  return tr("LONG BREAK");
    }
    return tr("WORK");
}

void MainWindow::updateStartButton()
{
    switch (m_timer->state()) {
    case TimerState::Idle:    m_startBtn->setText(tr("Start"));  break;
    case TimerState::Running: m_startBtn->setText(tr("Pause"));  break;
    case TimerState::Paused:  m_startBtn->setText(tr("Resume")); break;
    }
}

void MainWindow::onTick(int remainingSecs, double progress)
{
    m_ring->setTimeText(formatMMSS(remainingSecs));
    m_ring->setProgress(progress);
}

void MainWindow::onSessionChanged(SessionType session, int totalSecs)
{
    m_ring->setAccent(accentForSession(session));
    m_ring->setLabelText(labelForSession(session));
    m_ring->setTimeText(formatMMSS(totalSecs));
    m_ring->setProgress(0.0);
}

void MainWindow::onStateChanged(TimerState)
{
    updateStartButton();
}

void MainWindow::onCycleCountChanged(int /*completedWork*/, int currentInSet)
{
    QSettings settings(QStringLiteral("Clock"), QStringLiteral("Pomodoro"));
    const int cyclesTotal = settings.value("cycles", 4).toInt();
    m_cycleLabel->setText(tr("SESSION %1 OF %2").arg(currentInSet).arg(cyclesTotal));
}

void MainWindow::onSessionCompleted(SessionType finished, SessionType next)
{
    const QString title = tr("Pomodoro");
    QString body;
    if (finished == SessionType::Work && next == SessionType::ShortBreak)
        body = tr("Work session done. Time for a short break.");
    else if (finished == SessionType::Work && next == SessionType::LongBreak)
        body = tr("Great job! Take a long break.");
    else
        body = tr("Break over. Ready to focus?");

    if (m_tray && m_tray->isVisible()) {
        m_tray->showMessage(title, body, QSystemTrayIcon::Information, 5000);
    } else {
        auto *msg = new QMessageBox(QMessageBox::Information, title, body,
                                    QMessageBox::Ok, this);
        msg->setAttribute(Qt::WA_DeleteOnClose);
        msg->setWindowModality(Qt::NonModal);
        msg->show();
    }
    QApplication::beep();
}

void MainWindow::onStartClicked()
{
    switch (m_timer->state()) {
    case TimerState::Idle:    m_timer->start();  break;
    case TimerState::Running: m_timer->pause();  break;
    case TimerState::Paused:  m_timer->resume(); break;
    }
}

void MainWindow::onResetClicked()
{
    m_timer->reset();
}

void MainWindow::onSkipClicked()
{
    m_timer->skip();
}

void MainWindow::openSettings()
{
    QSettings settings(QStringLiteral("Clock"), QStringLiteral("Pomodoro"));
    const int workMin  = settings.value("workMin",  25).toInt();
    const int shortMin = settings.value("shortMin",  5).toInt();
    const int longMin  = settings.value("longMin", 15).toInt();
    const int cycles   = settings.value("cycles",   4).toInt();

    SettingsDialog dlg(workMin, shortMin, longMin, cycles, this);
    if (dlg.exec() != QDialog::Accepted) return;

    settings.setValue("workMin",  dlg.workMinutes());
    settings.setValue("shortMin", dlg.shortMinutes());
    settings.setValue("longMin",  dlg.longMinutes());
    settings.setValue("cycles",   dlg.cyclesUntilLong());

    m_timer->setDurations(dlg.workMinutes(), dlg.shortMinutes(),
                          dlg.longMinutes(), dlg.cyclesUntilLong());
    onCycleCountChanged(m_timer->completedWork(), m_timer->currentCycleInSet());
}
