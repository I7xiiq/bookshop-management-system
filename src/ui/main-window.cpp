#include "ui/main-window.h"
#include "ui/book-dialog.h"
#include "ui/customer-dialog.h"
#include "ui/format.h"

static const QColor LOW_STOCK_COLOR("#f08a80");
static const QColor OUT_OF_STOCK_COLOR("#5d626c");

MainWindow::MainWindow(Bookshop *s, User *u)
{
    shop = s;
    user = u;
    setWindowTitle("Bookshop - " + qs(user->getRole()));
    resize(1050, 760);
    setMinimumSize(860, 620);

    QVBoxLayout *window = new QVBoxLayout(this);
    window->setContentsMargins(16, 12, 16, 10);
    QTabWidget *tabs = new QTabWidget;
    window->addWidget(tabs);

    // ----- Inventory tab -----
    QWidget *invPage = new QWidget;
    QVBoxLayout *inv = new QVBoxLayout(invPage);
    inv->setContentsMargins(0, 14, 0, 0);
    inv->setSpacing(10);

    QHBoxLayout *top = new QHBoxLayout;
    searchBox = new QLineEdit;
    searchBox->setPlaceholderText("Search by title, author, ISBN or category");
    searchBox->setClearButtonEnabled(true);
    top->addWidget(searchBox, 1);
    QPushButton *add = makeButton("Add Book", top);
    editButton = makeButton("Edit", top);
    deleteButton = makeButton("Delete", top, "danger");
    if (!user->canEditBooks()) {
        add->setEnabled(false);
        for (QPushButton *b : {add, editButton, deleteButton})
            b->setToolTip("Only admins can change books");
    }
    inv->addLayout(top);

    bookTable = makeTable({"ISBN", "Title", "Author", "Category", "Price", "Qty"}, 1, 4);
    inv->addWidget(bookTable, 3);

    QGroupBox *panel = new QGroupBox("Current Sale");
    QVBoxLayout *sale = new QVBoxLayout(panel);
    sale->setSpacing(10);
    QHBoxLayout *row = new QHBoxLayout;
    customerBox = new QComboBox;
    qtyBox = new QSpinBox;
    qtyBox->setRange(1, 1000);
    row->addWidget(makeLabel("Customer", "muted"));
    row->addWidget(customerBox, 1);
    row->addSpacing(8);
    row->addWidget(makeLabel("Qty", "muted"));
    row->addWidget(qtyBox);
    addToSaleButton = makeButton("Add to Sale", row);
    sale->addLayout(row);

    cartTable = makeTable({"Book", "Qty", "Price", "Total"}, 0, 1);
    cartTable->setMinimumHeight(110);
    sale->addWidget(cartTable);

    QHBoxLayout *bottom = new QHBoxLayout;
    totalLabel = makeLabel("", "total");
    bottom->addWidget(totalLabel);
    bottom->addStretch();
    removeButton = makeButton("Remove Item", bottom);
    clearButton = makeButton("Clear", bottom);
    checkoutButton = makeButton("Checkout", bottom, "primary");
    sale->addLayout(bottom);
    inv->addWidget(panel, 2);
    tabs->addTab(invPage, "Inventory");

    // ----- Customers tab -----
    QWidget *cusPage = new QWidget;
    QVBoxLayout *cus = new QVBoxLayout(cusPage);
    cus->setContentsMargins(0, 14, 0, 0);
    cus->setSpacing(10);
    QHBoxLayout *cusButtons = new QHBoxLayout;
    QPushButton *addC = makeButton("Add Customer", cusButtons);
    editCustomerButton = makeButton("Edit", cusButtons);
    deleteCustomerButton = makeButton("Delete", cusButtons, "danger");
    cusButtons->addStretch();
    cus->addLayout(cusButtons);
    customerTable = makeTable({"ID", "Name", "Phone"}, 1);
    historyTable = makeTable({"Date", "Book", "Qty", "Total"}, 1, 2);
    historyLabel = makeLabel("", "section");
    cus->addWidget(customerTable);
    cus->addWidget(historyLabel);
    cus->addWidget(historyTable);
    tabs->addTab(cusPage, "Customers");

    // ----- Sales tab -----
    QWidget *salesPage = new QWidget;
    QVBoxLayout *salesLayout = new QVBoxLayout(salesPage);
    salesLayout->setContentsMargins(0, 14, 0, 0);
    salesTable = makeTable({"No.", "Date", "Customer", "Total"}, 2, 3);
    salesLayout->addWidget(salesTable);
    tabs->addTab(salesPage, "Sales");

    // ----- Reports tab -----
    QWidget *repPage = new QWidget;
    QVBoxLayout *rep = new QVBoxLayout(repPage);
    rep->setContentsMargins(0, 14, 0, 0);
    rep->setSpacing(10);
    dayTable = makeTable({"Date", "Total"}, 0, 1);
    bestTable = makeTable({"Book", "Copies sold"}, 0, 1);
    rep->addWidget(makeLabel("Sales per day", "section"));
    rep->addWidget(dayTable);
    rep->addWidget(makeLabel("Best-selling books", "section"));
    rep->addWidget(bestTable);
    int reportsTab = tabs->addTab(repPage, "Reports");
    tabs->setTabEnabled(reportsTab, user->canViewReports());
    if (!user->canViewReports())
        tabs->setTabToolTip(reportsTab, "Only admins can see reports");

    // ----- Bottom bar: last action on the left, shop facts on the right -----
    QHBoxLayout *statusBar = new QHBoxLayout;
    messageLabel = makeLabel("Signed in as " + qs(user->getRole()), "muted");
    factsLabel = makeLabel("", "muted");
    statusBar->addWidget(messageLabel, 1);
    statusBar->addWidget(factsLabel);
    window->addLayout(statusBar);

    // ----- Connect buttons to functions -----
    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::showBooks);
    connect(add, &QPushButton::clicked, this, &MainWindow::addBook);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editBook);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteBook);
    connect(addC, &QPushButton::clicked, this, &MainWindow::addCustomer);
    connect(editCustomerButton, &QPushButton::clicked, this, &MainWindow::editCustomer);
    connect(deleteCustomerButton, &QPushButton::clicked, this, &MainWindow::deleteCustomer);
    connect(addToSaleButton, &QPushButton::clicked, this, &MainWindow::addToSale);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeFromSale);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearSale);
    connect(checkoutButton, &QPushButton::clicked, this, &MainWindow::checkout);
    connect(customerTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::showHistory);
    connect(customerTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::editCustomer);
    if (user->canEditBooks())
        connect(bookTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::editBook);

    connect(bookTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateButtons);
    connect(cartTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateButtons);
    connect(customerTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateButtons);

    refresh();
}

