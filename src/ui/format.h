#pragma once

#include <QString>
#include <string>

#include "models/money.h"

inline const QString CURRENCY = "EGP";

inline QString toQString(const std::string &text) { return QString::fromStdString(text); }

inline std::string toField(QString text) { return text.remove('|').trimmed().toStdString(); }

inline QString formatMoney(Cents cents)
{
    return QString::number(fromCents(cents), 'f', 2) + " " + CURRENCY;
}
