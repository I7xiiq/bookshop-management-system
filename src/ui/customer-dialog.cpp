#include "ui/customer-dialog.h"
#include "ui/format.h"

CustomerDialog::CustomerDialog(QWidget *parent, Customer *existing) : QDialog(parent)
{
    setWindowTitle(existing == nullptr ? "Add Customer" : "Edit Customer");
    nameBox = new QLineEdit;
    phoneBox = new QLineEdit;
    nameBox->setPlaceholderText("Required");
    phoneBox->setPlaceholderText("Digits only, e.g. 01001234567");
    setMinimumWidth(380);

    QFormLayout *form = new QFormLayout(this);
    form->addRow("Name", nameBox);
    form->addRow("Phone", phoneBox);
    QDialogButtonBox *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    box->button(QDialogButtonBox::Ok)->setText("Save");
    box->button(QDialogButtonBox::Ok)->setProperty("kind", "primary");
    form->setSpacing(10);
    form->addRow(box);
    connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);

    if (existing != nullptr) {
        nameBox->setText(qs(existing->getName()));
        phoneBox->setText(qs(existing->getPhone()));
    }
}

string CustomerDialog::getName()  { return clean(nameBox->text()); }
string CustomerDialog::getPhone() { return clean(phoneBox->text()); }
