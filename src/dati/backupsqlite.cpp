#include "dati/backupsqlite.h"

#include "dati/archiviosqlite.h"
#include "dati/migrazioni.h"
#include "dati/utilsql.h"

#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSqlDatabase>
#include <QUuid>

#include <algorithm>
#include <filesystem>
#include <memory>
#include <system_error>
#include <vector>

namespace bloom {

namespace {

using Motivo = ErroreBackup::Motivo;

QString fileEsportazione(const QString &database) { return database + QStringLiteral(".esportazione"); }
// Copia del backup scelto, in attesa della conferma.
QString fileInProva(const QString &database) { return database + QStringLiteral(".ripristino-in-prova"); }
// Copia confermata, da applicare alla riapertura.
QString filePendente(const QString &database) { return database + QStringLiteral(".ripristino-pendente"); }
// Ripristino cominciato: se si trova all'avvio, il tentativo di prima si è interrotto.
QString fileInCorso(const QString &database) { return database + QStringLiteral(".ripristino-in-corso"); }

// File di appoggio di SQLite: accanto a un altro database ne rovinerebbero i dati.
bool rimuoviAppoggio(const QString &percorso)
{
    bool tolti = true;
    for (const char *suffisso : {"-journal", "-wal", "-shm"}) {
        const QString file = percorso + QLatin1StringView(suffisso);
        if (QFile::exists(file) && !QFile::remove(file))
            tolti = false;
    }
    return tolti;
}

void rimuoviDatabase(const QString &percorso)
{
    QFile::remove(percorso);
    rimuoviAppoggio(percorso);
}

// Toglie un file di lavoro alla fine dell'operazione, anche dopo un errore.
class FileTemporaneo
{
public:
    explicit FileTemporaneo(QString percorso) : m_percorso(std::move(percorso)) { rimuoviDatabase(m_percorso); }
    ~FileTemporaneo()
    {
        if (!m_percorso.isEmpty())
            rimuoviDatabase(m_percorso);
    }
    FileTemporaneo(const FileTemporaneo &) = delete;
    FileTemporaneo &operator=(const FileTemporaneo &) = delete;

    void conserva() { m_percorso.clear(); }

private:
    QString m_percorso;
};

// Connessione a parte, che si apre senza migrazioni.
class Connessione
{
public:
    explicit Connessione(const QString &percorso)
        : m_nome(QStringLiteral("backup-") + QUuid::createUuid().toString(QUuid::WithoutBraces))
    {
        m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_nome);
        m_db.setDatabaseName(percorso);
        m_db.open(); // se non riesce, lo dice la prima query
    }
    ~Connessione()
    {
        m_db.close();
        m_db = QSqlDatabase();
        QSqlDatabase::removeDatabase(m_nome);
    }
    Connessione(const Connessione &) = delete;
    Connessione &operator=(const Connessione &) = delete;

    const QSqlDatabase &db() const { return m_db; }

private:
    QString m_nome;
    QSqlDatabase m_db;
};

QString percorso(const std::string &testo)
{
    return QString::fromUtf8(testo.data(), static_cast<qsizetype>(testo.size()));
}

bool indirizzoAndroid(const QString &percorso)
{
    return percorso.startsWith(QLatin1StringView("content:"));
}

// Copia fino alla fine della lettura: la dimensione di un «content://» può non essere nota.
void copia(QFile &origine, QIODevice &destinazione)
{
    for (;;) {
        const QByteArray blocco = origine.read(1024 * 1024);
        if (origine.error() != QFileDevice::NoError)
            throw ErroreBackup(Motivo::NonLeggibile, "Lettura interrotta.");
        if (blocco.isEmpty())
            return;
        if (destinazione.write(blocco) != blocco.size())
            throw ErroreBackup(Motivo::NonScritto, "Scrittura interrotta.");
    }
}

// Scrittura atomica: un errore lascia intatto il file che c'era.
void copiaSuFile(QFile &origine, const QString &destinazione)
{
    QSaveFile file(destinazione);
    if (!file.open(QIODevice::WriteOnly))
        throw ErroreBackup(Motivo::NonScritto, "File di destinazione non apribile.");
    copia(origine, file);
    if (!file.commit())
        throw ErroreBackup(Motivo::NonScritto, "File di destinazione non completato.");
}

// Su un indirizzo di Android la sostituzione atomica non esiste: un file scritto a metà si toglie.
void copiaSuIndirizzo(QFile &origine, const QString &destinazione)
{
    QFile file(destinazione);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Unbuffered))
        throw ErroreBackup(Motivo::NonScritto, "File di destinazione non apribile.");
    // Qt non svuota un documento che esisteva già. Dove non si può, per esempio su un
    // servizio in rete, il contenuto è comunque nuovo.
    file.resize(0);
    file.unsetError();
    try {
        copia(origine, file);
        file.close();
        if (file.error() != QFileDevice::NoError)
            throw ErroreBackup(Motivo::NonScritto, "File di destinazione non completato.");
    } catch (...) {
        file.close();
        file.remove();
        throw;
    }
}

