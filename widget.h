#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "live.h"

class QTimer;

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void onStartStop();
    void onNext();
    void onClear();
    void onRandom();
    void onTimeout();

private:
    Live *game;
    QTimer *timer;
    int cellSize = 20;
    bool isRunning = false;
};

#endif // WIDGET_H
