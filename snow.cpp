#include "snow.h"

#include <QPainter>
#include <QTimer>
#include <QRandomGenerator>
#include <QResizeEvent>

Snow::Snow(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_TranslucentBackground);

    snowTimer = new QTimer(this);
    connect(snowTimer, &QTimer::timeout, this, &Snow::updateSnow);
}

void Snow::startSnow()
{
    if (width() <= 0 || height() <= 0) return;
    snowflakes.clear();

    for (int i = 0; i < 100; i++)
    {
        Snowflake flake;

        flake.position = QPointF(
            QRandomGenerator::global()->bounded(width()),
            QRandomGenerator::global()->bounded(height())
            );

        flake.speed = QRandomGenerator::global()->generateDouble() * 2.0 + 1.0;
        flake.size = QRandomGenerator::global()->generateDouble() * 4.0 + 2.0;

        snowflakes.append(flake);
    }

    show();
    snowTimer->start(30);
    update();
}

void Snow::stopSnow()
{
    snowTimer->stop();
    snowflakes.clear();
    hide();
    update();
}

void Snow::updateSnow()
{
    for (int i = 0; i < snowflakes.size(); i++)
    {
        snowflakes[i].position.setY(snowflakes[i].position.y() + snowflakes[i].speed);
        snowflakes[i].position.setX(snowflakes[i].position.x() + 0.4);

        if (snowflakes[i].position.y() > height())
        {
            snowflakes[i].position.setY(0);
            snowflakes[i].position.setX(QRandomGenerator::global()->bounded(width()));
        }

        if (snowflakes[i].position.x() > width())
        {
            snowflakes[i].position.setX(0);
        }
    }

    update();
}

void Snow::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(255, 255, 255, 210));

    for (int i = 0; i < snowflakes.size(); i++)
    {
        painter.drawEllipse(snowflakes[i].position, snowflakes[i].size / 2, snowflakes[i].size / 2);
    }
}
void Snow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    for (int i = 0; i < snowflakes.size(); i++)
    {
        snowflakes[i].position.setX(QRandomGenerator::global()->bounded(width()));
        snowflakes[i].position.setY(QRandomGenerator::global()->bounded(height()));
    }

    update();
}