#include <QtTest/QtTest>
#include "snakelogic.h"
class TestSnakeLogic: public QObject {
    Q_OBJECT
private slots:
    void init(); // каждый тест должен запускаться с новой логикой
    void testInitialState(); // проверка начального состояния игры сразу после старта
    void testStepForward(); // проверка шага змейки
    void testChangeDirection(); // корректна ли смена направления
    void testBlockReverseDirection(); // защита от поворота на 180 (нельзя)
    void testWallCollision(); // столкновение со стеной
    void testEatFood(); // рост длины и увеличение очков
    void testSelfCollision(); // столкновение с хвостом
    void testResetGame(); // проверка ф-и полного сброса
private:
    SnakeLogic* m_logic;
};
void TestSnakeLogic::init() {
    m_logic = new SnakeLogic(20, 20); // новый экземпляр логики 20 на 20
}
// стартовые параметры
void TestSnakeLogic::testInitialState() {
    QVERIFY(m_logic->isGameOver() == false); // проверяем, что в самом начале игра не закончилась
    QCOMPARE(m_logic->getScore(), 0); // счет в начале = 0
    QVector<QPoint> body = m_logic->getSnakeBody(); // получаем тело змейки
    QCOMPARE(body.size(), 3); // начальная длина = 3
    QCOMPARE(m_logic->getDirection(), SnakeLogic::Direction::Right); // начальное движение вправо
    QCOMPARE(body[0], QPoint(5, 5)); // проверяем начальные координаты (5; 5)
    QCOMPARE(body[1], QPoint(4, 5)); // координаты второго сегмента должны быть 4, 5
    QCOMPARE(body[2], QPoint(3, 5)); // координаты хвоста 3, 5
    delete m_logic; // освобождаем память после теста
}
// проверка обычного движения вперед
void TestSnakeLogic::testStepForward() {
    m_logic->step(); // делаем шаг по умолчанию вправо
    QVector<QPoint> body = m_logic->getSnakeBody(); // получаем тело
    QCOMPARE(body[0], QPoint(6, 5)); // голова должна переместиться на 6, 5
    QCOMPARE(body[1], QPoint(5, 5)); // второй сегмент на 5, 5
    QCOMPARE(body[2], QPoint(4, 5)); // хвост на 4, 5
    QCOMPARE(body.size(), 3);
    delete m_logic;
}
// проверка поворота
void TestSnakeLogic::testChangeDirection() {
    m_logic->setDirection(SnakeLogic::Direction::Down); // повернуть вниз
    m_logic->step(); // делаем шаг для применения нового направления
    QCOMPARE(m_logic->getDirection(), SnakeLogic::Direction::Down); // проверяем вниз ли точно
    QCOMPARE(m_logic->getSnakeBody()[0], QPoint(5, 6)); // голова должна перейти на 5, 6
    delete m_logic;
}
// проверка блокировки разворота на 180
void TestSnakeLogic::testBlockReverseDirection() {
    m_logic->setDirection(SnakeLogic::Direction::Left); // ползет вправо, пытаемся повернуть влево
    m_logic->step(); // делаем шаг игры
    QCOMPARE(m_logic->getDirection(), SnakeLogic::Direction::Right); // разворот должен остаться вправо, т.к. на 180 нельзя
    QCOMPARE(m_logic->getSnakeBody()[0], QPoint(6, 5)); // голова окажется на 6, 5
    delete m_logic;
}
// столкновение со стеной проверка
void TestSnakeLogic::testWallCollision() {
    for (int i = 0; i < 15; ++i) { // 15-й шаг вызовет удар о правую стену (X >= 20)
        m_logic->step();
    }
    QVERIFY(m_logic->isGameOver() == true); // проверка флага, игра окончена
    delete m_logic;
}
// проверка поедания яблока
void TestSnakeLogic::testEatFood() {
    m_logic->setFoodPosition(QPoint(6, 5)); // выставляем яблоко прямо перед лицом змейки
    int initialLength = m_logic->getSnakeBody().size(); // фиксируем исходную длину
    m_logic->step(); // шаг вперед на (6, 5)
    QCOMPARE(m_logic->getScore(), 10); // проверяем, что счет увеличился на 1
    QCOMPARE(m_logic->getSnakeBody().size(), initialLength + 1); // длина должна увеличиться на 1
    QVERIFY(m_logic->getFoodPosition() != QPoint(6, 5)); // еда должна переместиться в новую позицию
    delete m_logic;
}
// проверка врезания в саму себя
void TestSnakeLogic::testSelfCollision() {
    m_logic->setFoodPosition(QPoint(6, 5)); // растим до длины 5, кормим 2 раза
    m_logic->step();
    m_logic->setFoodPosition(QPoint(7, 5));
    m_logic->step();
    m_logic->setDirection(SnakeLogic::Direction::Down); // закручиваем кольцом змейку: вниз
    m_logic->step();
    m_logic->setDirection(SnakeLogic::Direction::Left); // влево
    m_logic->step();
    m_logic->setDirection(SnakeLogic::Direction::Up);   // вверх
    m_logic->step(); // голова пытается встать на (6, 5), где находится тело
    QVERIFY(m_logic->isGameOver() == true); // игра окончена должна быть
    delete m_logic;
}
// ПРОВЕРКА СБРОСА СОСТОЯНИЯ ИГРЫ К НАЧАЛУ
void TestSnakeLogic::testResetGame() {
    for (int i = 0; i < 20; ++i) { // делаем несколько движений и врезаемся в стену
        m_logic->step();
    }
    QVERIFY(m_logic->isGameOver() == true);
    m_logic->resetGame(); // вызываем метод перезапуска
    QVERIFY(m_logic->isGameOver() == false); // проверка, что всё вернулось в начальное состояние
    QCOMPARE(m_logic->getScore(), 0);
    QCOMPARE(m_logic->getSnakeBody().size(), 3);
    QCOMPARE(m_logic->getSnakeBody()[0], QPoint(5, 5));
    delete m_logic;
}
// макрос Qt, создающий ф-ю main для запуска всех тестов
QTEST_MAIN(TestSnakeLogic)
// подключаем сгенерированный мета-объектный класс
#include "test_logic.moc"
