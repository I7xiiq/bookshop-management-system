#pragma once

#include <QStringList>
#include <functional>
#include <QWidget>

#include "core/bookshop.h"
#include "roles/user.h"

class QBoxLayout;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QSpinBox;
class QTableWidget;

class MainWindow : public QWidget {
public:
    MainWindow(Bookshop &shop, const User &user);

private:
    Bookshop &shop;
    const User &user;

    QLineEdit *searchBox;
    QTableWidget *bookTable;
    QTableWidget *customerTable;
    QTableWidget *historyTable;
    QTableWidget *salesTable;
    QTableWidget *dailyTable;
    QTableWidget *bestSellerTable;
    QComboBox *customerBox;
    QSpinBox *quantityBox;
    QListWidget *cartList;
    QLabel *totalLabel;
    QLabel *stockLabel;

    QWidget *buildInventoryPage();
    QWidget *buildCustomersPage();
    QWidget *buildReportsPage();

    void addBook();
    void editBook();
    void deleteBook();
    void addCustomer();
    void editCustomer();
    void deleteCustomer();
    void addToSale();
    void removeFromSale();
    void clearSale();
    void checkout();

    void showBooks();
    void showCart();
    void showCustomers();
    void showHistory();
    void showSales();
    void showReports();
    void refresh();

    bool run(const std::function<void()> &action);
    QString customerName(int id) const;
};
