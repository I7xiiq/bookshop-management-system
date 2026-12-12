#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QPushButton button("Qt Connected Successfully!");
    button.setWindowTitle("Bookshop Management System");
    button.resize(400, 150);
    button.show();

    return app.exec();
}