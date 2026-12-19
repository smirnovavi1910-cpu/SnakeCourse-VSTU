#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>//класс прослушивания входящих тср-подключений
#include <QTcpSocket>//класс клиентского сетевого соединения
#include <QNetworkAccessManager>//клас отправки асинхронных HTTP REST-запросов
#include <QNetworkReply>//класс ответа внешнего HTTP-сервера
#include <QJsonArray>//работа с ассивами в форме JSON
#include <QVector>//вектор QT
//структура для 1 записи рекорда игрока
struct RecordItem{
    QString name;//имя
    int score;//очки
};

class SnakeServer : public QTcpServer{
    Q_OBJECT

public:
    explicit SnakeServer(QObject *parent = nullptr);//конструктор
    bool startServer(quint16 port = 12345);//запус прослушивания порта

private slots:
    void onNewConnection();//слот подключение нового клиента
    void onClientDisconnected();//слот отключения клиента
    void onClientReadyRead();//слот получения данных от игрока по tCP
    void onQuoteReply(QNetworkReply *reply);//слот получения HTTP-ответа от веб-сервера

private:
    void loadLeaderboard();//считать рекорды с диска из Leaderboard.json
    void saveLeaderboard();//записаь рекорд на диск в Leardboard.json
    void fetchQuote();//отправить HTTP GET-запрос к dummyjson.com
    void sendLeaderboardToClient(QTcpSocket *client);//отправить json клиенту

    QVector<QTcpSocket*> m_clients;//список подключенных сокетов игроков
    QVector<RecordItem> m_records;//список сохраненных рекордов
    QNetworkAccessManager *m_netManager;//менеджер Http-запросов
    QString m_lastQuote;//последняя загруженная цитата
};
#endif
