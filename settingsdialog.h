#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

class QSpinBox;

class SettingsDialog : public QDialog
{
    Q_OBJECT
public:
    SettingsDialog(int workMin, int shortMin, int longMin, int cyclesUntilLong,
                   QWidget *parent = nullptr);

    int workMinutes()      const;
    int shortMinutes()     const;
    int longMinutes()      const;
    int cyclesUntilLong()  const;

private slots:
    void restoreDefaults();

private:
    QSpinBox *m_work;
    QSpinBox *m_short;
    QSpinBox *m_long;
    QSpinBox *m_cycles;
};

#endif // SETTINGSDIALOG_H
