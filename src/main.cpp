#include <QApplication>
#include <QDir>
#include <QFile>
#include <QInputDialog>
#include <QMessageBox>
#include <QStandardPaths>
#include <memory>

#include "core/bookshop.h"
#include "roles/admin.h"
#include "roles/cashier.h"
#include "ui/main-window.h"

namespace {

const QStringList DATA_FILES = {"books.txt", "customers.txt", "sales.txt"};

QString prepareDataDir()
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/";
    QDir().mkpath(dir);

    for (const QString &name : DATA_FILES) {
        QString target = dir + name;
        if (QFile::exists(target))
            continue;

        QFile::copy(":/seed/" + name, target);
        QFile::setPermissions(target, QFile::ReadOwner | QFile::WriteOwner);
    }

    return dir;
}

QString loadStyle()
{
    QFile file(":/style.qss");
    if (!file.open(QIODevice::ReadOnly))
        qFatal("The style resource is missing");

    return QString::fromUtf8(file.readAll());
}

std::unique_ptr<User> askForUser()
{
    bool chosen = false;
    QString role = QInputDialog::getItem(nullptr, "Bookshop", "Sign in as:", {"Admin", "Cashier"}, 0,
                                         false, &chosen);
    if (!chosen)
        return nullptr;
    if (role == "Admin")
        return std::make_unique<Admin>("Admin");

    return std::make_unique<Cashier>("Cashier");
}

}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Bookshop");
    QApplication::setStyle("Fusion");
    app.setStyleSheet(loadStyle());

    QString dataDir = prepareDataDir();
    std::unique_ptr<Bookshop> shop;
    try {
        shop = std::make_unique<Bookshop>(dataDir.toStdString());
    } catch (const std::exception &error) {
        QMessageBox::critical(nullptr, "Cannot load data", error.what());
        return 1;
    }

    std::unique_ptr<User> user = askForUser();
    if (!user)
        return 0;

    MainWindow window(*shop, *user);
    window.show();
    return QApplication::exec();
}
