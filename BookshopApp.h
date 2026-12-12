#pragma once
#include <QtWidgets>
#include "StorageManager.h"
#include "User.h"

class BookshopApp : public QWidget {
public:
    BookshopApp(User *u);

private:
    User *user;
    Inventory inventory;
    vector<Customer> customers;
    vector<Order> sales;
    vector<OrderItem> cart;   // the current sale

    QLineEdit *searchBox;
    QTableWidget *bookTable, *customerTable, *historyTable, *salesTable, *dayTable, *bestTable;
    QComboBox *customerBox;
    QSpinBox *qtyBox;
    QLabel *cartLabel, *totalLabel, *stockLabel;

    QTableWidget *makeTable(QStringList headers);
    QPushButton *makeButton(QString text, QBoxLayout *layout);
    void addRow(QTableWidget *table, QStringList values);
    QString selected(QTableWidget *table);

    void bookForm(QString isbn);
    void customerForm(int id);
    QString customerName(int id);

    void addBook();
    void editBook();
    void deleteBook();
    void addCustomer();
    void editCustomer();
    void deleteCustomer();
    void addToSale();
    void clearSale();
    void checkout();

    void showBooks();
    void showCart();
    void showHistory();
    void refresh();
    void save();
};