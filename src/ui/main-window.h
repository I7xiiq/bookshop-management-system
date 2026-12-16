#pragma once
#include <QtWidgets>
#include "core/bookshop.h"
#include "roles/user.h"

class MainWindow : public QWidget {
public:
    MainWindow(Bookshop *s, User *u);

private:
    Bookshop *shop;
    User *user;

    QLineEdit *searchBox;
    QTableWidget *bookTable, *cartTable, *customerTable, *historyTable, *salesTable, *dayTable, *bestTable;
    QComboBox *customerBox;
    QSpinBox *qtyBox;
    QLabel *totalLabel, *historyLabel, *messageLabel, *factsLabel;
    QPushButton *editButton, *deleteButton, *addToSaleButton, *removeButton, *clearButton, *checkoutButton;
    QPushButton *editCustomerButton, *deleteCustomerButton;

    QTableWidget *makeTable(QStringList headers, int stretchColumn, int numbersFrom = 99);
    QPushButton *makeButton(QString text, QBoxLayout *layout, QString kind = "");
    QLabel *makeLabel(QString text, QString style);
    void addRow(QTableWidget *table, QStringList values);
    QString selected(QTableWidget *table);
    QString selectedText(QTableWidget *table, int column);
    void selectRow(QTableWidget *table, QString key);
    void showError(const exception &e);
    void showMessage(QString text);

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
    void showCustomers();
    void showHistory();
    void showSales();
    void showReports();
    void showFacts();
    void updateButtons();
    void refresh();
};
