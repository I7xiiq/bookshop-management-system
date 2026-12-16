#include "MainWindow.h"

static QString qs(const string &s) { return QString::fromStdString(s); }
static QString money(double v) { return QString::number(v, 'f', 2) + " EGP"; }
static string clean(QString s) { return s.remove('|').trimmed().toStdString(); }

MainWindow::MainWindow(Bookshop *s, User *u)
{
    shop = s;
    user = u;
    setWindowTitle("Bookshop Management System - " + qs(user->getRole()));
    resize(950, 700);

    QTabWidget *tabs = new QTabWidget;
    (new QVBoxLayout(this))->addWidget(tabs);

    // ----- Inventory tab -----
    QWidget *invPage = new QWidget;
    QVBoxLayout *inv = new QVBoxLayout(invPage);
    QHBoxLayout *top = new QHBoxLayout;
    searchBox = new QLineEdit;
    searchBox->setPlaceholderText("Search by title, author, ISBN or category");
    top->addWidget(searchBox);
    QPushButton *add = makeButton("Add", top);
    QPushButton *edit = makeButton("Edit", top);
    QPushButton *del = makeButton("Delete", top);
    add->setEnabled(user->canEditBooks());
    edit->setEnabled(user->canEditBooks());
    del->setEnabled(user->canEditBooks());
    inv->addLayout(top);

    bookTable = makeTable({"ISBN", "Title", "Author", "Category", "Price", "Qty"});
    inv->addWidget(bookTable);
    stockLabel = new QLabel;
    inv->addWidget(stockLabel);

    QGroupBox *panel = new QGroupBox("Current Sale");
    QVBoxLayout *sale = new QVBoxLayout(panel);
    QHBoxLayout *row = new QHBoxLayout;
    customerBox = new QComboBox;
    qtyBox = new QSpinBox;
    qtyBox->setRange(1, 1000);
    row->addWidget(new QLabel("Customer:"));
    row->addWidget(customerBox, 1);
    row->addWidget(new QLabel("Qty:"));
    row->addWidget(qtyBox);
    QPushButton *toSale = makeButton("Add to Sale", row);
    sale->addLayout(row);
    cartList = new QListWidget;
    cartList->setMaximumHeight(120);
    sale->addWidget(cartList);
    QHBoxLayout *bottom = new QHBoxLayout;
    totalLabel = new QLabel;
    totalLabel->setObjectName("total");
    bottom->addWidget(totalLabel);
    bottom->addStretch();
    QPushButton *remove = makeButton("Remove Item", bottom);
    QPushButton *clear = makeButton("Clear", bottom);
    QPushButton *pay = makeButton("Checkout", bottom);
    sale->addLayout(bottom);
    inv->addWidget(panel);
    tabs->addTab(invPage, "Inventory");

    // ----- Customers tab -----
    QWidget *cusPage = new QWidget;
    QVBoxLayout *cus = new QVBoxLayout(cusPage);
    QHBoxLayout *cusButtons = new QHBoxLayout;
    QPushButton *addC = makeButton("Add Customer", cusButtons);
    QPushButton *editC = makeButton("Edit", cusButtons);
    QPushButton *delC = makeButton("Delete", cusButtons);
    cusButtons->addStretch();
    cus->addLayout(cusButtons);
    customerTable = makeTable({"ID", "Name", "Phone"});
    historyTable = makeTable({"Date", "Book", "Qty", "Total"});
    cus->addWidget(customerTable);
    cus->addWidget(new QLabel("Purchase history"));
    cus->addWidget(historyTable);
    tabs->addTab(cusPage, "Customers");

    // ----- Sales tab -----
    salesTable = makeTable({"No.", "Date", "Customer", "Total"});
    tabs->addTab(salesTable, "Sales");

    // ----- Reports tab -----
    QWidget *repPage = new QWidget;
    QVBoxLayout *rep = new QVBoxLayout(repPage);
    dayTable = makeTable({"Date", "Daily total"});
    bestTable = makeTable({"Best-selling book", "Copies sold"});
    rep->addWidget(dayTable);
    rep->addWidget(bestTable);
    int reportsTab = tabs->addTab(repPage, "Reports");
    tabs->setTabEnabled(reportsTab, user->canViewReports());

    // ----- Connect buttons to functions -----
    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::showBooks);
    connect(add, &QPushButton::clicked, this, &MainWindow::addBook);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editBook);
    connect(del, &QPushButton::clicked, this, &MainWindow::deleteBook);
    connect(addC, &QPushButton::clicked, this, &MainWindow::addCustomer);
    connect(editC, &QPushButton::clicked, this, &MainWindow::editCustomer);
    connect(delC, &QPushButton::clicked, this, &MainWindow::deleteCustomer);
    connect(toSale, &QPushButton::clicked, this, &MainWindow::addToSale);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeFromSale);
    connect(clear, &QPushButton::clicked, this, &MainWindow::clearSale);
    connect(pay, &QPushButton::clicked, this, &MainWindow::checkout);
    connect(customerTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::showHistory);

    connect(customerTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::editCustomer);
    if (user->canEditBooks())
        connect(bookTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::editBook);

    refresh();
}

