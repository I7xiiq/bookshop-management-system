#include "BookshopApp.h"
#include <map>

static QString qs(const string &s) { return QString::fromStdString(s); }
static QString money(double v) { return "$" + QString::number(v, 'f', 2); }
static string clean(QString s) { return s.remove('|').trimmed().toStdString(); }

BookshopApp::BookshopApp(User *u) : user(u)
{
    StorageManager::load(DATA_DIR, inventory, customers, sales);
    setWindowTitle("Bookshop Management System - " + qs(user->getRole()));
    resize(950, 650);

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
    cartLabel = new QLabel;
    sale->addWidget(cartLabel);
    QHBoxLayout *bottom = new QHBoxLayout;
    totalLabel = new QLabel;
    totalLabel->setObjectName("total");
    bottom->addWidget(totalLabel);
    bottom->addStretch();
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
    tabs->addTab(repPage, "Reports");
    tabs->setTabEnabled(3, user->canViewReports());

    // ----- Connect buttons to functions -----
    connect(searchBox, &QLineEdit::textChanged, this, &BookshopApp::showBooks);
    connect(add, &QPushButton::clicked, this, &BookshopApp::addBook);
    connect(edit, &QPushButton::clicked, this, &BookshopApp::editBook);
    connect(del, &QPushButton::clicked, this, &BookshopApp::deleteBook);
    connect(addC, &QPushButton::clicked, this, &BookshopApp::addCustomer);
    connect(editC, &QPushButton::clicked, this, &BookshopApp::editCustomer);
    connect(delC, &QPushButton::clicked, this, &BookshopApp::deleteCustomer);
    connect(toSale, &QPushButton::clicked, this, &BookshopApp::addToSale);
    connect(clear, &QPushButton::clicked, this, &BookshopApp::clearSale);
    connect(pay, &QPushButton::clicked, this, &BookshopApp::checkout);
    connect(customerTable, &QTableWidget::itemSelectionChanged, this, &BookshopApp::showHistory);

    refresh();
}

// ---------- Helpers ----------
QTableWidget *BookshopApp::makeTable(QStringList headers)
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

QPushButton *BookshopApp::makeButton(QString text, QBoxLayout *layout)
{
    QPushButton *b = new QPushButton(text);
    layout->addWidget(b);
    return b;
}

void BookshopApp::addRow(QTableWidget *table, QStringList values)
{
    int r = table->rowCount();
    table->insertRow(r);
    for (int c = 0; c < values.size(); c++)
        table->setItem(r, c, new QTableWidgetItem(values[c]));
}

// First column of the selected row, or empty text
QString BookshopApp::selected(QTableWidget *table)
{
    if (table->selectedItems().isEmpty()) return "";
    return table->selectedItems().first()->text();
}

QString BookshopApp::customerName(int id)
{
    for (Customer c : customers)
        if (c.getId() == id) return qs(c.getName());
    return "Deleted customer";
}

// ---------- Books ----------
void BookshopApp::bookForm(QString isbn)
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
        Book b = inventory.getBook(isbn.toStdString());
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
            Book b(clean(i->text()), clean(t->text()), clean(a->text()),
                   clean(c->text()), p->value(), q->value());
            if (isbn.isEmpty()) inventory.addBook(b);
            else inventory.updateBook(b);
            save();
            return;
        }
        catch (const exception &e) {
            QMessageBox::warning(this, "Error", e.what());
        }
    }
}

void BookshopApp::addBook() { bookForm(""); }

void BookshopApp::editBook()
{
    if (!selected(bookTable).isEmpty()) bookForm(selected(bookTable));
}

void BookshopApp::deleteBook()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) return;
    if (QMessageBox::question(this, "Delete", "Delete this book?") != QMessageBox::Yes) return;
    inventory.removeBook(isbn.toStdString());
    save();
}

