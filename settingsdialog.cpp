#include "settingsdialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

static QSpinBox *makeSpin(int min, int max, int value, const QString &suffix)
{
    auto *s = new QSpinBox;
    s->setRange(min, max);
    s->setValue(value);
    s->setSuffix(suffix);
    s->setMinimumWidth(120);
    return s;
}

SettingsDialog::SettingsDialog(int workMin, int shortMin, int longMin, int cyclesUntilLong,
                               QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Settings"));
    setModal(true);

    m_work   = makeSpin(1, 120, workMin,         tr(" min"));
    m_short  = makeSpin(1, 60,  shortMin,        tr(" min"));
    m_long   = makeSpin(1, 60,  longMin,         tr(" min"));
    m_cycles = makeSpin(2, 10,  cyclesUntilLong, QString());

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->setSpacing(12);
    form->addRow(tr("Work duration:"),       m_work);
    form->addRow(tr("Short break:"),         m_short);
    form->addRow(tr("Long break:"),          m_long);
    form->addRow(tr("Cycles until long:"),   m_cycles);

    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok
                                     | QDialogButtonBox::Cancel
                                     | QDialogButtonBox::RestoreDefaults);
    connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(box->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked,
            this, &SettingsDialog::restoreDefaults);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 16);
    root->setSpacing(16);
    root->addLayout(form);
    root->addWidget(box);
}

int SettingsDialog::workMinutes()     const { return m_work->value(); }
int SettingsDialog::shortMinutes()    const { return m_short->value(); }
int SettingsDialog::longMinutes()     const { return m_long->value(); }
int SettingsDialog::cyclesUntilLong() const { return m_cycles->value(); }

void SettingsDialog::restoreDefaults()
{
    m_work->setValue(25);
    m_short->setValue(5);
    m_long->setValue(15);
    m_cycles->setValue(4);
}
