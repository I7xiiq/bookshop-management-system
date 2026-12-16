#include "roles/admin.h"
#include "roles/cashier.h"
#include "ui/main-window.h"

// Dark theme colors
static const char *STYLE = R"(
QWidget { background: #1e2128; color: #e4e6eb; font-size: 14px; }
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QTableWidget, QListWidget {
    background: #272b34; border: 1px solid #3a3f4b; border-radius: 6px; padding: 5px; }
QPushButton { background: #3b6fd8; border: none; border-radius: 6px; padding: 8px 18px; }
QPushButton:hover { background: #4c82ee; }
QPushButton:disabled { background: #3a3f4b; color: #7c828f; }
QHeaderView::section { background: #30353f; border: none; padding: 8px; font-weight: bold; }
QTableWidget { gridline-color: #343945; selection-background-color: #34507f; }
QListWidget { selection-background-color: #34507f; }
QTabBar::tab { background: #272b34; padding: 10px 26px; margin-right: 4px; border-radius: 6px; }
QTabBar::tab:selected { background: #3b6fd8; }
QTabBar::tab:disabled { color: #636875; }
QTabWidget::pane { border: none; }
QGroupBox { border: 1px solid #3a3f4b; border-radius: 8px; margin-top: 12px; padding: 10px; }
QGroupBox::title { subcontrol-origin: margin; left: 12px; }
QLabel#total { font-size: 20px; font-weight: bold; }
)";

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(STYLE);
    QDir().mkpath(DATA_DIR);

    Bookshop *shop;
    try {
        shop = new Bookshop(DATA_DIR);
    }
    catch (const exception &e) {
        QMessageBox::critical(nullptr, "Cannot load data", e.what());
        return 1;
    }

    bool ok;
    QString role = QInputDialog::getItem(nullptr, "Bookshop", "Sign in as:",
                                         {"Admin", "Cashier"}, 0, false, &ok);
    if (!ok) return 0;

    Admin admin("Admin");
    Cashier cashier("Cashier");
    User *user = &cashier;
    if (role == "Admin") user = &admin;

    MainWindow window(shop, user);
    window.show();
    int result = app.exec();
    delete shop;
    return result;
}
