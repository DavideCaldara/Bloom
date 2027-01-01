#include "dati/repositorysqlite.h"

#include "dati/utilsql.h"

#include <string>

namespace bloom {

namespace {

Abitudine leggiAbitudine(const QSqlQuery &q)
{
    Abitudine abitudine;
    abitudine.id = q.value(0).toLongLong();
    abitudine.nome = sql::stringa(q.value(1));
    const std::string tipo = sql::stringa(q.value(2));
    const std::optional<TipoAbitudine> tipoLetto = tipoDaTesto(tipo);
    if (!tipoLetto)
        throw ErroreDati("Tipo di abitudine sconosciuto: " + tipo);
    abitudine.tipo = *tipoLetto;
    abitudine.descrizioneMinimo = sql::testoOpzionale(q.value(3));
    abitudine.ordine = q.value(4).toInt();
    abitudine.creataIl = sql::data(q.value(5));
    abitudine.archiviataIl = sql::dataOpzionale(q.value(6));
    return abitudine;
}

void legaCampi(QSqlQuery &q, const Abitudine &abitudine)
{
    q.addBindValue(sql::testo(abitudine.nome));
    q.addBindValue(sql::testo(testo(abitudine.tipo)));
    q.addBindValue(sql::valore(abitudine.descrizioneMinimo));
    q.addBindValue(abitudine.ordine);
    q.addBindValue(sql::testo(abitudine.creataIl.iso()));
    q.addBindValue(sql::valore(abitudine.archiviataIl));
}

StatoSegno leggiStato(const QVariant &valore)
{
    const std::string stato = sql::stringa(valore);
    const std::optional<StatoSegno> letto = statoDaTesto(stato);
    if (!letto)
        throw ErroreDati("Stato di un segno sconosciuto: " + stato);
    return *letto;
}

} // namespace

std::vector<Abitudine> RepositorioAbitudiniSqlite::tutte()
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT id, nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il"
        " FROM abitudini ORDER BY ordine, id"));
    sql::esegui(q);
    std::vector<Abitudine> abitudini;
    while (q.next())
        abitudini.push_back(leggiAbitudine(q));
    return abitudini;
}

std::optional<Abitudine> RepositorioAbitudiniSqlite::perId(Id id)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT id, nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il"
        " FROM abitudini WHERE id = ?"));
    q.addBindValue(static_cast<qint64>(id));
    sql::esegui(q);
    if (!q.next())
        return std::nullopt;
    return leggiAbitudine(q);
}

void RepositorioAbitudiniSqlite::inserisci(Abitudine &abitudine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "INSERT INTO abitudini(nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il)"
        " VALUES(?, ?, ?, ?, ?, ?)"));
    legaCampi(q, abitudine);
    sql::esegui(q);
    abitudine.id = q.lastInsertId().toLongLong();
}

void RepositorioAbitudiniSqlite::aggiorna(const Abitudine &abitudine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "UPDATE abitudini SET nome = ?, tipo = ?, descrizione_minimo = ?, ordine = ?, creata_il = ?,"
        " archiviata_il = ? WHERE id = ?"));
    legaCampi(q, abitudine);
    q.addBindValue(static_cast<qint64>(abitudine.id));
    sql::esegui(q);
}

std::vector<Segno> RepositorioSegniSqlite::delGiorno(const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral("SELECT abitudine_id, stato FROM segni WHERE data = ?"));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
    std::vector<Segno> segni;
    while (q.next())
        segni.push_back(Segno{q.value(0).toLongLong(), data, leggiStato(q.value(1))});
    return segni;
}

std::optional<StatoSegno> RepositorioSegniSqlite::stato(Id abitudineId, const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral("SELECT stato FROM segni WHERE abitudine_id = ? AND data = ?"));
    q.addBindValue(static_cast<qint64>(abitudineId));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
    if (!q.next())
        return std::nullopt;
    return leggiStato(q.value(0));
}

void RepositorioSegniSqlite::imposta(const Segno &segno)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "INSERT INTO segni(abitudine_id, data, stato) VALUES(?, ?, ?)"
        " ON CONFLICT(abitudine_id, data) DO UPDATE SET stato = excluded.stato"));
    q.addBindValue(static_cast<qint64>(segno.abitudineId));
    q.addBindValue(sql::testo(segno.data.iso()));
    q.addBindValue(sql::testo(testo(segno.stato)));
    sql::esegui(q);
}

void RepositorioSegniSqlite::rimuovi(Id abitudineId, const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral("DELETE FROM segni WHERE abitudine_id = ? AND data = ?"));
    q.addBindValue(static_cast<qint64>(abitudineId));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
}

} // namespace bloom
