#include "mainwindow.h"
#include <QHBoxLayout>//горизонтальный компоновщик виджетов
#include <QVBoxLayout>//вертикальный компоновщик виджетов
#include <QMessageBox>//всплывающее диалоговое окно сообщений
#include <QJsonDocument>//класс для парсинга и сериализации JSON
#include <QJsonObject>//класс JSON-объекта
#include <QJsonArray>//класс JSON-массива
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi(); //инициализируем и расставляем элементы управления
    //создаём клиентский TCP-сокет
    m_socket = new QTcpSocket(this);
    //связываем сигналы сокета с нашими слотами-обработчиками
    connect(m_socket, &QTcpSocket::connected, this, &MainWindow::onSocketConnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &MainWindow::onSocketReadyRead);
    connect(m_socket, &QTcpSocket::errorOccurred, this, &MainWindow::onSocketError);
    //подключаемся к локальному игровому серверу на порт 12345
    m_socket->connectToHost("127.0.0.1", 12345);
}
MainWindow::~MainWindow() {
    //при закрытии корректно отключаем сетевое соединение
    if (m_socket->isOpen()) {
        m_socket->disconnectFromHost();
    }
}
//создание пользовательского интерфейса
void MainWindow::setupUi() {
    setWindowTitle("Змейка"); //заголовок окна
    //создаём центральный виджет-контейнер
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    //главный горизонтальный макет: слева игра, справа панель управления
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    //создаём экземпляр игрового поля
    m_board = new GameBoard(this);
    mainLayout->addWidget(m_board); //добавляем поле в левую часть окна
    //правая панель управления (вертикальный макет)
    QVBoxLayout *sideLayout = new QVBoxLayout();
    //метка счёта
    m_scoreLabel = new QLabel("Очки: 0", this);
    m_scoreLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #10b981;");
    sideLayout->addWidget(m_scoreLabel);
    //поле ввода имени игрока
    sideLayout->addWidget(new QLabel("Имя игрока:", this));
    m_nameEdit = new QLineEdit("Игрок", this);
    sideLayout->addWidget(m_nameEdit);
    //кнопка старта
    m_startBtn = new QPushButton("Начать новую игру", this);
    m_startBtn->setStyleSheet("background-color: #10b981; color: white; padding: 8px; font-weight: bold;");
    connect(m_startBtn, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    sideLayout->addWidget(m_startBtn);
    //окно для отображения таблицы лучших результатов
    sideLayout->addWidget(new QLabel("Таблица рекордов (с сервера):", this));
    m_leaderBoard = new QTextEdit(this);
    m_leaderBoard->setReadOnly(true); //запрещаем пользователю стирать таблицу
    sideLayout->addWidget(m_leaderBoard);
    //блок для цитаты с внешнего API
    sideLayout->addWidget(new QLabel("Цитата дня (DummyJSON REST API):", this));
    m_quoteLabel = new QLabel("Ожидание ответа от сервера...", this);
    m_quoteLabel->setWordWrap(true); // Автоматический перенос строк текста
    m_quoteLabel->setStyleSheet("font-style: italic; color: #94a3b8; background: #1e293b; padding: 6px; border-radius: 4px;");
    sideLayout->addWidget(m_quoteLabel);
    //добавляем правую колонку в общий интерфейс
    mainLayout->addLayout(sideLayout);
    //соединяем сигналы игрового поля с окном
    connect(m_board, &GameBoard::scoreChanged, this, &MainWindow::onScoreChanged);
    connect(m_board, &GameBoard::gameOver, this, &MainWindow::onGameOver);
}
//нажатие на кнопку старта игры
void MainWindow::onStartClicked() {
    m_board->startGame(); //запускаем механику в поле
}
//обновление текста на табло счёта
void MainWindow::onScoreChanged(int score) {
    m_scoreLabel->setText(QString("Очки: %1").arg(score));
}
//окончание игры: вывод сообщения и отправка рекорда по сети
void MainWindow::onGameOver(int finalScore) {
    QMessageBox::information(this, "Игра окончена!",
                             QString("Вы набрали: %1 очков!").arg(finalScore));
    //проверяем, подключены ли мы к нашему серверу
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        //формируем JSON-пакет с результатом партии
        QJsonObject obj;
        obj["name"] = m_nameEdit->text().trimmed(); //имя из поля ввода
        obj["score"] = finalScore;                  //финальный счёт
        QJsonDocument doc(obj);
        //отправляем JSON с символом переноса строки в качестве разделителя пакетов
        m_socket->write(doc.toJson(QJsonDocument::Compact) + "\n");
    } else {
        m_quoteLabel->setText("Внимание: сервер оффлайн. Рекорд не сохранён.");
    }
}
//слот успешного соединения сокета с сервером
void MainWindow::onSocketConnected() {
    m_quoteLabel->setText("Успешно подключено к игровому серверу!");
}
//слот получения данных из TCP-сокета от сервера
void MainWindow::onSocketReadyRead() {
    //читаем все поступившие строки по очереди
    while (m_socket->canReadLine()) {
        QByteArray line = m_socket->readLine().trimmed();
        if (line.isEmpty()) continue;
        //разбираем входящий JSON-документ
        QJsonDocument doc = QJsonDocument::fromJson(line);
        if (!doc.isObject()) continue;
        QJsonObject root = doc.object();
        //извлекаем и форматируем таблицу рекордов
        if (root.contains("leaders") && root["leaders"].isArray()) {
            QJsonArray arr = root["leaders"].toArray();
            QString text = "";
            int rank = 1;
            for (const QJsonValue &val : arr) {
                QJsonObject item = val.toObject();
                text += QString("%1. %2 — %3 очков\n")
                            .arg(rank++)
                            .arg(item["name"].toString())
                            .arg(item["score"].toInt());
            }
            m_leaderBoard->setText(text); //обновляем текстовое поле
        }
        //извлекаем цитату внешнего веб-сервиса
        if (root.contains("quote")) {
            m_quoteLabel->setText(root["quote"].toString());
        }
    }
}
//слот ошибки соединения с сервером
void MainWindow::onSocketError() {
    m_quoteLabel->setText("Ошибка сети: сервер недоступен (127.0.0.1:12345)");
}
