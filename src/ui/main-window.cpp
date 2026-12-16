#include "ui/main-window.h"

#include <QtWidgets>

#include "ui/book-dialog.h"
#include "ui/customer-dialog.h"
#include "ui/format.h"

namespace {

constexpr int MAX_SALE_QUANTITY = 1000;
const QColor LOW_STOCK_COLOR("#ff6b6b");

QTableWidget *makeTable(const QStringList &headers)
{
    auto *table = new QTableWidget(0, static_cast<int>(headers.size()));
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    return table;
}

QPushButton *makeButton(const QString &text, QBoxLayout *layout)
{
    auto *button = new QPushButton(text);
    layout->addWidget(button);
    return button;
}

void addRow(QTableWidget *table, const QStringList &values)
{
    int row = table->rowCount();
    table->insertRow(row);
    for (int column = 0; column < values.size(); column++)
        table->setItem(row, column, new QTableWidgetItem(values[column]));
}

QString selectedKey(const QTableWidget *table)
{
    int row = table->currentRow();
    if (row < 0 || table->item(row, 0) == nullptr)
        return {};

    return table->item(row, 0)->text();
}

void onKey(QWidget *widget, const QKeySequence &key, const std::function<void()> &action)
{
    auto *shortcut = new QShortcut(key, widget);
    shortcut->setContext(Qt::WidgetWithChildrenShortcut);
    QObject::connect(shortcut, &QShortcut::activated, widget, action);
}

}

MainWindow::MainWindow(Bookshop &shop, const User &user) : shop(shop), user(user)
{
    setWindowTitle("Bookshop Management System - " + toQString(user.getRole()));
    resize(950, 700);

    auto *tabs = new QTabWidget;
    (new QVBoxLayout(this))->addWidget(tabs);

    salesTable = makeTable({"No.", "Date", "Customer", "Total"});

    tabs->addTab(buildInventoryPage(), "&Inventory");
    tabs->addTab(buildCustomersPage(), "C&ustomers");
    tabs->addTab(salesTable, "&Sales");
    int reportsTab = tabs->addTab(buildReportsPage(), "&Reports");
    tabs->setTabEnabled(reportsTab, user.canViewReports());

    onKey(this, QKeySequence::Find, [this] { searchBox->setFocus(); searchBox->selectAll(); });

    refresh();
}

QWidget *MainWindow::buildInventoryPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    auto *toolbar = new QHBoxLayout;
    searchBox = new QLineEdit;
    searchBox->setPlaceholderText("Search by title, author, ISBN or category (Ctrl+F)");
    toolbar->addWidget(searchBox);
    QPushButton *add = makeButton("Add", toolbar);
    QPushButton *edit = makeButton("Edit", toolbar);
    QPushButton *remove = makeButton("Delete", toolbar);
    for (QPushButton *button : {add, edit, remove})
        button->setEnabled(user.canEditBooks());
    layout->addLayout(toolbar);

    bookTable = makeTable({"ISBN", "Title", "Author", "Category", "Price", "Qty"});
    layout->addWidget(bookTable);
    stockLabel = new QLabel;
    layout->addWidget(stockLabel);

    auto *salePanel = new QGroupBox("Current Sale");
    auto *saleLayout = new QVBoxLayout(salePanel);

    auto *saleInputs = new QHBoxLayout;
    customerBox = new QComboBox;
    quantityBox = new QSpinBox;
    quantityBox->setRange(1, MAX_SALE_QUANTITY);
    auto *customerLabel = new QLabel("&Customer:");
    customerLabel->setBuddy(customerBox);
    auto *quantityLabel = new QLabel("&Qty:");
    quantityLabel->setBuddy(quantityBox);
    saleInputs->addWidget(customerLabel);
    saleInputs->addWidget(customerBox, 1);
    saleInputs->addWidget(quantityLabel);
    saleInputs->addWidget(quantityBox);
    QPushButton *addToSale = makeButton("Add to Sale", saleInputs);
    saleLayout->addLayout(saleInputs);

    cartList = new QListWidget;
    cartList->setMaximumHeight(120);
    saleLayout->addWidget(cartList);

    auto *saleActions = new QHBoxLayout;
    totalLabel = new QLabel;
    totalLabel->setObjectName("total");
    saleActions->addWidget(totalLabel);
    saleActions->addStretch();
    QPushButton *removeItem = makeButton("Remove Item", saleActions);
    QPushButton *clear = makeButton("Clear", saleActions);
    QPushButton *pay = makeButton("Checkout", saleActions);
    saleLayout->addLayout(saleActions);
    layout->addWidget(salePanel);

    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::showBooks);
    connect(add, &QPushButton::clicked, this, &MainWindow::addBook);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editBook);
    connect(remove, &QPushButton::clicked, this, &MainWindow::deleteBook);
    connect(addToSale, &QPushButton::clicked, this, &MainWindow::addToSale);
    connect(removeItem, &QPushButton::clicked, this, &MainWindow::removeFromSale);
    connect(clear, &QPushButton::clicked, this, &MainWindow::clearSale);
    connect(pay, &QPushButton::clicked, this, &MainWindow::checkout);

    if (user.canEditBooks()) {
        connect(bookTable, &QTableWidget::itemActivated, this, &MainWindow::editBook);
        onKey(bookTable, QKeySequence::Delete, [this] { deleteBook(); });
    }
    onKey(cartList, QKeySequence::Delete, [this] { removeFromSale(); });

    return page;
}

