#include "dati/migrazioni.h"

#include "dati/utilsql.h"
#include "dominio/repository.h"

#include <QSqlError>

#include <iterator>
#include <string>

namespace bloom {

namespace {

struct Migrazione
{
    int versione;
    void (*applica)(const QSqlDatabase &db);
};

// Schema iniziale (specifica, sezione 5).
void migrazione1(const QSqlDatabase &db)
{
    sql::eseguiDiretto(db, QStringLiteral(R"(
        CREATE TABLE abitudini (
            id INTEGER PRIMARY KEY,
            nome TEXT NOT NULL CHECK (length(trim(nome)) > 0),
            tipo TEXT NOT NULL CHECK (tipo IN ('da_fare', 'da_evitare')),
            descrizione_minimo TEXT CHECK (descrizione_minimo IS NULL
                OR (tipo = 'da_fare' AND length(trim(descrizione_minimo)) > 0)),
            ordine INTEGER NOT NULL,
            creata_il TEXT NOT NULL,
            archiviata_il TEXT
        ))"));
    sql::eseguiDiretto(db, QStringLiteral(R"(
        CREATE TABLE segni (
            abitudine_id INTEGER NOT NULL REFERENCES abitudini(id),
            data TEXT NOT NULL,
            stato TEXT NOT NULL CHECK (stato IN ('fatto', 'minimo')),
            PRIMARY KEY (abitudine_id, data)
        ))"));
    sql::eseguiDiretto(db, QStringLiteral("CREATE INDEX segni_per_data ON segni(data)"));
    sql::eseguiDiretto(db, QStringLiteral(R"(
        CREATE TABLE pagine_diario (
            data TEXT NOT NULL PRIMARY KEY,
            umore TEXT CHECK (umore IN ('pesante', 'cosi_cosi', 'serena')),
            testo TEXT NOT NULL DEFAULT '',
            aggiornata_il TEXT NOT NULL
        ))"));
    sql::eseguiDiretto(db, QStringLiteral(R"(
        CREATE TABLE stato_bloom (
            id INTEGER PRIMARY KEY CHECK (id = 1),
            passi_massimi INTEGER NOT NULL DEFAULT 0 CHECK (passi_massimi >= 0)
        ))"));
    sql::eseguiDiretto(db, QStringLiteral("INSERT INTO stato_bloom(id) VALUES(1)"));
}

// Colore e icona, facoltativi. I nomi non sono vincolati: il catalogo può crescere senza migrazioni.
void migrazione2(const QSqlDatabase &db)
{
    sql::eseguiDiretto(db, QStringLiteral("ALTER TABLE abitudini ADD COLUMN colore TEXT"));
    sql::eseguiDiretto(db, QStringLiteral("ALTER TABLE abitudini ADD COLUMN icona TEXT"));
}

// Una migrazione pubblicata non si modifica più: si aggiunge la successiva.
constexpr Migrazione migrazioni[] = {
    {1, migrazione1},
    {2, migrazione2},
};

} // namespace

int versioneSchemaAttesa()
{
    return std::end(migrazioni)[-1].versione;
}

int versioneSchema(const QSqlDatabase &db)
{
    QSqlQuery query = sql::prepara(db, QStringLiteral("PRAGMA user_version"));
    sql::esegui(query);
    return query.next() ? query.value(0).toInt() : 0;
}

void applicaMigrazioni(const QSqlDatabase &db)
{
    const int versione = versioneSchema(db);
    if (versione > versioneSchemaAttesa())
        throw ErroreDati("Il database è della versione " + std::to_string(versione)
                         + ", più recente di quella gestita dall'app ("
                         + std::to_string(versioneSchemaAttesa()) + ").");

    QSqlDatabase connessione = db;
    for (const Migrazione &migrazione : migrazioni) {
        if (migrazione.versione <= versione)
            continue;
        const std::string nome = "migrazione " + std::to_string(migrazione.versione);
        if (!connessione.transaction())
            throw ErroreDati("Impossibile iniziare la " + nome + ": " + connessione.lastError().text().toStdString());
        try {
            migrazione.applica(db);
            sql::eseguiDiretto(db, QStringLiteral("PRAGMA user_version = %1").arg(migrazione.versione));
            if (!connessione.commit())
                throw ErroreDati("Impossibile concludere la " + nome + ": " + connessione.lastError().text().toStdString());
        } catch (...) {
            connessione.rollback();
            throw;
        }
    }
}

} // namespace bloom
