#pragma once

#include "dominio/data.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QVariant>

#include <optional>
#include <string>
#include <string_view>

// Supporto per i repository SQLite: query con errori trasformati in ErroreDati
// e conversioni tra tipi del dominio e valori SQL.
namespace bloom::sql {

QSqlQuery prepara(const QSqlDatabase &db, const QString &testo);
void esegui(QSqlQuery &query);
void eseguiDiretto(const QSqlDatabase &db, const QString &testo);

QString testo(std::string_view valore);
std::string stringa(const QVariant &valore);

QVariant valore(const std::optional<std::string> &testo);
QVariant valore(const std::optional<Data> &data);

std::optional<std::string> testoOpzionale(const QVariant &valore);
std::optional<Data> dataOpzionale(const QVariant &valore);
Data data(const QVariant &valore);

} // namespace bloom::sql
