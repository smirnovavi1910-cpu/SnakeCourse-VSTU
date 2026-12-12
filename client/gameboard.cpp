#include "gameboard.h"
#include <QPainter>
#include <QKeyEvent>
GameBoard::GameBoard(QWidget *parent):
    QWidget(parent),
    m_logic(20, 20)
{
    setFixedSize(m_logic.getWidth() * CELL_SIZE, m_logic.getHeight() * CELL_SIZE);//фаутический размер виджена 400*400
    setFocusPolicy(Qt::StrongFocus);//разрегение принимать клавиатурный фокус
    m_timer = new QTimer(this);//объект таймера
    connect(m_timer, &QTimer::timeout, this, &GameBoard::onTick);// связываем сигналы и слоты такта игры
}
//запуск игрового прицесса
void GameBoard::startGame(){
    m_logic.resetGame();//сбрасываем логику
    emit scoreChanged(0);//оповещение об онулировании счета
    m_timer->start(150);//запускаем тики таймера в 150 милисек
    setFocus();//забираем сокус ввода на себя
    update();//первая перерисовка поля
}
//пауза
void GameBoard::pauseGame(){
    m_timer->stop();
}
//такт игры
void GameBoard::onTick(){
    m_logic.step();//просчитываем след шаг игры
    if (m_logic.isGameOver()){//проверяем не наступио ли паражение
        m_timer->stop();//щстанавливаем игру
        emit gameOver(m_logic.getScore());//генерируем сиграл финала с очками
    } else{
        emit scoreChanged(m_logic.getScore());//оповещаем о тек очках
    }
    update();//запрашиваем перерисовку окна
}
//отрисовка игрового поля
void GameBoard::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);//подавляем предупреждение компилятора о неиспользуемом аргументе
    QPainter painter(this);//инструмент отрисовки для тек виджета
    painter.setRenderHint(QPainter::Antialiasing);// сглаживание углов
    painter.fillRect(rect(), QColor(15, 23, 42));//залифка фона темным цветом
    painter.setPen(QColor(30, 41, 59)); //рисуем сетку тонкими линиями
    for (int x = 0; x <= width(); x += CELL_SIZE) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y <= height(); y += CELL_SIZE) {
        painter.drawLine(0, y, width(), y);
    }
    //рисуем еду
    QPoint food = m_logic.getFood();
    painter.setBrush(QColor(244, 63, 94)); // красный цвет заливк
    painter.setPen(Qt::NoPen);             // без контура
    painter.drawEllipse(food.x() * CELL_SIZE + 2, food.y() * CELL_SIZE + 2, CELL_SIZE - 4, CELL_SIZE - 4);
    //рисуем сегменты змейки
    QVector<QPoint> snake = m_logic.getSnake();
    for (int i = 0; i < snake.size(); ++i){
        if (i == 0){
            painter.setBrush(QColor(16, 185, 129));//голова ярким изумрудным цветом
        } else {
            painter.setBrush(QColor(5, 150, 105));//сегменты тела более темный
        }//скругленный прямоугольник сегмента
        painter.drawRoundedRect(snake[i].x() * CELL_SIZE + 1, snake[i].y() * CELL_SIZE + 1, CELL_SIZE - 2, CELL_SIZE - 2, 4, 4);
    }
}
// обработка нажатия клавишь
void GameBoard::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        m_logic.setDirection(Direction::Up);
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        m_logic.setDirection(Direction::Down);
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        m_logic.setDirection(Direction::Left);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        m_logic.setDirection(Direction::Right);
        break;
    default:
        QWidget::keyPressEvent(event); //остальные клавиши передаём базовому классу
    }
}
