#include "snakelogic.h"
#include <QRandomGenerator>//Случайные числа генерация

SnakeLogic::SnakeLogic(int width, int height):
    m_width(width),
    m_height(height),
    m_score(0),
    m_gameOver(false),
    m_dir(Direction::Right),
    m_nextDir(Direction::Right)
{
    resetGame();//начальная расстановка змейки и яблока
}

void SnakeLogic::resetGame(){
    m_snake.clear();
    int startX = 5;
    int startY = 5;
    m_snake.append(QPoint(startX, startY));//голова
    m_snake.append(QPoint(startX-1, startY));//туловище
    m_snake.append(QPoint(startX-2, startY));//хвост
    m_dir = Direction::Right;//начальное направление
    m_nextDir = Direction::Right;//направление след шага
    m_score = 0;//обнуление тек счета
    m_gameOver = false;//сброс флага завершения игры
    spawnFood();//резмещаем первое яблоко на поле
}

//задание курса змейки с проверкой поворона на 180
void SnakeLogic::setDirection(Direction dir){
    if (m_dir == Direction::Right && dir == Direction::Left) return;
    if (m_dir == Direction::Left && dir == Direction::Right) return;
    if (m_dir == Direction::Up && dir == Direction::Down) return;
    if (m_dir == Direction::Down && dir == Direction::Up) return;
    m_nextDir = dir;//сохраняем в буф обмена след шага, чтобы избежать ошибок поворота
}

Direction SnakeLogic::getDirection() const {
    return m_dir;
}

//вычисление одного шага перемешения
void SnakeLogic::step() {
    if (m_gameOver) return;
    m_dir = m_nextDir;//фиксируем тек направление
    QPoint head = m_snake.first();//получаем тек коорд головы
    QPoint newHead = head;//создаем точку для вычисления новой позиции головы
    //расчет новой позиции
    switch (m_dir){
    case Direction::Up: newHead.ry() -= 1; break;//вверх
    case Direction::Down: newHead.ry() += 1; break;//вниз
    case Direction::Left: newHead.rx() -= 1; break;//влево
    case Direction::Right: newHead.rx() += 1; break;//вправо
    }
    //проверка столкновений с границами
    if (newHead.x() < 0 || newHead.x() >= m_width || newHead.y() < 0 || newHead.y() >= m_height){
        m_gameOver = true;
        return;
    }
    //проверка столкновения с туловищем
    for (int i = 0; i < m_snake.size(); ++i){
        if (m_snake[i] == newHead){
            m_gameOver = true;
            return;
        }
    }
    // втавляем новую голову в начало вектора сегмента
    m_snake.prepend(newHead);
    //проверка поедания яблока
    if (newHead == m_food){
        m_score += 10;
        spawnFood();
    } else {
        m_snake.removeLast();//не сьели - удалить последний сегмент хвостовой сохраняя длину
    }
}

//генерации координат для яблока
void SnakeLogic::spawnFood(){
    bool onSnake = true;//попали ли в тело змейки
    while (onSnake) {
        int fx = QRandomGenerator::global()->bounded(m_width);
        int fy = QRandomGenerator::global()->bounded(m_height);
        m_food = QPoint(fx, fy);
        onSnake = false;
        //проверка не занята ли ячейка каким-либо звеном змейки
        for (const QPoint &segment : m_snake){
            if (segment == m_food){
                onSnake = true;
                break;
            }
        }
    }
}

// генераторы состояния игры
bool SnakeLogic::isGameOver() const { return m_gameOver; }
int SnakeLogic::getScore() const { return m_score; }
QVector<QPoint> SnakeLogic::getSnake() const { return m_snake; }
QPoint SnakeLogic::getFood() const { return m_food; }
void SnakeLogic::setFood(const QPoint& food) { m_food = food; }
int SnakeLogic::getWidth() const { return m_width; }
int SnakeLogic::getHeight() const { return m_height; }
