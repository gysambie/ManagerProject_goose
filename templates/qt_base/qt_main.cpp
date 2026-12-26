#include <QApplication>
#include <QLabel>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);   // само приложение (обязательно один раз)

    QLabel window("Привет, это Qt!");
    window.resize(400, 200);        // размер окна
    window.setWindowTitle("show the windows from goose");
    window.show();              // показать

    return app.exec();              // цикл событий — без него окно мигнёт и закроется
}