QWidget *MainWindow::buildCustomersPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    auto *toolbar = new QHBoxLayout;
    QPushButton *add = makeButton("Add Customer", toolbar);
    QPushButton *edit = makeButton("Edit", toolbar);
    QPushButton *remove = makeButton("Delete", toolbar);
    toolbar->addStretch();
    layout->addLayout(toolbar);

    customerTable = makeTable({"ID", "Name", "Phone"});
    historyTable = makeTable({"Date", "Book", "Qty", "Total"});
    layout->addWidget(customerTable);
    layout->addWidget(new QLabel("Purchase history"));
    layout->addWidget(historyTable);

    connect(add, &QPushButton::clicked, this, &MainWindow::addCustomer);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editCustomer);
    connect(remove, &QPushButton::clicked, this, &MainWindow::deleteCustomer);
    connect(customerTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::showHistory);
    connect(customerTable, &QTableWidget::itemActivated, this, &MainWindow::editCustomer);
    onKey(customerTable, QKeySequence::Delete, [this] { deleteCustomer(); });

    return page;
}

QWidget *MainWindow::buildReportsPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    dailyTable = makeTable({"Date", "Daily total"});
    bestSellerTable = makeTable({"Best-selling book", "Copies sold"});
    layout->addWidget(dailyTable);
    layout->addWidget(bestSellerTable);

    return page;
}

bool MainWindow::run(const std::function<void()> &action)
{
    try {
        action();
        refresh();
        return true;
    } catch (const std::exception &error) {
        QMessageBox::warning(this, "Error", error.what());
        return false;
    }
}

void MainWindow::addBook()
{
    BookDialog dialog(this, nullptr);
    while (dialog.exec() == QDialog::Accepted)
        if (run([&] { shop.addBook(dialog.toBook()); }))
            return;
}

void MainWindow::editBook()
{
    QString isbn = selectedKey(bookTable);
    if (isbn.isEmpty())
        return;

    Book current = shop.getInventory().getBook(isbn.toStdString());
    BookDialog dialog(this, &current);
    while (dialog.exec() == QDialog::Accepted)
        if (run([&] { shop.updateBook(dialog.toBook()); }))
            return;
}

void MainWindow::deleteBook()
{
    QString isbn = selectedKey(bookTable);
    if (isbn.isEmpty())
        return;
    if (QMessageBox::question(this, "Delete", "Delete this book?") != QMessageBox::Yes)
        return;

    run([&] { shop.removeBook(isbn.toStdString()); });
}

void MainWindow::addCustomer()
{
    CustomerDialog dialog(this, nullptr);
    while (dialog.exec() == QDialog::Accepted)
        if (run([&] { shop.addCustomer(dialog.name(), dialog.phone()); }))
            return;
}

void MainWindow::editCustomer()
{
    const Customer *current = shop.findCustomer(selectedKey(customerTable).toInt());
    if (current == nullptr)
        return;

    int id = current->getId();
    CustomerDialog dialog(this, current);
    while (dialog.exec() == QDialog::Accepted)
        if (run([&] { shop.updateCustomer(Customer(id, dialog.name(), dialog.phone())); }))
            return;
}

void MainWindow::deleteCustomer()
{
    int id = selectedKey(customerTable).toInt();
    if (shop.findCustomer(id) == nullptr)
        return;
    if (QMessageBox::question(this, "Delete", "Delete this customer?") != QMessageBox::Yes)
        return;

    run([&] { shop.removeCustomer(id); });
}

