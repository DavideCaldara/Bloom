#include "dati/provabackup.h"

#include "dati/archiviosqlite.h"
#include "dati/backupsqlite.h"
#include "dati/migrazioni.h"
#include "dati/utilsql.h"

#include <QDir>
#include <QFile>
#include <QSqlDatabase>
#include <QTemporaryDir>

#include <functional>
#include <string_view>

namespace bloom {

namespace {

class Resoconto
{
public:
    void sezione(std::string_view titolo) { m_testo.append("\n").append(titolo).append("\n"); }

    void controlla(std::string_view nome, const std::string &ottenuto, std::string_view atteso)
    {
        const bool uguale = ottenuto == atteso;
        ++m_controlli;
        m_diversi += uguale ? 0 : 1;
        m_testo.append(uguale ? "ok       " : "DIVERSO  ").append(nome).append(": ").append(ottenuto);
        if (!uguale)
            m_testo.append(" (atteso: ").append(atteso).append(")");
        m_testo += '\n';
    }

    EsitoProvaBackup concludi()
    {
        m_testo += "\n" + std::to_string(m_controlli) + " controlli, " + std::to_string(m_diversi) + " diversi\n";
        return {m_testo, m_diversi == 0};
    }

private:
    std::string m_testo;
    int m_controlli = 0;
    int m_diversi = 0;
};

std::string siNo(bool valore) { return valore ? "sì" : "no"; }

std::string nome(EsitoRipristino esito)
{
    switch (esito) {
    case EsitoRipristino::Nessuno: return "nessuno";
    case EsitoRipristino::Riuscito: return "riuscito";
    case EsitoRipristino::NonRiuscito: break;
    }
    return "non riuscito";
}

std::string esitoDi(const std::function<void()> &operazione)
{
    try {
        operazione();
        return "riuscito";
    } catch (const ErroreBackup &errore) {
        switch (errore.motivo()) {
        case ErroreBackup::Motivo::NonScritto: return "non scritto";
        case ErroreBackup::Motivo::NonLeggibile: return "non leggibile";
        case ErroreBackup::Motivo::NonValido: return "non valido";
        case ErroreBackup::Motivo::TroppoRecente: break;
        }
        return "troppo recente";
    }
}

std::string descrivi(const ContenutoBackup &contenuto)
{
    return (contenuto.vuoto ? "vuoto, " : "con dati, ")
        + (contenuto.ultimoGiorno ? contenuto.ultimoGiorno->iso() : std::string("nessun giorno"));
}

// Un'abitudine segnata, una pagina il giorno dopo e i passi di Bloom.
void riempi(const QString &percorso, const std::string &nome, const Data &giorno, int passi)
{
    const auto archivio = ArchivioSqlite::apri(percorso);
    Abitudine abitudine;
    abitudine.nome = nome;
    abitudine.creataIl = giorno;
    archivio->abitudini().inserisci(abitudine);
    archivio->segni().imposta({abitudine.id, giorno, StatoSegno::Fatto});
    archivio->diario().salva({giorno.piuGiorni(1), Umore::Serena, "pagina di " + nome, "2024-01-01T09:00:00"});
    archivio->bloom().salvaPassiMassimi(passi);
}

std::string contenuto(const QString &percorso)
{
    const auto archivio = ArchivioSqlite::apri(percorso);
    const Data fine = *Data::crea(9999, 12, 31);
    std::string testo;
    for (const Abitudine &abitudine : archivio->abitudini().tutte())
        testo += abitudine.nome + ", ";
    for (const Segno &segno : archivio->segni().traDate(*Data::crea(1, 1, 1), fine))
        testo += segno.data.iso() + ", ";
    for (const PaginaDiario &pagina : archivio->diario().primaDi(fine))
        testo += "[" + pagina.testo + "], ";
    return testo + std::to_string(archivio->bloom().passiMassimi()) + " passi";
}

void esegui(const QString &percorso, const QString &comando)
{
    const QString nomeConnessione = QStringLiteral("prova-backup");
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), nomeConnessione);
        db.setDatabaseName(percorso);
        db.open();
        sql::eseguiDiretto(db, comando);
        db.close();
    }
    QSqlDatabase::removeDatabase(nomeConnessione);
}

void scrivi(const QString &percorso, const QByteArray &dati)
{
    QFile file(percorso);
    if (file.open(QIODevice::WriteOnly))
        file.write(dati);
}

QByteArray leggi(const QString &percorso)
{
    QFile file(percorso);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

} // namespace

