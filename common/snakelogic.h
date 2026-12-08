#ifndef SNACELOGIC_H
#define SNACELOGIC_H

#include <QPoint>
#include <QVector>//Хранение сегментов тела
//направление движения змейки
enum class Direction {
    Up, //вверх по у (<-)
    Down,//вниз по у (->)
    Left,// влево по х (<-)
    Right//вправо (->)
};

class SnakeLogic{
public:
    SnakeLogic(int width = 20, int height = 20); //размеры сетки поля
    void resetGame();//начальное состояние игры
    void setDirection(Direction dir);//задание направления след хода
    void step();//выполнить 1 шаг игрового времени
    bool isGameOver() const; //закончилась ли игра?
    int getScore() const; //количество набранных очков
    QVector<QPoint> getSnake() const;//координаты всех сегментов тела (1-голова)
    QPoint getFood() const; //координаты еды
    int getWidget() const;//размеры сетки
    int getHeight() const;

private:
    void spawnFood();//генерация новой позиции на свободном месте

    int m_width;//ширина в ячейках
    int m_height; //высота в ячейках
    QVector<QPoint> m_snake; // массив точек тела змейки
    Direction m_dir; // текущее направление движения
    Direction m_nextdir; // запланированное на след шаг направление
    QPoint m_food; //координата ячейки еды
    int m_score; //счетчик очков
    bool m_gameOver; //состояние окончания игры
};

#endif