void MainWindow::addToSale()
{
    QString isbn = selectedKey(bookTable);
    if (isbn.isEmpty()) {
        QMessageBox::warning(this, "Sale", "Select a book first");
        return;
    }

    run([&] { shop.addToCart(isbn.toStdString(), quantityBox->value()); });
}

void MainWindow::removeFromSale()
{
    int row = cartList->currentRow();
    if (row < 0)
        return;

    run([&] { shop.removeFromCart(static_cast<std::size_t>(row)); });
}

void MainWindow::clearSale()
{
    run([&] { shop.clearCart(); });
}

void MainWindow::checkout()
{
    int customerId = customerBox->currentData().toInt();
    std::string today = QDate::currentDate().toString(Qt::ISODate).toStdString();

    QString receipt;
    bool sold = run([&] {
        const Order &order = shop.checkout(customerId, today);
        receipt = "Customer: " + customerName(customerId) + "\nDate: " + toQString(order.getDate()) + "\n\n";
        for (const OrderItem &item : order.getItems())
            receipt += QString("%1 x %2  %3\n")
                           .arg(item.getQuantity())
                           .arg(toQString(item.getTitle()), formatMoney(item.getTotal()));
        receipt += "\nTotal: " + formatMoney(order.getTotal());
    });

    if (sold)
        QMessageBox::information(this, "Receipt", receipt);
}

void MainWindow::showBooks()
{
    bookTable->setRowCount(0);
    for (const Book &book : shop.getInventory().search(searchBox->text().toStdString())) {
        addRow(bookTable, {toQString(book.getIsbn()), toQString(book.getTitle()),
                           toQString(book.getAuthor()), toQString(book.getCategory()),
                           formatMoney(book.getPrice()), QString::number(book.getQuantity())});
        if (book.isLowStock())
            bookTable->item(bookTable->rowCount() - 1, 5)->setForeground(LOW_STOCK_COLOR);
    }

    stockLabel->setText(QString("Red quantity = low stock (%1 or fewer). Low stock books: %2")
                            .arg(LOW_STOCK_LIMIT)
                            .arg(shop.lowStockCount()));
}

void MainWindow::showCart()
{
    cartList->clear();
    for (const OrderItem &item : shop.getCart().getItems())
        cartList->addItem(QString("%1 x %2  ........  %3")
                              .arg(item.getQuantity())
                              .arg(toQString(item.getTitle()), formatMoney(item.getTotal())));

    totalLabel->setText("Total: " + formatMoney(shop.getCart().getTotal()));
}

void MainWindow::showCustomers()
{
    QVariant chosen = customerBox->currentData();
    customerBox->clear();
    customerTable->setRowCount(0);
    for (const Customer &customer : shop.getCustomers()) {
        customerBox->addItem(toQString(customer.getName()), customer.getId());
        addRow(customerTable, {QString::number(customer.getId()), toQString(customer.getName()),
                               toQString(customer.getPhone())});
    }

    int index = customerBox->findData(chosen);
    if (index >= 0)
        customerBox->setCurrentIndex(index);
}

void MainWindow::showHistory()
{
    historyTable->setRowCount(0);
    for (const Order &order : shop.salesOf(selectedKey(customerTable).toInt()))
        for (const OrderItem &item : order.getItems())
            addRow(historyTable, {toQString(order.getDate()), toQString(item.getTitle()),
                                  QString::number(item.getQuantity()), formatMoney(item.getTotal())});
}

void MainWindow::showSales()
{
    salesTable->setRowCount(0);
    for (const Order &order : shop.getSales())
        addRow(salesTable, {QString::number(order.getNumber()), toQString(order.getDate()),
                            customerName(order.getCustomerId()), formatMoney(order.getTotal())});
}

void MainWindow::showReports()
{
    dailyTable->setRowCount(0);
    for (const DailyTotal &day : shop.dailyTotals())
        addRow(dailyTable, {toQString(day.date), formatMoney(day.total)});

    bestSellerTable->setRowCount(0);
    for (const BestSeller &book : shop.bestSellers())
        addRow(bestSellerTable, {toQString(book.title), QString::number(book.copies)});
}

void MainWindow::refresh()
{
    showBooks();
    showCart();
    showCustomers();
    showHistory();
    showSales();
    showReports();
}

QString MainWindow::customerName(int id) const
{
    const Customer *customer = shop.findCustomer(id);
    return customer ? toQString(customer->getName()) : "Deleted customer";
}
