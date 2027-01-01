#include "dati/archiviosqlite.h"
#include "dati/backupsqlite.h"
#include "dati/orologiosistema.h"
#include "dati/provabackup.h"
#include "servizi/servizioabitudini.h"
#include "servizi/servizioandamento.h"
#include "servizi/serviziobackup.h"
#include "servizi/serviziobloom.h"
#include "servizi/serviziodiario.h"
#include "servizi/servizioprovacalcoli.h"
#include "servizi/serviziosegni.h"
#include "viewmodel/abitudiniviewmodel.h"
#include "viewmodel/andamentoviewmodel.h"
#include "viewmodel/backupviewmodel.h"
#include "viewmodel/bloomviewmodel.h"
#include "viewmodel/diarioviewmodel.h"
#include "viewmodel/oggiviewmodel.h"
#include "viewmodel/preferenzeviewmodel.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QStandardPaths>
#include <QtDebug>

#include <cstdio>
#include <exception>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

#ifdef Q_OS_ANDROID
#include <QtCore/qnativeinterface.h>
#endif

using namespace bloom;

namespace {

void scrivi(const std::string &testo, FILE *uscita)
{
    std::fwrite(testo.data(), 1, testo.size(), uscita);
    std::fflush(uscita);
}

// «--prova-calcoli» (sviluppo): non apre il database dell'app.
int provaCalcoli()
{
    try {
        ServizioProvaCalcoli prova([]() -> std::unique_ptr<Archivio> {
            return ArchivioSqlite::apri(ArchivioSqlite::inMemoria);
        });
        const ServizioProvaCalcoli::Esito esito = prova.esegui();
        scrivi(esito.resoconto, stdout);
        return esito.riuscita ? 0 : 1;
    } catch (const std::exception &errore) {
        scrivi(std::string("Prova interrotta: ") + errore.what() + "\n", stderr);
        return 1;
    }
}

// «--prova-backup» (sviluppo): lavora in una cartella temporanea.
int provaBackupDaRigaDiComando()
{
    try {
        const EsitoProvaBackup esito = provaBackup();
        scrivi(esito.resoconto, stdout);
        return esito.riuscita ? 0 : 1;
    } catch (const std::exception &errore) {
        scrivi(std::string("Prova interrotta: ") + errore.what() + "\n", stderr);
        return 1;
    }
}

BackupViewModel::Avvio avvioDopo(EsitoRipristino esito)
{
    switch (esito) {
    case EsitoRipristino::Nessuno: break;
    case EsitoRipristino::Riuscito: return BackupViewModel::Avvio::Ripristinato;
    case EsitoRipristino::NonRiuscito: return BackupViewModel::Avvio::NonRipristinato;
    }
    return BackupViewModel::Avvio::SenzaRipristino;
}

// Toglie la schermata di avvio dopo il primo fotogramma, per non mostrare uno schermo vuoto.
void nascondiSplashAndroid(const QQmlApplicationEngine &motore)
{
#ifdef Q_OS_ANDROID
    if (const QList<QObject *> oggetti = motore.rootObjects(); !oggetti.isEmpty()) {
        if (auto *finestra = qobject_cast<QQuickWindow *>(oggetti.constFirst())) {
            QObject::connect(
                finestra, &QQuickWindow::frameSwapped, finestra,
                [] { QNativeInterface::QAndroidApplication::hideSplashScreen(250); },
                static_cast<Qt::ConnectionType>(Qt::QueuedConnection | Qt::SingleShotConnection));
            return;
        }
    }
    QNativeInterface::QAndroidApplication::hideSplashScreen(250);
#else
    Q_UNUSED(motore)
#endif
}

} // namespace

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Bloom"));
    QGuiApplication::setApplicationVersion(QStringLiteral(BLOOM_VERSIONE));

    const QStringList argomenti = QCoreApplication::arguments();
    if (argomenti.contains(QStringLiteral("--prova-calcoli")))
        return provaCalcoli();
    if (argomenti.contains(QStringLiteral("--prova-backup")))
        return provaBackupDaRigaDiComando();

    // «--database <file>» (sviluppo): usa un altro file al posto di quello dell'app.
    QString percorsoDatabase;
    if (const qsizetype indice = argomenti.indexOf(QStringLiteral("--database")); indice >= 0) {
        if (indice + 1 >= argomenti.size()) {
            scrivi("Manca il file dopo --database.\n", stderr);
            return 1;
        }
        percorsoDatabase = argomenti.at(indice + 1);
    } else {
        // Cartella privata dell'app: su Android non è accessibile alle altre app.
        const QString cartella = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(cartella);
        percorsoDatabase = QDir(cartella).filePath(QStringLiteral("bloom.db"));
    }

    QLocale::setDefault(QLocale(QLocale::Italian, QLocale::Italy));
    QQuickStyle::setStyle(QStringLiteral("Material"));
    PreferenzeViewModel preferenze(percorsoDatabase);
    // «--tema chiaro|scuro» (sviluppo): forza un tema per questa esecuzione, senza salvarlo.
    if (const qsizetype indice = argomenti.indexOf(QStringLiteral("--tema")); indice >= 0) {
        const QString tema = argomenti.value(indice + 1);
        if (tema != QStringLiteral("chiaro") && tema != QStringLiteral("scuro")) {
            scrivi("Dopo --tema serve chiaro o scuro.\n", stderr);
            return 1;
        }
        preferenze.applicaPerProva(tema == QStringLiteral("scuro") ? PreferenzeViewModel::Scuro
                                                                   : PreferenzeViewModel::Chiaro);
    }

    if (QFontDatabase::addApplicationFont(QStringLiteral(":/qt/qml/Bloom/font/Nunito.ttf")) < 0)
        qWarning() << "Font Nunito non caricato: si usa quello di sistema.";

    // «--adesso AAAA-MM-GGThh:mm» (sviluppo): fa partire l'orologio da un altro istante.
    OrologioDiSistema orologio;
    if (const qsizetype indice = argomenti.indexOf(QStringLiteral("--adesso")); indice >= 0) {
        const QDateTime partenza = QDateTime::fromString(argomenti.value(indice + 1), Qt::ISODate);
        if (!partenza.isValid()) {
            scrivi("Dopo --adesso serve un istante come 2027-01-31T22:30.\n", stderr);
            return 1;
        }
        orologio = OrologioDiSistema(partenza);
    }

    // «--simula-giorni N» (sviluppo): riempie un database nuovo con N giorni di cura inventati.
    std::optional<int> giorniDaSimulare;
    if (const qsizetype indice = argomenti.indexOf(QStringLiteral("--simula-giorni")); indice >= 0) {
        bool valido = false;
        giorniDaSimulare = argomenti.value(indice + 1).toInt(&valido);
        if (!valido || *giorniDaSimulare < 0 || *giorniDaSimulare > 3650) {
            scrivi("Dopo --simula-giorni serve un numero da 0 a 3650.\n", stderr);
            return 1;
        }
    }

    // L'ordine delle dichiarazioni fa distruggere il motore QML per primo.
    std::unique_ptr<ArchivioSqlite> archivio;
    EsitoRipristino ripristino = EsitoRipristino::Nessuno;
    try {
        // I dati veri non si toccano: servono --database e un file che non esiste ancora.
        if (giorniDaSimulare && (!argomenti.contains(QStringLiteral("--database")) || QFile::exists(percorsoDatabase)))
            throw std::runtime_error("--simula-giorni richiede --database con un file che non esiste ancora.");
        ripristino = BackupSqlite::applicaRipristino(percorsoDatabase);
        archivio = ArchivioSqlite::apri(percorsoDatabase);
        if (giorniDaSimulare)
            simulaGiorniDiCura(*archivio, orologio.oggi(), *giorniDaSimulare);
    } catch (const std::exception &errore) {
        // Senza database l'app non può funzionare: mostra solo il motivo.
        const QString messaggio = QString::fromUtf8(errore.what());
        qCritical().noquote() << "Database non aperto:" << messaggio;
        QQmlApplicationEngine motore;
        motore.setInitialProperties({{QStringLiteral("messaggio"), messaggio}});
        motore.loadFromModule("Bloom", "FinestraErrore");
        nascondiSplashAndroid(motore);
        return motore.rootObjects().isEmpty() ? 1 : QGuiApplication::exec();
    }

    ServizioAbitudini servizioAbitudini(*archivio, orologio);
    ServizioSegni servizioSegni(*archivio, orologio);
    ServizioDiario servizioDiario(*archivio, orologio);
    ServizioAndamento servizioAndamento(*archivio, orologio);
    ServizioBloom servizioBloom(*archivio, orologio);
    BackupSqlite archivioBackup(percorsoDatabase);
    ServizioBackup servizioBackup(archivioBackup, orologio);
    AbitudiniViewModel abitudini(servizioAbitudini);
    OggiViewModel oggi(servizioSegni, orologio);
    DiarioViewModel diario(servizioDiario, orologio);
    AndamentoViewModel andamento(servizioAndamento, servizioSegni, orologio);
    BloomViewModel piantina(servizioBloom);
    BackupViewModel backup(servizioBackup, diario, avvioDopo(ripristino));
    QObject::connect(&abitudini, &AbitudiniViewModel::abitudiniCambiate, &oggi, &OggiViewModel::aggiorna);
    // Oggi avvisa per segni, abitudini e cambio di giornata; il diario per le sue pagine.
    QObject::connect(&oggi, &OggiViewModel::cambiato, &andamento, &AndamentoViewModel::aggiorna);
    QObject::connect(&diario, &DiarioViewModel::pagineCambiate, &andamento, &AndamentoViewModel::aggiorna);
    QObject::connect(&oggi, &OggiViewModel::cambiato, &piantina, &BloomViewModel::aggiorna);
    QObject::connect(&diario, &DiarioViewModel::pagineCambiate, &piantina, &BloomViewModel::aggiorna);
    QObject::connect(&andamento, &AndamentoViewModel::segniCambiati, &oggi, &OggiViewModel::aggiorna);
    // Al ritorno in primo piano il giorno può essere cambiato.
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &oggi, &OggiViewModel::controllaOrologio);
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &diario, &DiarioViewModel::statoAppCambiato);

    QQmlApplicationEngine motore;
    QObject::connect(
        &motore, &QQmlApplicationEngine::objectCreationFailed,
        &app, [] { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    motore.setInitialProperties({
        {QStringLiteral("oggi"), QVariant::fromValue(&oggi)},
        {QStringLiteral("abitudini"), QVariant::fromValue(&abitudini)},
        {QStringLiteral("diario"), QVariant::fromValue(&diario)},
        {QStringLiteral("andamento"), QVariant::fromValue(&andamento)},
        {QStringLiteral("bloom"), QVariant::fromValue(&piantina)},
        {QStringLiteral("backup"), QVariant::fromValue(&backup)},
        {QStringLiteral("preferenze"), QVariant::fromValue(&preferenze)},
    });
    motore.loadFromModule("Bloom", "Main");
    nascondiSplashAndroid(motore);

    return QGuiApplication::exec();
}