EsitoProvaBackup provaBackup()
{
    Resoconto r;
    const QTemporaryDir cartella;
    if (!cartella.isValid()) {
        r.controlla("Cartella temporanea", "non creata", "creata");
        return r.concludi();
    }
    // La lettera accentata controlla anche i percorsi non ASCII.
    QDir(cartella.path()).mkdir(QStringLiteral("perché"));
    QDir(cartella.path()).mkdir(QStringLiteral("copie"));
    const QDir dati(cartella.filePath(QStringLiteral("perché")));
    const QDir copie(cartella.filePath(QStringLiteral("copie")));
    const QString database = dati.filePath(QStringLiteral("bloom.db"));
    const QString copia = copie.filePath(QStringLiteral("copia.db"));
    const QString prova = copie.filePath(QStringLiteral("prova.db"));
    const auto soloDatabase = [&dati] { return dati.entryList(QDir::Files).join(QLatin1Char(' ')).toStdString(); };

    const Data giorno = *Data::crea(2024, 2, 28);
    const std::string datiUno = "Uno, 2024-02-28, [pagina di Uno], 30 passi";
    const std::string datiUnoDue = "Uno, Due, 2024-02-28, 2024-04-28, [pagina di Due], [pagina di Uno], 45 passi";
    riempi(database, "Uno", giorno, 30);
    BackupSqlite backup(database);
    const auto esporta = [&backup](const QString &file) {
        return esitoDi([&] { backup.esporta(file.toStdString()); });
    };
    const auto controlla = [&backup](const QString &file) {
        return esitoDi([&] { backup.controlla(file.toStdString()); });
    };

    r.sezione("Esportazione");
    {
        const auto aperto = ArchivioSqlite::apri(database);
        r.controlla("Con il database aperto", esporta(copia), "riuscito");
    }
    r.controlla("La copia contiene tutto", contenuto(copia), datiUno);
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");
    scrivi(prova, QByteArray(1024 * 1024, 'x'));
    r.controlla("Sopra un file più grande", esporta(prova), "riuscito");
    r.controlla("Resta solo il backup nuovo", siNo(leggi(prova) == leggi(copia)), "sì");
    r.controlla("Sopra il database in uso", esporta(database), "non scritto");
    r.controlla("In una cartella che non esiste", esporta(copie.filePath(QStringLiteral("manca/copia.db"))), "non scritto");
    r.controlla("Dati in uso", contenuto(database), datiUno);
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");

    r.sezione("Ripristino");
    riempi(database, "Due", giorno.piuGiorni(60), 45);
    r.controlla("Dati aggiunti dopo il backup", contenuto(database), datiUnoDue);
    r.controlla("Contenuto riconosciuto", descrivi(backup.controlla(copia.toStdString())), "con dati, 2024-02-29");
    backup.annulla();
    r.controlla("Annullato", nome(BackupSqlite::applicaRipristino(database)), "nessuno");
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");
    r.controlla("Conferma senza un backup controllato", esitoDi([&] { backup.conferma(); }), "non scritto");
    backup.controlla(copia.toStdString());
    backup.conferma();
    backup.annulla();
    r.controlla("Confermato, prima di riaprire", contenuto(database), datiUnoDue);
    scrivi(database + QStringLiteral("-journal"), "resto di una scrittura");
    r.controlla("Alla riapertura", nome(BackupSqlite::applicaRipristino(database)), "riuscito");
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");
    r.controlla("Dati e passi del backup", contenuto(database), datiUno);
    r.controlla("Alla riapertura seguente", nome(BackupSqlite::applicaRipristino(database)), "nessuno");

    const QString reinstallata = copie.filePath(QStringLiteral("reinstallata.db"));
    BackupSqlite nuova(reinstallata);
    nuova.controlla(copia.toStdString());
    nuova.conferma();
    r.controlla("Su un'app appena installata", nome(BackupSqlite::applicaRipristino(reinstallata)), "riuscito");
    r.controlla("Dati e passi del backup", contenuto(reinstallata), datiUno);

    r.sezione("Backup con pochi dati");
    const QString vuoto = copie.filePath(QStringLiteral("vuoto.db"));
    ArchivioSqlite::apri(vuoto);
    r.controlla("Senza niente", descrivi(backup.controlla(vuoto.toStdString())), "vuoto, nessun giorno");
    esegui(vuoto, QStringLiteral("INSERT INTO abitudini(nome, tipo, ordine, creata_il)"
                                 " VALUES('Sola', 'da_fare', 1, '2024-01-01')"));
    r.controlla("Solo un'abitudine", descrivi(backup.controlla(vuoto.toStdString())), "con dati, nessun giorno");
    backup.annulla();

    r.sezione("Schema precedente");
    const QString vecchio = copie.filePath(QStringLiteral("vecchio.db"));
    scrivi(vecchio, leggi(copia));
    esegui(vecchio, QStringLiteral("ALTER TABLE abitudini DROP COLUMN colore"));
    esegui(vecchio, QStringLiteral("ALTER TABLE abitudini DROP COLUMN icona"));
    esegui(vecchio, QStringLiteral("PRAGMA user_version = 1"));
    r.controlla("Senza colore e icona", controlla(vecchio), "riuscito");
    backup.annulla();
    r.controlla("Aggiornato conserva tutto", contenuto(vecchio), datiUno);
    {
        const auto archivio = ArchivioSqlite::apri(vecchio);
        Abitudine abitudine = archivio->abitudini().tutte().front();
        r.controlla("Aspetto dopo l'aggiornamento", "[" + abitudine.aspetto.colore + abitudine.aspetto.icona + "]", "[]");
        abitudine.aspetto = {"lilla", "cuore"};
        archivio->abitudini().aggiorna(abitudine);
        const AspettoAbitudine letto = archivio->abitudini().tutte().front().aspetto;
        r.controlla("Aspetto scelto e riletto", letto.colore + ", " + letto.icona, "lilla, cuore");
    }

    r.sezione("File rifiutati");
    // Ogni prova parte da una copia buona e la rovina.
    const auto conComando = [&](const QString &comando) {
        scrivi(prova, leggi(copia));
        esegui(prova, comando);
        return controlla(prova);
    };
    r.controlla("Che non esiste", controlla(copie.filePath(QStringLiteral("manca.db"))), "non leggibile");
    scrivi(prova, {});
    r.controlla("Vuoto", controlla(prova), "non valido");
    scrivi(prova, "un testo qualsiasi, che non è un database");
    r.controlla("Di testo", controlla(prova), "non valido");
    scrivi(prova, leggi(copia).left(leggi(copia).size() / 2));
    r.controlla("Troncato", controlla(prova), "non valido");
    QByteArray rovinato = leggi(copia);
    rovinato.replace(4096, 4096, QByteArray(4096, 'x'));
    scrivi(prova, rovinato);
    r.controlla("Rovinato all'interno", controlla(prova), "non valido");
    r.controlla("Senza una tabella", conComando(QStringLiteral("DROP TABLE stato_bloom")), "non valido");
    r.controlla("Senza una colonna", conComando(QStringLiteral("ALTER TABLE pagine_diario DROP COLUMN aggiornata_il")),
                "non valido");
    r.controlla("Senza versione", conComando(QStringLiteral("PRAGMA user_version = 0")), "non valido");
    r.controlla("Di una versione più recente",
                conComando(QStringLiteral("PRAGMA user_version = %1").arg(versioneSchemaAttesa() + 1)), "troppo recente");
    r.controlla("Con una data sbagliata", conComando(QStringLiteral("UPDATE segni SET data = '2024-02-31'")), "non valido");
    r.controlla("Con un segno senza abitudine", conComando(QStringLiteral("DELETE FROM abitudini")), "non valido");
    QFile::remove(prova);
    esegui(prova, QStringLiteral("CREATE TABLE conto(id INTEGER)"));
    esegui(prova, QStringLiteral("PRAGMA user_version = 99"));
    r.controlla("Di un'altra app", controlla(prova), "non valido");
    r.controlla("Dati in uso", contenuto(database), datiUno);
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");

    r.sezione("Ripristino che non riesce");
    const auto riapri = [&](const QString &suffisso, const QByteArray &lasciato) {
        scrivi(database + suffisso, lasciato);
        return nome(BackupSqlite::applicaRipristino(database));
    };
    r.controlla("Backup rovinato dopo la conferma", riapri(QStringLiteral(".ripristino-pendente"), rovinato), "non riuscito");
    r.controlla("Non si riprova", nome(BackupSqlite::applicaRipristino(database)), "nessuno");
    r.controlla("Interrotto a metà", riapri(QStringLiteral(".ripristino-in-corso"), leggi(copia)), "non riuscito");
    r.controlla("Non si riprova", nome(BackupSqlite::applicaRipristino(database)), "nessuno");
    r.controlla("Esportazione interrotta", riapri(QStringLiteral(".esportazione"), leggi(copia)), "nessuno");
    r.controlla("Dati in uso", contenuto(database), datiUno);
    r.controlla("Nessun file di lavoro rimasto", soloDatabase(), "bloom.db");

    return r.concludi();
}

} // namespace bloom
