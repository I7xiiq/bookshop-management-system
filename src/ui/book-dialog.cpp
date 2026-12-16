#include "ui/book-dialog.h"
#include "ui/format.h"

BookDialog::BookDialog(QWidget *parent, Book *existing) : QDialog(parent)
{
    setWindowTitle(existing == nullptr ? "Add Book" : "Edit Book");
    isbnBox = new QLineEdit;
    titleBox = new QLineEdit;
    authorBox = new QLineEdit;
    categoryBox = new QLineEdit;
    priceBox = new QDoubleSpinBox;
    quantityBox = new QSpinBox;
    priceBox->setMaximum(100000);
    quantityBox->setMaximum(100000);

    QFormLayout *form = new QFormLayout(this);
    form->addRow("ISBN", isbnBox);
    form->addRow("Title", titleBox);
    form->addRow("Author", authorBox);
    form->addRow("Category", categoryBox);
    form->addRow("Price", priceBox);
    form->addRow("Quantity", quantityBox);
    QDialogButtonBox *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(box);
    connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);

    if (existing != nullptr) {
        isbnBox->setText(qs(existing->getIsbn()));
        isbnBox->setReadOnly(true);
        titleBox->setText(qs(existing->getTitle()));
        authorBox->setText(qs(existing->getAuthor()));
        categoryBox->setText(qs(existing->getCategory()));
        priceBox->setValue(existing->getPrice());
        quantityBox->setValue(existing->getQuantity());
    }
}

Book BookDialog::getBook()
{
    return Book(clean(isbnBox->text()), clean(titleBox->text()), clean(authorBox->text()),
                clean(categoryBox->text()), priceBox->value(), quantityBox->value());
}