// ---------- Helpers ----------
QTableWidget *MainWindow::makeTable(QStringList headers, int stretchColumn, int numbersFrom)
{
    QTableWidget *t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->setProperty("numbersFrom", numbersFrom);
    for (int c = numbersFrom; c < headers.size(); c++)
        t->horizontalHeaderItem(c)->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    t->horizontalHeader()->setSectionResizeMode(stretchColumn, QHeaderView::Stretch);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(34);
    t->setShowGrid(false);
    t->setAlternatingRowColors(true);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setFocusPolicy(Qt::NoFocus);
    return t;
}

// kind is "" (normal), "primary" (main action) or "danger" (delete)
QPushButton *MainWindow::makeButton(QString text, QBoxLayout *layout, QString kind)
{
    QPushButton *b = new QPushButton(text);
    b->setProperty("kind", kind);
    b->setCursor(Qt::PointingHandCursor);
    layout->addWidget(b);
    return b;
}

QLabel *MainWindow::makeLabel(QString text, QString style)
{
    QLabel *label = new QLabel(text);
    label->setObjectName(style);
    return label;
}

// Columns from "numbersFrom" onward hold numbers, so they are aligned to the right
void MainWindow::addRow(QTableWidget *table, QStringList values)
{
    int numbersFrom = table->property("numbersFrom").toInt();
    int r = table->rowCount();
    table->insertRow(r);
    for (int c = 0; c < values.size(); c++) {
        QTableWidgetItem *item = new QTableWidgetItem(values[c]);
        if (c >= numbersFrom) item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(r, c, item);
    }
}

// First column of the selected row, or empty text
QString MainWindow::selected(QTableWidget *table)
{
    return selectedText(table, 0);
}

QString MainWindow::selectedText(QTableWidget *table, int column)
{
    int r = table->currentRow();
    if (r < 0 || table->selectedItems().isEmpty() || table->item(r, column) == nullptr) return "";
    return table->item(r, column)->text();
}

// Select the row whose first column is key, so the selection stays after a refresh
void MainWindow::selectRow(QTableWidget *table, QString key)
{
    for (int r = 0; r < table->rowCount(); r++)
        if (table->item(r, 0)->text() == key) {
            table->selectRow(r);
            return;
        }
}

void MainWindow::showError(const exception &e)
{
    QMessageBox::warning(this, "Error", e.what());
}

void MainWindow::showMessage(QString text)
{
    messageLabel->setText(text);
}

