#include "server.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <algorithm>
#include <QDebug>
#include <QUrl>
#include <QNetworkRequest>

SnakeServer::SnakeServer(QObject *parent):
    QTcpServer(parent),
    m_lastQuote("Продолжай ползти вперед! (Офлайн цитата)")
{
    loadLeaderboard();//читаем существующие рекорды из файла
    m_netManager = new QNetworkAccessManager(this);
    connect(m_netManager, &QNetworkAccessManager::finished, this, &SnakeServer::onQuoteReply);
    fetchQuote();
    connect(this, &QTcpServer::newConnection, this, &SnakeServer::onNewConnection);
}

// запуск просушивания указанного порта
bool SnakeServer::startServer(quint16 port){
    if (!this->listen(QHostAddress::Any, port)){
        qDebug() << "Не удается запустить сервер:" << errorString();
        return false;
    }
    qDebug() << "Сервер запущен и слушает порт:" << port;
    return true;
}

//подключение нового игрового клиента
void SnakeServer::onNewConnection(){
    QTcpSocket *clientSocket = this->nextPendingConnection();//извлекаем соединение
    m_clients.append(clientSocket);//сохраняем в скписок
    qDebug() << "Новый клиент подключен:" << clientSocket->peerAddress().toString();
    connect(clientSocket, &QTcpSocket::readyRead, this, &SnakeServer::onClientReadyRead);
    connect(clientSocket, &QTcpSocket::disconnected, this, &SnakeServer::onClientDisconnected);
    sendLeaderboardToClient(clientSocket);
}

//слот отключения игрового клиента
void SnakeServer::onClientDisconnected(){
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (clientSocket){
        m_clients.removeOne(clientSocket);//удаляем из активных соединений
        clientSocket->deleteLater();//освобождение памяти
        qDebug() << "Клиент отключен.";
    }
}

void SnakeServer::onClientReadyRead() {
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) return;
    while (clientSocket->canReadLine()) {
        QByteArray data = clientSocket->readLine().trimmed();
        if (data.isEmpty()) continue;
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            QString name = obj["name"].toString("Аноним");
            int score = obj["score"].toInt(0);
            qDebug() << "Получен результат от" << name << ":" << score;

            // проверяем, есть ли уже игрок с таким именем
            bool playerExists = false;
            for (auto &item : m_records) {
                if (item.name.toLower() == name.toLower()) {
                    // игрок уже в таблице: обновляем его личный рекорд
                    if (score > item.score) {
                        item.score = score;
                    }
                    playerExists = true;
                    break;
                }
            }

            // если такого игрока не было - добавляем
            if (!playerExists) {
                m_records.append({name, score});
            }

            // сортируем рекорды по убыванию
            std::sort(m_records.begin(), m_records.end(), [](const RecordItem &a, const RecordItem &b) {
                return a.score > b.score;
            });

            // оставляем только топ-10
            if (m_records.size() > 10) {
                m_records.resize(10);
            }

            saveLeaderboard(); // сохраняем обновления на диск
            fetchQuote();      // запрашиваем свежую цитату под новый рекорд

            // рассылаем обновленные данные всем подключенным клиентам
            for (QTcpSocket *s : m_clients) {
                sendLeaderboardToClient(s);
            }
        }
    }
}

void SnakeServer::sendLeaderboardToClient(QTcpSocket *client) {
    if (!client || client->state() != QAbstractSocket::ConnectedState) return;
    QJsonObject root;
    QJsonArray leadersArr;
    // формируем JSON-массив лидеров
    for (const auto &item : m_records) {
        QJsonObject rec;
        rec["name"] = item.name;
        rec["score"] = item.score;
        leadersArr.append(rec);
    }
    root["leaders"] = leadersArr; // массив рекордов
    root["quote"] = m_lastQuote;  // мотивационная цитата
    QJsonDocument doc(root);
    client->write(doc.toJson(QJsonDocument::Compact) + "\n");
}

void SnakeServer::loadLeaderboard() {
    m_records.clear();
    QFile file("leaderboard.json");
    if (!file.open(QIODevice::ReadOnly)) {
        m_records.append({"Енакентий_45", 120});
        m_records.append({"Василий", 80});
        return;
    }
    QByteArray data = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isArray()) {
        QJsonArray arr = doc.array();
        for (const auto &val : arr) {
            QJsonObject obj = val.toObject();
            m_records.append({obj["name"].toString(), obj["score"].toInt()});
        }
    }
}

void SnakeServer::saveLeaderboard() {
    QFile file("leaderboard.json");
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Не удалось открыть файл для записи рекордов!";
        return;
    }
    QJsonArray arr;
    for (const auto &item : m_records) {
        QJsonObject obj;
        obj["name"] = item.name;
        obj["score"] = item.score;
        arr.append(obj);
    }
    QJsonDocument doc(arr);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

// выполнение внешнего HTTP GET-запроса к публичному REST API dummyjson.com
void SnakeServer::fetchQuote() {
    QUrl url("https://dummyjson.com/quotes/random");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "SnakeServer-VSTU/1.0");
    m_netManager->get(request); // отправляем асинхронный HTTP GET запрос
}

// обработка ответа от внешнего веб-сервиса
void SnakeServer::onQuoteReply(QNetworkReply *reply) {
    reply->deleteLater();
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            QString quote = obj["quote"].toString();
            QString author = obj["author"].toString();
            if (!quote.isEmpty()) {
                m_lastQuote = QString("\"%1\" — %2").arg(quote).arg(author);
                qDebug() << "Получена новая цитата из REST API:" << m_lastQuote;
                return;
            }
        }
    } else {
        qDebug() << "Ошибка обращения к REST API:" << reply->errorString();
        m_lastQuote = "Ошибки делают тебя опытнее! (Офлайн-цитата)";
    }
}
