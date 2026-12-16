#include "ui/customer-dialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>

#include "ui/format.h"

CustomerDialog::CustomerDialog(QWidget *parent, const Customer *existing)
    : QDialog(parent), nameInput(new QLineEdit), phoneInput(new QLineEdit)
{
    setWindowTitle(existing ? "Edit Customer" : "Add Customer");

    auto *form = new QFormLayout(this);
    form->addRow("&Name", nameInput);
    form->addRow("&Phone", phoneInput);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    if (!existing)
        return;

    nameInput->setText(toQString(existing->getName()));
    phoneInput->setText(toQString(existing->getPhone()));
}

std::string CustomerDialog::name() const { return toField(nameInput->text()); }

std::string CustomerDialog::phone() const { return toField(phoneInput->text()); }