// Rifiuta ciò che non è un database di Bloom integro, lo porta allo schema dell'app e lo legge
// per intero. Lavora su una copia nella cartella privata, mai sul file scelto.
ContenutoBackup esamina(const QString &file)
{
    try {
        {
            const Connessione connessione(file);
            QSqlQuery integrita = sql::prepara(connessione.db(), QStringLiteral("PRAGMA integrity_check"));
            sql::esegui(integrita);
            if (!integrita.next() || integrita.value(0).toString() != QLatin1StringView("ok"))
                throw ErroreBackup(Motivo::NonValido, "Il database è danneggiato.");

            // Prima le tabelle: il numero di versione di un'altra app non vuol dire nulla.
            QSqlQuery tabelle = sql::prepara(connessione.db(), QStringLiteral(
                "SELECT COUNT(*) FROM sqlite_master WHERE type = 'table'"
                " AND name IN ('abitudini', 'segni', 'pagine_diario', 'stato_bloom')"));
            sql::esegui(tabelle);
            if (!tabelle.next() || tabelle.value(0).toInt() != 4)
                throw ErroreBackup(Motivo::NonValido, "Non è un database di Bloom.");

            const int versione = versioneSchema(connessione.db());
            if (versione > versioneSchemaAttesa())
                throw ErroreBackup(Motivo::TroppoRecente, "Lo schema è più recente dell'app.");
            if (versione < 1)
                throw ErroreBackup(Motivo::NonValido, "Manca la versione dello schema.");

            QSqlQuery chiavi = sql::prepara(connessione.db(), QStringLiteral("PRAGMA foreign_key_check"));
            sql::esegui(chiavi);
            if (chiavi.next())
                throw ErroreBackup(Motivo::NonValido, "Ci sono segni senza abitudine.");
        }

        const std::unique_ptr<ArchivioSqlite> archivio = ArchivioSqlite::apri(file);
        // La lettura solleva un errore se trova date, stati o umori non validi. Le date più
        // vecchie si leggono a parte, perché un testo qualsiasi può stare fuori dall'intervallo.
        const Data inizio = *Data::crea(1, 1, 1);
        const Data fine = *Data::crea(9999, 12, 31);
        archivio->segni().primaData();
        archivio->diario().primaData();
        archivio->bloom().passiMassimi();
        const std::vector<Abitudine> abitudini = archivio->abitudini().tutte();
        const std::vector<Segno> segni = archivio->segni().traDate(inizio, fine);
        const std::vector<PaginaDiario> pagine = archivio->diario().primaDi(fine);

        ContenutoBackup contenuto;
        contenuto.vuoto = abitudini.empty() && segni.empty() && pagine.empty();
        if (!segni.empty())
            contenuto.ultimoGiorno = segni.back().data;
        if (!pagine.empty())
            contenuto.ultimoGiorno = std::max(contenuto.ultimoGiorno.value_or(inizio), pagine.front().data);
        return contenuto;
    } catch (const ErroreDati &errore) {
        throw ErroreBackup(Motivo::NonValido, errore.what());
    }
}

// Sostituisce il file di destinazione in un colpo solo, su Android e su Windows.
bool sostituisci(const QString &origine, const QString &destinazione)
{
    std::error_code errore;
    std::filesystem::rename(QFileInfo(origine).filesystemFilePath(), QFileInfo(destinazione).filesystemFilePath(),
                            errore);
    return !errore;
}

} // namespace

