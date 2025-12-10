#include "widget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QTimer>
#include <QPushButton>
#include "live.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(800, 600);

    game = new Live(30, 40);
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Widget::onTimeout);

    QPushButton *btnStartStop = new QPushButton("Старт/Стоп", this);
    btnStartStop->setGeometry(10, 10, 100, 30);
    connect(btnStartStop, &QPushButton::clicked, this, &Widget::onStartStop);

    QPushButton *btnNext = new QPushButton("Следующий шаг", this);
    btnNext->setGeometry(120, 10, 120, 30);
    connect(btnNext, &QPushButton::clicked, this, &Widget::onNext);

    QPushButton *btnClear = new QPushButton("Очистить", this);
    btnClear->setGeometry(250, 10, 100, 30);
    connect(btnClear, &QPushButton::clicked, this, &Widget::onClear);

    QPushButton *btnRandom = new QPushButton("Случайно", this);
    btnRandom->setGeometry(360, 10, 100, 30);
    connect(btnRandom, &QPushButton::clicked, this, &Widget::onRandom);
}

Widget::~Widget() {
    delete game;
}

void Widget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(0, 0, width(), height(), Qt::white);

    painter.setPen(Qt::gray);
    for (int i = 0; i <= game->getRows(); ++i)
        painter.drawLine(0, i * cellSize, game->getCols() * cellSize, i * cellSize);
    for (int j = 0; j <= game->getCols(); ++j)
        painter.drawLine(j * cellSize, 0, j * cellSize, game->getRows() * cellSize);

    painter.setBrush(Qt::black);
    for (int i = 0; i < game->getRows(); ++i)
        for (int j = 0; j < game->getCols(); ++j)
            if (game->getCell(i, j))
                painter.drawRect(j * cellSize, i * cellSize, cellSize, cellSize);
}

void Widget::mousePressEvent(QMouseEvent *event) {
    int col = event->x() / cellSize;
    int row = event->y() / cellSize;
    if (row >= 0 && row < game->getRows() && col >= 0 && col < game->getCols()) {
        bool alive = game->getCell(row, col);
        game->setCell(row, col, !alive);
        update();
    }
}

void Widget::onStartStop() {
    isRunning = !isRunning;
    if (isRunning)
        timer->start(200);
    else
        timer->stop();
}

void Widget::onNext() {
    game->nextGeneration();
    update();
}

void Widget::onClear() {
    game->clear();
    update();
}

void Widget::onRandom() {
    game->randomize();
    update();
}

void Widget::onTimeout() {
    game->nextGeneration();
    update();
}
