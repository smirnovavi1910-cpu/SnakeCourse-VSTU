#include <QCoreApplication>//класс приложения без графической подсистемы
#include "server.h"//подключаем класс сервера

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);//создание консольного приложения без поддержки GUI
    //устанавливаем методанные сервиса
    QCoreApplication::setApplicationName("SnakeServer");
    QCoreApplication::setOrganizationName("VSTU");
    //создаем экземпляр игрового TCP-сервера
    SnakeServer server;
    if(!server.startServer(12345)){//запускаем сервер на порту 12345
        return 1;//завершить к кодом ошибка, если порт занят
    }
    //запускаем неблокирующий цикл обработки сетевых событий
    return app.exec();
}
