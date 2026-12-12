#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QTimer>
#include <snakelogic.h>

class GameBoard : public QWidget{
    Q_OBJECT

public:
    explicit GameBoard(QWidget *parent = nullptr);
    void startGame();
    void pauseGame();

signals:
    void scoreChanged(int score);
    void gameOver(int finalScore);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onTick();

private:
    SnakeLogic m_logic;
    QTimer *m_timer;
    const int CELL_SIZE = 20;
};

#endif
