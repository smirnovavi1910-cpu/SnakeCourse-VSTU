#include <QApplication>
#include "mainwindow.h"
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationDisplayName("SnakeClient");
    QApplication::setOrganizationName("VSTU");
    //создаём и показываем главное окно на экране
    MainWindow window;
    window.show();
    //запускаем бесконечный главный цикл обработки событий интерфейса (Event Loop)
    return app.exec();
}
