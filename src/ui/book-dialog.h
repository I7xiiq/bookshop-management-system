#pragma once

#include <QDialog>

#include "models/book.h"

class QDoubleSpinBox;
class QLineEdit;
class QSpinBox;

class BookDialog : public QDialog {
public:
    BookDialog(QWidget *parent, const Book *existing);

    Book toBook() const;

private:
    QLineEdit *isbnInput;
    QLineEdit *titleInput;
    QLineEdit *authorInput;
    QLineEdit *categoryInput;
    QDoubleSpinBox *priceInput;
    QSpinBox *quantityInput;
};
