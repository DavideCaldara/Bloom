#pragma once

#include <QSqlDatabase>

namespace bloom {

// Versione dello schema raggiunta dall'ultima migrazione conosciuta.
int versioneSchemaAttesa();

// Legge PRAGMA user_version.
int versioneSchema(const QSqlDatabase &db);

// Applica in ordine le migrazioni mancanti, ciascuna nella propria transazione
// insieme all'aggiornamento di PRAGMA user_version. Solleva ErroreDati se una
// migrazione fallisce (e la annulla) o se il database è più recente dell'app.
void applicaMigrazioni(const QSqlDatabase &db);

} // namespace bloom