// ---------- Customers ----------
// id = 0 means a new customer
void BookshopApp::customerForm(int id)
{
    QString oldName, oldPhone;
    int newId = 1;
    for (Customer c : customers) {
        if (c.getId() == id) { oldName = qs(c.getName()); oldPhone = qs(c.getPhone()); }
        if (c.getId() >= newId) newId = c.getId() + 1;
    }
    for (Order o : sales)
        if (o.getCustomerId() >= newId) newId = o.getCustomerId() + 1;

    bool ok;
    QString name = QInputDialog::getText(this, "Customer", "Name:", QLineEdit::Normal, oldName, &ok);
    if (!ok) return;
    QString phone = QInputDialog::getText(this, "Customer", "Phone:", QLineEdit::Normal, oldPhone, &ok);
    if (!ok) return;

    try {
        Customer customer(id == 0 ? newId : id, clean(name), clean(phone));
        if (id == 0) customers.push_back(customer);
        else
            for (Customer &c : customers)
                if (c.getId() == id) c = customer;
        save();
    }
    catch (const exception &e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void BookshopApp::addCustomer() { customerForm(0); }

void BookshopApp::editCustomer()
{
    int id = selected(customerTable).toInt();
    if (id != 0) customerForm(id);
}

void BookshopApp::deleteCustomer()
{
    int id = selected(customerTable).toInt();
    if (id == 0) return;
    if (QMessageBox::question(this, "Delete", "Delete this customer?") != QMessageBox::Yes) return;
    for (int i = 0; i < customers.size(); i++)
        if (customers[i].getId() == id) { customers.erase(customers.begin() + i); break; }
    save();
}

// ---------- Sales ----------
void BookshopApp::addToSale()
{
    string isbn = selected(bookTable).toStdString();
    if (isbn.empty()) {
        QMessageBox::warning(this, "Sale", "Select a book first");
        return;
    }
    Book b = inventory.getBook(isbn);
    int wanted = qtyBox->value();
    int inCart = 0;
    for (OrderItem it : cart)
        if (it.getIsbn() == isbn) inCart += it.getQuantity();

    if (inCart + wanted > b.getQuantity()) {
        QMessageBox::warning(this, "Stock", "Not enough stock");
        return;
    }
    cart.push_back(OrderItem(isbn, b.getTitle(), b.getPrice(), wanted));
    showCart();
}

void BookshopApp::clearSale()
{
    cart.clear();
    showCart();
}

void BookshopApp::checkout()
{
    int id = customerBox->currentData().toInt();
    if (cart.empty() || id == 0) {
        QMessageBox::warning(this, "Sale", "Choose a customer and add books first");
        return;
    }
    Order order(id, QDate::currentDate().toString("yyyy-MM-dd").toStdString());
    QString receipt = "Customer: " + customerName(id) + "\nDate: " + qs(order.getDate()) + "\n\n";

    try {
        Inventory copy = inventory;   // change a copy first, so a failed sale changes nothing
        for (OrderItem it : cart) {
            copy.sellBook(it.getIsbn(), it.getQuantity());
            order.addItem(it);
            receipt += QString::number(it.getQuantity()) + " x " + qs(it.getTitle())
                     + "  " + money(it.getTotal()) + "\n";
        }
        inventory = copy;
    }
    catch (const exception &e) {
        QMessageBox::warning(this, "Sale failed", e.what());
        return;
    }
    sales.push_back(order);
    cart.clear();
    save();
    QMessageBox::information(this, "Receipt", receipt + "\nTotal: " + money(order.getTotal()));
}

// ---------- Show data ----------
void BookshopApp::showBooks()
{
    bookTable->setRowCount(0);
    for (Book b : inventory.search(searchBox->text().toStdString())) {
        addRow(bookTable, {qs(b.getIsbn()), qs(b.getTitle()), qs(b.getAuthor()),
                           qs(b.getCategory()), money(b.getPrice()), QString::number(b.getQuantity())});
        if (b.getQuantity() <= 3)
            bookTable->item(bookTable->rowCount() - 1, 5)->setForeground(QColor("#ff6b6b"));
    }
    int low = 0;
    for (Book b : inventory.getBooks())
        if (b.getQuantity() <= 3) low++;
    stockLabel->setText(QString("Red quantity = low stock (3 or fewer). Low stock books: %1").arg(low));
}

void BookshopApp::showCart()
{
    QString text;
    double total = 0;
    for (OrderItem it : cart) {
        text += QString::number(it.getQuantity()) + " x " + qs(it.getTitle()) + " ........ " + money(it.getTotal()) + "\n";
        total += it.getTotal();
    }
    cartLabel->setText(cart.empty() ? "No books yet" : text.trimmed());
    totalLabel->setText("Total: " + money(total));
}

void BookshopApp::showHistory()
{
    historyTable->setRowCount(0);
    int id = selected(customerTable).toInt();
    for (Order o : sales)
        if (o.getCustomerId() == id)
            for (OrderItem it : o.getItems())
                addRow(historyTable, {qs(o.getDate()), qs(it.getTitle()),
                                      QString::number(it.getQuantity()), money(it.getTotal())});
}

void BookshopApp::refresh()
{
    showBooks();
    showCart();

    QVariant current = customerBox->currentData();
    customerBox->clear();
    customerTable->setRowCount(0);
    for (Customer c : customers) {
        customerBox->addItem(qs(c.getName()), c.getId());
        addRow(customerTable, {QString::number(c.getId()), qs(c.getName()), qs(c.getPhone())});
    }
    int index = customerBox->findData(current);
    if (index >= 0) customerBox->setCurrentIndex(index);
    showHistory();

    salesTable->setRowCount(0);
    map<string, double> days;
    map<string, int> copies;
    for (int i = 0; i < sales.size(); i++) {
        Order o = sales[i];
        addRow(salesTable, {QString::number(i + 1), qs(o.getDate()),
                            customerName(o.getCustomerId()), money(o.getTotal())});
        days[o.getDate()] += o.getTotal();
        for (OrderItem it : o.getItems())
            copies[it.getTitle()] += it.getQuantity();
    }

    dayTable->setRowCount(0);
    for (auto d : days)
        addRow(dayTable, {qs(d.first), money(d.second)});

    bestTable->setRowCount(0);
    for (auto c : copies) {
        addRow(bestTable, {qs(c.first), ""});
        bestTable->item(bestTable->rowCount() - 1, 1)->setData(Qt::DisplayRole, c.second);
    }
    bestTable->sortItems(1, Qt::DescendingOrder);
}

void BookshopApp::save()
{
    StorageManager::save(DATA_DIR, inventory, customers, sales);
    refresh();
}