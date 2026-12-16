#include "roles/admin.h"
#include "roles/cashier.h"
#include "ui/main-window.h"

// Dark theme: neutral grays with one warm accent color for main actions
static const char *STYLE = R"(
* { font-size: 14px; }
QWidget { background: #17191e; color: #e6e7ea; }
QToolTip { background: #262a31; color: #e6e7ea; border: 1px solid #353a44; padding: 4px; }

QLabel#muted { color: #9aa0aa; }
QLabel#section { font-size: 15px; font-weight: 600; }
QLabel#total { font-size: 22px; font-weight: 700; color: #f0b45a; }

QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
    background: #1f2228; border: 1px solid #2f333c; border-radius: 6px; padding: 6px 8px; }
QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus { border-color: #e0a84f; }
QComboBox QAbstractItemView { background: #1f2228; selection-background-color: #3a3326; }

QTableWidget {
    background: #1f2228; alternate-background-color: #23262d; border: 1px solid #2f333c;
    border-radius: 8px; selection-background-color: #3d3524; selection-color: #f3f4f6; }
QTableWidget::item { padding: 0 8px; }
QHeaderView::section {
    background: #1f2228; color: #9aa0aa; border: none; border-bottom: 1px solid #2f333c;
    padding: 8px; font-weight: 600; }

QPushButton { background: #262a31; border: 1px solid #353a44; border-radius: 6px; padding: 8px 16px; }
QPushButton:hover { background: #2e333b; }
QPushButton[kind="primary"] { background: #e0a84f; color: #1a1408; border: none; font-weight: 600; }
QPushButton[kind="primary"]:hover { background: #ebb862; }
QPushButton[kind="danger"] { color: #f08a80; }
QPushButton[kind="danger"]:hover { background: #3a2525; border-color: #5a3434; }
QPushButton:disabled { color: #5d626c; background: #1c1f24; border-color: #262a31; }
QPushButton[kind="primary"]:disabled { background: #3b3427; color: #7d735f; }

QTabWidget::pane { border: none; border-top: 1px solid #2f333c; }
QTabBar::tab { background: transparent; color: #9aa0aa; padding: 10px 18px; border-bottom: 2px solid transparent; }
QTabBar::tab:hover { color: #e6e7ea; }
QTabBar::tab:selected { color: #e6e7ea; border-bottom-color: #e0a84f; }
QTabBar::tab:disabled { color: #4d525b; }

QGroupBox { border: 1px solid #2f333c; border-radius: 8px; margin-top: 14px; padding: 16px 12px 12px; }
QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 4px; color: #9aa0aa; font-weight: 600; }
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