QString MainWindow::customerName(int id)
{
    if (!shop->hasCustomer(id)) return "Deleted customer";
    return qs(shop->getCustomer(id).getName());
}

// ---------- Books ----------
void MainWindow::addBook()
{
    BookDialog dialog(this, nullptr);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            Book book = dialog.getBook();
            shop->addBook(book);
            refresh();
            selectRow(bookTable, qs(book.getIsbn()));
            showMessage("Added \"" + qs(book.getTitle()) + "\"");
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::editBook()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) return;

    Book book = shop->getInventory().getBook(isbn.toStdString());
    BookDialog dialog(this, &book);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            shop->updateBook(dialog.getBook());
            refresh();
            showMessage("Saved changes to \"" + qs(dialog.getBook().getTitle()) + "\"");
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::deleteBook()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) return;
    QString title = selectedText(bookTable, 1);
    if (QMessageBox::question(this, "Delete book", "Delete \"" + title + "\"?") != QMessageBox::Yes) return;
    try {
        shop->removeBook(isbn.toStdString());
        refresh();
        showMessage("Deleted \"" + title + "\"");
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Customers ----------
void MainWindow::addCustomer()
{
    CustomerDialog dialog(this, nullptr);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            shop->addCustomer(dialog.getName(), dialog.getPhone());
            refresh();
            showMessage("Added customer " + qs(dialog.getName()));
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::editCustomer()
{
    int id = selected(customerTable).toInt();
    if (id == 0) return;

    Customer customer = shop->getCustomer(id);
    CustomerDialog dialog(this, &customer);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            shop->updateCustomer(Customer(id, dialog.getName(), dialog.getPhone()));
            refresh();
            showMessage("Saved changes to " + qs(dialog.getName()));
            return;
        }
        catch (const exception &e) { showError(e); }
    }
}

