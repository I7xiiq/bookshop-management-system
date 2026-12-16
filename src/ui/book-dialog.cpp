#include "ui/book-dialog.h"

#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>

#include "ui/format.h"

namespace {

constexpr double MAX_PRICE = 100000;
constexpr int MAX_QUANTITY = 100000;

}

BookDialog::BookDialog(QWidget *parent, const Book *existing)
    : QDialog(parent), isbnInput(new QLineEdit), titleInput(new QLineEdit),
      authorInput(new QLineEdit), categoryInput(new QLineEdit), priceInput(new QDoubleSpinBox),
      quantityInput(new QSpinBox)
{
    setWindowTitle(existing ? "Edit Book" : "Add Book");

    priceInput->setMaximum(MAX_PRICE);
    priceInput->setSuffix(" " + CURRENCY);
    quantityInput->setMaximum(MAX_QUANTITY);

    auto *form = new QFormLayout(this);
    form->addRow("&ISBN", isbnInput);
    form->addRow("&Title", titleInput);
    form->addRow("&Author", authorInput);
    form->addRow("&Category", categoryInput);
    form->addRow("&Price", priceInput);
    form->addRow("&Quantity", quantityInput);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    if (!existing)
        return;

    isbnInput->setText(toQString(existing->getIsbn()));
    isbnInput->setReadOnly(true);
    titleInput->setText(toQString(existing->getTitle()));
    authorInput->setText(toQString(existing->getAuthor()));
    categoryInput->setText(toQString(existing->getCategory()));
    priceInput->setValue(fromCents(existing->getPrice()));
    quantityInput->setValue(existing->getQuantity());
    titleInput->setFocus();
}

Book BookDialog::toBook() const
{
    return Book(toField(isbnInput->text()), toField(titleInput->text()), toField(authorInput->text()),
                toField(categoryInput->text()), toCents(priceInput->value()), quantityInput->value());
}
