#pragma once
#include <QtWidgets>
#include "models/customer.h"

// Form for adding a new customer (existing = nullptr) or editing one
class CustomerDialog : public QDialog {
private:
    QLineEdit *nameBox, *phoneBox;

public:
    CustomerDialog(QWidget *parent, Customer *existing);
    string getName();
    string getPhone();
};