void MainWindow::deleteCustomer()
{
    int id = selected(customerTable).toInt();
    if (id == 0) return;
    QString name = customerName(id);
    if (QMessageBox::question(this, "Delete customer", "Delete " + name + "?\nTheir past sales are kept.") != QMessageBox::Yes) return;
    try {
        shop->removeCustomer(id);
        refresh();
        showMessage("Deleted customer " + name);
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Sales ----------
void MainWindow::addToSale()
{
    QString isbn = selected(bookTable);
    if (isbn.isEmpty()) return;
    try {
        shop->addToCart(isbn.toStdString(), qtyBox->value());
        showMessage("Added " + QString::number(qtyBox->value()) + " x \"" + selectedText(bookTable, 1) + "\" to the sale");
        qtyBox->setValue(1);
        showCart();
    }
    catch (const exception &e) { showError(e); }
}

void MainWindow::removeFromSale()
{
    try {
        shop->removeFromCart(cartTable->currentRow());
        showCart();
    }
    catch (const exception &e) { showError(e); }
}

void MainWindow::clearSale()
{
    shop->clearCart();
    showCart();
    showMessage("Sale cleared");
}

void MainWindow::checkout()
{
    int id = customerBox->currentData().toInt();
    if (id == 0) {
        QMessageBox::warning(this, "Checkout", "Choose a customer first");
        customerBox->setFocus();
        return;
    }

    string today = QDate::currentDate().toString("yyyy-MM-dd").toStdString();
    try {
        Order order = shop->checkout(id, today);

        QString receipt = "<h3>Receipt #" + QString::number(order.getNumber()) + "</h3>"
                        + "<p>" + customerName(id) + "<br>" + qs(order.getDate()) + "</p>"
                        + "<table width='100%' cellpadding='3'>";
        for (OrderItem it : order.getItems())
            receipt += "<tr><td>" + QString::number(it.getQuantity()) + " x " + qs(it.getTitle()).toHtmlEscaped()
                     + "</td><td align='right'>" + money(it.getTotal()) + "</td></tr>";
        receipt += "<tr><td><b>Total</b></td><td align='right'><b>" + money(order.getTotal()) + "</b></td></tr></table>";

        customerBox->setCurrentIndex(0);
        refresh();
        showMessage("Sale #" + QString::number(order.getNumber()) + " done: " + money(order.getTotal()) + " from " + customerName(id));
        QMessageBox::information(this, "Receipt", receipt);
    }
    catch (const exception &e) { showError(e); }
}

// ---------- Show data ----------
void MainWindow::showBooks()
{
    QString chosen = selected(bookTable);
    bookTable->setRowCount(0);
    for (Book b : shop->getInventory().search(searchBox->text().toStdString())) {
        addRow(bookTable, {qs(b.getIsbn()), qs(b.getTitle()), qs(b.getAuthor()),
                           qs(b.getCategory()), money(b.getPrice()), QString::number(b.getQuantity())});
        int r = bookTable->rowCount() - 1;
        if (b.getQuantity() == 0) {
            for (int c = 0; c < bookTable->columnCount(); c++)
                bookTable->item(r, c)->setForeground(OUT_OF_STOCK_COLOR);
            bookTable->item(r, 5)->setText("Out");
            bookTable->item(r, 5)->setToolTip("Out of stock");
        }
        else if (b.isLowStock()) {
            bookTable->item(r, 5)->setForeground(LOW_STOCK_COLOR);
            bookTable->item(r, 5)->setToolTip("Low stock");
        }
    }
    selectRow(bookTable, chosen);
    updateButtons();
}

void MainWindow::showCart()
{
    cartTable->setRowCount(0);
    for (OrderItem it : shop->getCart().getItems())
        addRow(cartTable, {qs(it.getTitle()), QString::number(it.getQuantity()), money(it.getPrice()), money(it.getTotal())});
    totalLabel->setText("Total  " + money(shop->getCart().getTotal()));
    updateButtons();
}

void MainWindow::showCustomers()
{
    QString chosen = selected(customerTable);
    QVariant current = customerBox->currentData();
    customerBox->clear();
    customerBox->addItem("Choose a customer", 0);
    customerTable->setRowCount(0);
    for (Customer c : shop->getCustomers()) {
        customerBox->addItem(qs(c.getName()), c.getId());
        addRow(customerTable, {QString::number(c.getId()), qs(c.getName()), qs(c.getPhone())});
    }
    int index = customerBox->findData(current);
    if (index >= 0) customerBox->setCurrentIndex(index);
    selectRow(customerTable, chosen);
}

void MainWindow::showHistory()
{
    historyTable->setRowCount(0);
    int id = selected(customerTable).toInt();
    if (id == 0) {
        historyLabel->setText("Select a customer to see what they bought");
        return;
    }

    historyLabel->setText("Purchase history: " + customerName(id));
    for (Order o : shop->getSales())
        if (o.getCustomerId() == id)
            for (OrderItem it : o.getItems())
                addRow(historyTable, {qs(o.getDate()), qs(it.getTitle()),
                                      QString::number(it.getQuantity()), money(it.getTotal())});
}

void MainWindow::showSales()
{
    salesTable->setRowCount(0);
    for (Order o : shop->getSales())
        addRow(salesTable, {QString::number(o.getNumber()), qs(o.getDate()),
                            customerName(o.getCustomerId()), money(o.getTotal())});
}

void MainWindow::showReports()
{
    dayTable->setRowCount(0);
    for (DailyTotal d : shop->dailyTotals())
        addRow(dayTable, {qs(d.date), money(d.total)});

    bestTable->setRowCount(0);
    for (BestSeller b : shop->bestSellers())
        addRow(bestTable, {qs(b.title), QString::number(b.copies)});
}

void MainWindow::showFacts()
{
    string today = QDate::currentDate().toString("yyyy-MM-dd").toStdString();
    double todayTotal = 0;
    for (DailyTotal d : shop->dailyTotals())
        if (d.date == today) todayTotal = d.total;

    factsLabel->setText(QString("%1 books  ·  %2 low stock  ·  Today %3")
                            .arg(shop->getInventory().getBooks().size())
                            .arg(shop->lowStockCount())
                            .arg(money(todayTotal)));
}

// Buttons are only clickable when their action makes sense
void MainWindow::updateButtons()
{
    QString isbn = selected(bookTable);
    bool bookChosen = !isbn.isEmpty();
    bool inStock = bookChosen && shop->getInventory().getBook(isbn.toStdString()).getQuantity() > 0;
    bool cartHasItems = !shop->getCart().isEmpty();
    bool customerChosen = !selected(customerTable).isEmpty();

    editButton->setEnabled(user->canEditBooks() && bookChosen);
    deleteButton->setEnabled(user->canEditBooks() && bookChosen);
    addToSaleButton->setEnabled(inStock);
    removeButton->setEnabled(cartHasItems && !selected(cartTable).isEmpty());
    clearButton->setEnabled(cartHasItems);
    checkoutButton->setEnabled(cartHasItems);
    editCustomerButton->setEnabled(customerChosen);
    deleteCustomerButton->setEnabled(customerChosen);
}

void MainWindow::refresh()
{
    showBooks();
    showCart();
    showCustomers();
    showHistory();
    showSales();
    showReports();
    showFacts();
    updateButtons();
}
