#pragma once

#include <QDialog>
#include <string>

#include "models/customer.h"

class QLineEdit;

class CustomerDialog : public QDialog {
public:
    CustomerDialog(QWidget *parent, const Customer *existing);

    std::string name() const;
    std::string phone() const;

private:
    QLineEdit *nameInput;
    QLineEdit *phoneInput;
};
