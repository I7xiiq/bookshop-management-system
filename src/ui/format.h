#pragma once
#include <QString>
#include <string>
using namespace std;

inline QString qs(const string &s) { return QString::fromStdString(s); }
inline QString money(double v) { return QString::number(v, 'f', 2) + " EGP"; }
inline string clean(QString s) { return s.remove('|').trimmed().toStdString(); }
