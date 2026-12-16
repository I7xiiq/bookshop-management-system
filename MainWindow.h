#pragma once
#include <QtWidgets>
#include "Bookshop.h"
#include "User.h"

class MainWindow : public QWidget {
public:
    MainWindow(Bookshop *s, User *u);

private:
    Bookshop *shop;
    User *user;

    QLineEdit *searchBox;
    QTableWidget *bookTable, *customerTable, *historyTable, *salesTable, *dayTable, *bestTable;
    QComboBox *customerBox;
    QSpinBox *qtyBox;
    QListWidget *cartList;
    QLabel *totalLabel, *stockLabel;

    QTableWidget *makeTable(QStringList headers);
    QPushButton *makeButton(QString text, QBoxLayout *layout);
    void addRow(QTableWidget *table, QStringList values);
    QString selected(QTableWidget *table);
    void showError(const exception &e);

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
    void removeFromSale();
    void clearSale();
    void checkout();

    void showBooks();
    void showCart();
    void showHistory();
    void refresh();
};
