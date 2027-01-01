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
    abitudine.aspetto.colore = sql::testoOpzionale(q.value(7)).value_or(std::string());
    abitudine.aspetto.icona = sql::testoOpzionale(q.value(8)).value_or(std::string());
    return abitudine;
}

// Una scelta mancante è un valore nullo.
QVariant facoltativo(const std::string &nome)
{
    return nome.empty() ? QVariant() : QVariant(sql::testo(nome));
}

void legaCampi(QSqlQuery &q, const Abitudine &abitudine)
{
    q.addBindValue(sql::testo(abitudine.nome));
    q.addBindValue(sql::testo(testo(abitudine.tipo)));
    q.addBindValue(sql::valore(abitudine.descrizioneMinimo));
    q.addBindValue(abitudine.ordine);
    q.addBindValue(sql::testo(abitudine.creataIl.iso()));
    q.addBindValue(sql::valore(abitudine.archiviataIl));
    q.addBindValue(facoltativo(abitudine.aspetto.colore));
    q.addBindValue(facoltativo(abitudine.aspetto.icona));
}

StatoSegno leggiStato(const QVariant &valore)
{
    const std::string stato = sql::stringa(valore);
    const std::optional<StatoSegno> letto = statoDaTesto(stato);
    if (!letto)
        throw ErroreDati("Stato di un segno sconosciuto: " + stato);
    return *letto;
}

PaginaDiario leggiPagina(const QSqlQuery &q)
{
    PaginaDiario pagina;
    pagina.data = sql::data(q.value(0));
    if (const std::optional<std::string> umore = sql::testoOpzionale(q.value(1))) {
        pagina.umore = umoreDaTesto(*umore);
        if (!pagina.umore)
            throw ErroreDati("Umore sconosciuto: " + *umore);
    }
    pagina.testo = sql::stringa(q.value(2));
    pagina.aggiornataIl = sql::stringa(q.value(3));
    return pagina;
}

// Senza righe MIN() restituisce un valore nullo.
std::optional<Data> dataPiuVecchia(const QSqlDatabase &db, const QString &testo)
{
    QSqlQuery q = sql::prepara(db, testo);
    sql::esegui(q);
    return q.next() ? sql::dataOpzionale(q.value(0)) : std::nullopt;
}

} // namespace

std::vector<Abitudine> RepositorioAbitudiniSqlite::tutte()
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT id, nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il, colore, icona"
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
        "SELECT id, nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il, colore, icona"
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
        "INSERT INTO abitudini(nome, tipo, descrizione_minimo, ordine, creata_il, archiviata_il, colore, icona)"
        " VALUES(?, ?, ?, ?, ?, ?, ?, ?)"));
    legaCampi(q, abitudine);
    sql::esegui(q);
    abitudine.id = q.lastInsertId().toLongLong();
}

void RepositorioAbitudiniSqlite::aggiorna(const Abitudine &abitudine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "UPDATE abitudini SET nome = ?, tipo = ?, descrizione_minimo = ?, ordine = ?, creata_il = ?,"
        " archiviata_il = ?, colore = ?, icona = ? WHERE id = ?"));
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

std::vector<Segno> RepositorioSegniSqlite::traDate(const Data &inizio, const Data &fine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT abitudine_id, data, stato FROM segni WHERE data BETWEEN ? AND ? ORDER BY data, abitudine_id"));
    q.addBindValue(sql::testo(inizio.iso()));
    q.addBindValue(sql::testo(fine.iso()));
    sql::esegui(q);
    std::vector<Segno> segni;
    while (q.next())
        segni.push_back(Segno{q.value(0).toLongLong(), sql::data(q.value(1)), leggiStato(q.value(2))});
    return segni;
}

std::vector<Data> RepositorioSegniSqlite::giorniSegnati(const Data &inizio, const Data &fine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT DISTINCT data FROM segni WHERE data BETWEEN ? AND ? ORDER BY data"));
    q.addBindValue(sql::testo(inizio.iso()));
    q.addBindValue(sql::testo(fine.iso()));
    sql::esegui(q);
    std::vector<Data> giorni;
    while (q.next())
        giorni.push_back(sql::data(q.value(0)));
    return giorni;
}

std::optional<Data> RepositorioSegniSqlite::primaData()
{
    return dataPiuVecchia(m_db, QStringLiteral("SELECT MIN(data) FROM segni"));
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

std::optional<PaginaDiario> RepositorioDiarioSqlite::delGiorno(const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT data, umore, testo, aggiornata_il FROM pagine_diario WHERE data = ?"));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
    if (!q.next())
        return std::nullopt;
    return leggiPagina(q);
}

std::vector<PaginaDiario> RepositorioDiarioSqlite::primaDi(const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT data, umore, testo, aggiornata_il FROM pagine_diario WHERE data < ? ORDER BY data DESC"));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
    std::vector<PaginaDiario> pagine;
    while (q.next())
        pagine.push_back(leggiPagina(q));
    return pagine;
}

// Si usa a ogni segno su tutto lo storico: l'inizio del testo basta quasi sempre a
// dire che la pagina è valida, e solo negli altri casi si legge per intero.
std::vector<Data> RepositorioDiarioSqlite::giorniConPagina(const Data &inizio, const Data &fine)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "SELECT data, umore, substr(testo, 1, 40), aggiornata_il FROM pagine_diario"
        " WHERE data BETWEEN ? AND ? ORDER BY data"));
    q.addBindValue(sql::testo(inizio.iso()));
    q.addBindValue(sql::testo(fine.iso()));
    sql::esegui(q);
    std::vector<Data> giorni;
    while (q.next()) {
        const PaginaDiario inizioPagina = leggiPagina(q);
        if (inizioPagina.valida() || delGiorno(inizioPagina.data).value_or(PaginaDiario{}).valida())
            giorni.push_back(inizioPagina.data);
    }
    return giorni;
}

std::optional<Data> RepositorioDiarioSqlite::primaData()
{
    return dataPiuVecchia(m_db, QStringLiteral("SELECT MIN(data) FROM pagine_diario"));
}

void RepositorioDiarioSqlite::salva(const PaginaDiario &pagina)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "INSERT INTO pagine_diario(data, umore, testo, aggiornata_il) VALUES(?, ?, ?, ?)"
        " ON CONFLICT(data) DO UPDATE SET umore = excluded.umore, testo = excluded.testo,"
        " aggiornata_il = excluded.aggiornata_il"));
    q.addBindValue(sql::testo(pagina.data.iso()));
    q.addBindValue(pagina.umore ? QVariant(sql::testo(testo(*pagina.umore))) : QVariant());
    q.addBindValue(sql::testo(pagina.testo));
    q.addBindValue(sql::testo(pagina.aggiornataIl));
    sql::esegui(q);
}

void RepositorioDiarioSqlite::rimuovi(const Data &data)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral("DELETE FROM pagine_diario WHERE data = ?"));
    q.addBindValue(sql::testo(data.iso()));
    sql::esegui(q);
}

int RepositorioBloomSqlite::passiMassimi()
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral("SELECT passi_massimi FROM stato_bloom WHERE id = 1"));
    sql::esegui(q);
    return q.next() ? q.value(0).toInt() : 0;
}

void RepositorioBloomSqlite::salvaPassiMassimi(int passi)
{
    QSqlQuery q = sql::prepara(m_db, QStringLiteral(
        "INSERT INTO stato_bloom(id, passi_massimi) VALUES(1, ?)"
        " ON CONFLICT(id) DO UPDATE SET passi_massimi = excluded.passi_massimi"));
    q.addBindValue(passi);
    sql::esegui(q);
}

} // namespace bloom
