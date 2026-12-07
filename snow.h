#ifndef SNOW_H
#define SNOW_H

#include <QWidget>
#include <QPointF>
#include <QVector>
class QResizeEvent;

class QTimer;
class QPaintEvent;

class Snow : public QWidget
{
    Q_OBJECT

public:
    Snow(QWidget* parent = nullptr);

    void startSnow();
    void stopSnow();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    struct Snowflake
    {
        QPointF position;
        qreal speed;
        qreal size;
    };

    QVector<Snowflake> snowflakes;
    QTimer* snowTimer;

    void updateSnow();
};

#endif // SNOW_H