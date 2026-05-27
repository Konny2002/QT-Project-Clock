#ifndef CIRCULARPROGRESS_H
#define CIRCULARPROGRESS_H

#include <QWidget>
#include <QColor>

class CircularProgress : public QWidget
{
    Q_OBJECT
public:
    explicit CircularProgress(QWidget *parent = nullptr);

    QSize sizeHint()             const override;
    QSize minimumSizeHint()      const override;
    bool  hasHeightForWidth()    const override;
    int   heightForWidth(int w)  const override;

public slots:
    void setProgress(double p);
    void setTimeText(const QString &t);
    void setLabelText(const QString &t);
    void setAccent(const QColor &c);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double  m_progress  = 0.0;
    QString m_timeText  = QStringLiteral("25:00");
    QString m_labelText = QStringLiteral("WORK");
    QColor  m_accent    = QColor("#E06C75");
    int     m_ringThick = 14;
};

#endif // CIRCULARPROGRESS_H
