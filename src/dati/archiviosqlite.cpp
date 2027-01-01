#include "dati/archiviosqlite.h"

#include "dati/migrazioni.h"
#include "dati/repositorysqlite.h"
#include "dati/utilsql.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QUuid>

#include <string>

namespace bloom {

namespace {

QSqlDatabase connessione(const QString &nome)
{
    return QSqlDatabase::database(nome, false);
}

} // namespace

std::unique_ptr<ArchivioSqlite> ArchivioSqlite::apri(const QString &percorso)
{
    const QString nome = QStringLiteral("bloom-") + QUuid::createUuid().toString(QUuid::WithoutBraces);
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), nome);
        db.setDatabaseName(percorso);
        if (!db.open()) {
            const std::string errore = db.lastError().text().toStdString();
            db = QSqlDatabase();
            QSqlDatabase::removeDatabase(nome);
            throw ErroreDati("«" + percorso.toStdString() + "»: " + errore);
        }
    }

    // Da qui in poi è l'archivio a chiudere e rimuovere la connessione.
    auto archivio = std::make_unique<ArchivioSqlite>(Chiave{}, nome);
    const QSqlDatabase db = connessione(nome);
    sql::eseguiDiretto(db, QStringLiteral("PRAGMA foreign_keys = ON"));
    applicaMigrazioni(db);
    return archivio;
}

ArchivioSqlite::ArchivioSqlite(Chiave, QString nomeConnessione)
    : m_nomeConnessione(std::move(nomeConnessione))
    , m_abitudini(std::make_unique<RepositorioAbitudiniSqlite>(connessione(m_nomeConnessione)))
    , m_segni(std::make_unique<RepositorioSegniSqlite>(connessione(m_nomeConnessione)))
    , m_diario(std::make_unique<RepositorioDiarioSqlite>(connessione(m_nomeConnessione)))
    , m_bloom(std::make_unique<RepositorioBloomSqlite>(connessione(m_nomeConnessione)))
{
}

ArchivioSqlite::~ArchivioSqlite()
{
    // I repository tengono copie della connessione: vanno distrutti prima di rimuoverla.
    m_abitudini.reset();
    m_segni.reset();
    m_diario.reset();
    m_bloom.reset();
    {
        QSqlDatabase db = connessione(m_nomeConnessione);
        db.close();
    }
    QSqlDatabase::removeDatabase(m_nomeConnessione);
}

RepositorioAbitudini &ArchivioSqlite::abitudini()
{
    return *m_abitudini;
}

RepositorioSegni &ArchivioSqlite::segni()
{
    return *m_segni;
}

RepositorioDiario &ArchivioSqlite::diario()
{
    return *m_diario;
}

RepositorioBloom &ArchivioSqlite::bloom()
{
    return *m_bloom;
}

void ArchivioSqlite::inTransazione(const std::function<void()> &operazione)
{
    QSqlDatabase db = connessione(m_nomeConnessione);
    if (!db.transaction())
        throw ErroreDati("Impossibile iniziare la transazione: " + db.lastError().text().toStdString());
    try {
        operazione();
        if (!db.commit())
            throw ErroreDati("Impossibile concludere la transazione: " + db.lastError().text().toStdString());
    } catch (...) {
        db.rollback();
        throw;
    }
}

} // namespace bloom