void BackupSqlite::esporta(const std::string &destinazione)
{
    const QString file = percorso(destinazione);
    const bool android = indirizzoAndroid(file);
    if (file.isEmpty() || (!android && QFileInfo(file) == QFileInfo(m_percorso)))
        throw ErroreBackup(Motivo::NonScritto, "La destinazione è il database in uso.");

    const QString istantanea = fileEsportazione(m_percorso);
    const FileTemporaneo temporaneo(istantanea);
    try {
        // Copia coerente anche con il database aperto; il file di destinazione non deve esistere.
        const Connessione connessione(m_percorso);
        QSqlQuery query = sql::prepara(connessione.db(), QStringLiteral("VACUUM INTO ?"));
        query.addBindValue(istantanea);
        sql::esegui(query);
    } catch (const ErroreDati &errore) {
        throw ErroreBackup(Motivo::NonScritto, errore.what());
    }

    QFile origine(istantanea);
    if (!origine.open(QIODevice::ReadOnly))
        throw ErroreBackup(Motivo::NonScritto, "Copia del database non leggibile.");
    if (android)
        copiaSuIndirizzo(origine, file);
    else
        copiaSuFile(origine, file);
}

ContenutoBackup BackupSqlite::controlla(const std::string &origine)
{
    QFile file(percorso(origine));
    if (!file.open(QIODevice::ReadOnly))
        throw ErroreBackup(Motivo::NonLeggibile, "File non apribile.");
    // Un file qualsiasi, anche enorme, si riconosce prima di copiarlo.
    const QByteArray firma = QByteArrayLiteral("SQLite format 3\0");
    const QByteArray inizio = file.read(firma.size());
    if (file.error() != QFileDevice::NoError)
        throw ErroreBackup(Motivo::NonLeggibile, "Lettura interrotta.");
    if (inizio != firma)
        throw ErroreBackup(Motivo::NonValido, "Non è un database SQLite.");
    // Si riapre invece di tornare indietro: non tutti i «content://» lo permettono.
    file.close();
    if (!file.open(QIODevice::ReadOnly))
        throw ErroreBackup(Motivo::NonLeggibile, "File non apribile.");

    const QString copiaPrivata = fileInProva(m_percorso);
    FileTemporaneo temporaneo(copiaPrivata);
    copiaSuFile(file, copiaPrivata);
    const ContenutoBackup contenuto = esamina(copiaPrivata);
    temporaneo.conserva();
    return contenuto;
}

void BackupSqlite::conferma()
{
    const QString copiaPrivata = fileInProva(m_percorso);
    if (!QFile::exists(copiaPrivata) || !rimuoviAppoggio(copiaPrivata)
        || !sostituisci(copiaPrivata, filePendente(m_percorso)))
        throw ErroreBackup(Motivo::NonScritto, "Ripristino non preparato.");
}

void BackupSqlite::annulla()
{
    rimuoviDatabase(fileInProva(m_percorso));
}

EsitoRipristino BackupSqlite::applicaRipristino(const QString &percorsoDatabase)
{
    // Resti di un'operazione interrotta: contengono anche il diario.
    rimuoviDatabase(fileEsportazione(percorsoDatabase));
    rimuoviDatabase(fileInProva(percorsoDatabase));

    const QString pendente = filePendente(percorsoDatabase);
    const QString inCorso = fileInCorso(percorsoDatabase);
    const bool interrotto = QFile::exists(inCorso);
    const FileTemporaneo temporaneo(inCorso);
    if (!QFile::exists(pendente))
        return interrotto ? EsitoRipristino::NonRiuscito : EsitoRipristino::Nessuno;

    try {
        // Da qui in poi non si riprova più, comunque vada.
        if (!sostituisci(pendente, inCorso)) {
            rimuoviDatabase(pendente);
            return EsitoRipristino::NonRiuscito;
        }
        // Di nuovo, perché intanto l'app può essere stata aggiornata.
        esamina(inCorso);
        // Aprendo i dati di prima, SQLite chiude un'eventuale scrittura interrotta: solo dopo
        // si possono togliere i file di appoggio senza rischiare i dati, se qualcosa va storto.
        if (QFile::exists(percorsoDatabase)) {
            const Connessione connessione(percorsoDatabase);
            versioneSchema(connessione.db());
        }
        if (!rimuoviAppoggio(percorsoDatabase) || !rimuoviAppoggio(inCorso)
            || !sostituisci(inCorso, percorsoDatabase))
            return EsitoRipristino::NonRiuscito;
        return EsitoRipristino::Riuscito;
    } catch (const std::exception &) {
        return EsitoRipristino::NonRiuscito;
    }
}

} // namespace bloom
