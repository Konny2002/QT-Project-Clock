#include "circularprogress.h"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>

CircularProgress::CircularProgress(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

QSize CircularProgress::sizeHint() const          { return QSize(320, 320); }
QSize CircularProgress::minimumSizeHint() const   { return QSize(200, 200); }
bool  CircularProgress::hasHeightForWidth() const { return true; }
int   CircularProgress::heightForWidth(int w) const { return w; }

void CircularProgress::setProgress(double p)
{
    p = qBound(0.0, p, 1.0);
    if (qFuzzyCompare(p, m_progress)) return;
    m_progress = p;
    update();
}

void CircularProgress::setTimeText(const QString &t)
{
    if (t == m_timeText) return;
    m_timeText = t;
    update();
}

void CircularProgress::setLabelText(const QString &t)
{
    if (t == m_labelText) return;
    m_labelText = t;
    update();
}

void CircularProgress::setAccent(const QColor &c)
{
    if (c == m_accent) return;
    m_accent = c;
    update();
}

void CircularProgress::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int side = qMin(width(), height());
    const int thick = qMax(8, side / 22);
    const QRectF rect(
        (width()  - side) / 2.0 + thick / 2.0,
        (height() - side) / 2.0 + thick / 2.0,
        side - thick,
        side - thick);

    // Track
    QPen track(QColor("#2C313A"));
    track.setWidth(thick);
    track.setCapStyle(Qt::FlatCap);
    p.setPen(track);
    p.drawArc(rect, 0, 360 * 16);

    // Progress arc (clockwise from 12 o'clock)
    if (m_progress > 0.0) {
        QPen arc(m_accent);
        arc.setWidth(thick);
        arc.setCapStyle(Qt::RoundCap);
        p.setPen(arc);
        const int startAngle = 90 * 16;
        const int spanAngle  = -int(m_progress * 360.0 * 16.0);
        p.drawArc(rect, startAngle, spanAngle);
    }

    // Time text
    QFont timeFont = p.font();
    timeFont.setPixelSize(qMax(18, side / 6));
    timeFont.setWeight(QFont::DemiBold);
    p.setFont(timeFont);
    p.setPen(QColor("#FFFFFF"));
    QFontMetrics fmTime(timeFont);
    const int timeH = fmTime.height();

    // Label text
    QFont labelFont = p.font();
    labelFont.setPixelSize(qMax(10, side / 18));
    labelFont.setLetterSpacing(QFont::AbsoluteSpacing, 3);
    labelFont.setWeight(QFont::Bold);

    QFontMetrics fmLabel(labelFont);
    const int labelH = fmLabel.height();
    const int gap = side / 40;

    const int totalH = timeH + gap + labelH;
    const int cy = height() / 2;
    QRect timeRect (0, cy - totalH / 2,                    width(), timeH);
    QRect labelRect(0, cy - totalH / 2 + timeH + gap,      width(), labelH);

    p.drawText(timeRect, Qt::AlignCenter, m_timeText);

    p.setFont(labelFont);
    p.setPen(m_accent);
    p.drawText(labelRect, Qt::AlignCenter, m_labelText.toUpper());
}
