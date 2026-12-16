#pragma once
#include <QtWidgets>
#include "models/book.h"

// Form for adding a new book (existing = nullptr) or editing one
class BookDialog : public QDialog {
private:
    QLineEdit *isbnBox, *titleBox, *authorBox, *categoryBox;
    QDoubleSpinBox *priceBox;
    QSpinBox *quantityBox;

public:
    BookDialog(QWidget *parent, Book *existing);
    Book getBook();
};