// ---------- Helpers ----------
QTableWidget *MainWindow::makeTable(QStringList headers)
{
    QTableWidget *t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->hide();
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    return t;
}

QPushButton *MainWindow::makeButton(QString text, QBoxLayout *layout)
{
    QPushButton *b = new QPushButton(text);
    layout->addWidget(b);
    return b;
}

void MainWindow::addRow(QTableWidget *table, QStringList values)
{
    int r = table->rowCount();
    table->insertRow(r);
    for (int c = 0; c < values.size(); c++)
        table->setItem(r, c, new QTableWidgetItem(values[c]));
}

// First column of the selected row, or empty text
QString MainWindow::selected(QTableWidget *table)
{
    int r = table->currentRow();
    if (r < 0 || table->item(r, 0) == nullptr) return "";
    return table->item(r, 0)->text();
}

void MainWindow::showError(const exception &e)
{
    QMessageBox::warning(this, "Error", e.what());
}

QString MainWindow::customerName(int id)
{
    if (!shop->hasCustomer(id)) return "Deleted customer";
    return qs(shop->getCustomer(id).getName());
}

// ---------- Books ----------
void MainWindow::bookForm(QString isbn)
{
    QDialog dialog(this);
    dialog.setWindowTitle(isbn.isEmpty() ? "Add Book" : "Edit Book");
    QFormLayout *form = new QFormLayout(&dialog);
    QLineEdit *i = new QLineEdit, *t = new QLineEdit, *a = new QLineEdit, *c = new QLineEdit;
    QDoubleSpinBox *p = new QDoubleSpinBox;
    QSpinBox *q = new QSpinBox;
    p->setMaximum(100000);
    q->setMaximum(100000);
    form->addRow("ISBN", i);
    form->addRow("Title", t);
    form->addRow("Author", a);
    form->addRow("Category", c);
    form->addRow("Price", p);
    form->addRow("Quantity", q);
    QDialogButtonBox *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(box);
    connect(box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (!isbn.isEmpty()) {
        Book b = shop->getInventory().getBook(isbn.toStdString());
        i->setText(isbn);
        i->setReadOnly(true);
        t->setText(qs(b.getTitle()));
        a->setText(qs(b.getAuthor()));
        c->setText(qs(b.getCategory()));
        p->setValue(b.getPrice());
        q->setValue(b.getQuantity());
    }

    while (dialog.exec() == QDialog::Accepted) {
        try {
            Book b(clean(i->text()), clean(t->text()), clean(a->text()), clean(c->text()), p->value(), q->value());
            if (isbn.isEmpty()) shop->addBook(b);
            else shop->updateBook(b);
            refresh();
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::addBook() { bookForm(""); }

void MainWindow::editBook()
{
    if (!selected(bookTable).isEmpty()) bookForm(selected(bookTable));
}

void MainWindow::deleteBook()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) return;
    if (QMessageBox::question(this, "Delete", "Delete this book?") != QMessageBox::Yes) return;
    try {
        shop->removeBook(isbn.toStdString());
        refresh();
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Customers ----------
// id = 0 means a new customer
void MainWindow::customerForm(int id)
{
    QDialog dialog(this);
    dialog.setWindowTitle(id == 0 ? "Add Customer" : "Edit Customer");
    QFormLayout *form = new QFormLayout(&dialog);
    QLineEdit *name = new QLineEdit, *phone = new QLineEdit;
    form->addRow("Name", name);
    form->addRow("Phone", phone);
    QDialogButtonBox *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(box);
    connect(box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (id != 0) {
        Customer c = shop->getCustomer(id);
        name->setText(qs(c.getName()));
        phone->setText(qs(c.getPhone()));
    }

    while (dialog.exec() == QDialog::Accepted) {
        try {
            if (id == 0) shop->addCustomer(clean(name->text()), clean(phone->text()));
            else shop->updateCustomer(Customer(id, clean(name->text()), clean(phone->text())));
            refresh();
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::addCustomer() { customerForm(0); }

void MainWindow::editCustomer()
{
    int id = selected(customerTable).toInt();
    if (id != 0) customerForm(id);
}

void MainWindow::deleteCustomer()
{
    int id = selected(customerTable).toInt();
    if (id == 0) return;
    if (QMessageBox::question(this, "Delete", "Delete this customer?") != QMessageBox::Yes) return;
    try {
        shop->removeCustomer(id);
        refresh();
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Sales ----------
void MainWindow::addToSale()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) {
        QMessageBox::warning(this, "Sale", "Select a book first");
        return;
    }
    try {
        shop->addToCart(isbn.toStdString(), qtyBox->value());
        showCart();
    }
    catch (const exception &e) { showError(e); }
}

void MainWindow::removeFromSale()
{
    try {
        shop->removeFromCart(cartList->currentRow());
        showCart();
    }
    catch (const exception &e) { showError(e); }
}

void MainWindow::clearSale()
{
    shop->clearCart();
    showCart();
}

void MainWindow::checkout()
{
    int id = customerBox->currentData().toInt();
    string today = QDate::currentDate().toString("yyyy-MM-dd").toStdString();
    try {
        Order order = shop->checkout(id, today);
        QString receipt = "Customer: " + customerName(id) + "\nDate: " + qs(order.getDate()) + "\n\n";
        for (OrderItem it : order.getItems())
            receipt += QString::number(it.getQuantity()) + " x " + qs(it.getTitle()) + "  " + money(it.getTotal()) + "\n";
        refresh();
        QMessageBox::information(this, "Receipt", receipt + "\nTotal: " + money(order.getTotal()));
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Show data ----------
void MainWindow::showBooks()
{
    bookTable->setRowCount(0);
    for (Book b : shop->getInventory().search(searchBox->text().toStdString())) {
        addRow(bookTable, {qs(b.getIsbn()), qs(b.getTitle()), qs(b.getAuthor()),
                           qs(b.getCategory()), money(b.getPrice()), QString::number(b.getQuantity())});
        if (b.isLowStock())
            bookTable->item(bookTable->rowCount() - 1, 5)->setForeground(QColor("#ff6b6b"));
    }
    stockLabel->setText(QString("Red quantity = low stock (%1 or fewer). Low stock books: %2")
                            .arg(LOW_STOCK_LIMIT).arg(shop->lowStockCount()));
}

void MainWindow::showCart()
{
    cartList->clear();
    for (OrderItem it : shop->getCart().getItems())
        cartList->addItem(QString::number(it.getQuantity()) + " x " + qs(it.getTitle()) + " ........ " + money(it.getTotal()));
    totalLabel->setText("Total: " + money(shop->getCart().getTotal()));
}

void MainWindow::showHistory()
{
    historyTable->setRowCount(0);
    int id = selected(customerTable).toInt();
    for (Order o : shop->getSales())
        if (o.getCustomerId() == id)
            for (OrderItem it : o.getItems())
                addRow(historyTable, {qs(o.getDate()), qs(it.getTitle()),
                                      QString::number(it.getQuantity()), money(it.getTotal())});
}

void MainWindow::refresh()
{
    showBooks();
    showCart();

    QVariant current = customerBox->currentData();
    customerBox->clear();
    customerTable->setRowCount(0);
    for (Customer c : shop->getCustomers()) {
        customerBox->addItem(qs(c.getName()), c.getId());
        addRow(customerTable, {QString::number(c.getId()), qs(c.getName()), qs(c.getPhone())});
    }
    int index = customerBox->findData(current);
    if (index >= 0) customerBox->setCurrentIndex(index);
    showHistory();

    salesTable->setRowCount(0);
    for (Order o : shop->getSales())
        addRow(salesTable, {QString::number(o.getNumber()), qs(o.getDate()),
                            customerName(o.getCustomerId()), money(o.getTotal())});

    dayTable->setRowCount(0);
    for (DailyTotal d : shop->dailyTotals())
        addRow(dayTable, {qs(d.date), money(d.total)});

    bestTable->setRowCount(0);
    for (BestSeller b : shop->bestSellers())
        addRow(bestTable, {qs(b.title), QString::number(b.copies)});
}
