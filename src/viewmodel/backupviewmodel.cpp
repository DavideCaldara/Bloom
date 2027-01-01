#include "viewmodel/backupviewmodel.h"

#include "servizi/serviziobackup.h"
#include "viewmodel/diarioviewmodel.h"
#include "viewmodel/formatodata.h"

#include <QDir>
#include <QStandardPaths>

#include <string>

namespace bloom {

namespace {

// Gli indirizzi «content://» di Android restano com'erano.
std::string indirizzo(const QUrl &file)
{
    return (file.isLocalFile() ? file.toLocalFile() : file.toString(QUrl::FullyEncoded)).toStdString();
}

} // namespace

BackupViewModel::BackupViewModel(ServizioBackup &servizio, DiarioViewModel &diario, Avvio avvio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
    , m_diario(diario)
    , m_avvio(avvio)
{
}

QString BackupViewModel::titoloEsito() const
{
    switch (m_avvio) {
    case Avvio::SenzaRipristino: return {};
    case Avvio::Ripristinato: return tr("Backup ripristinato.");
    case Avvio::NonRipristinato: break;
    }
    return tr("Non è stato possibile ripristinare il backup.");
}

QString BackupViewModel::testoEsito() const
{
    return m_avvio == Avvio::NonRipristinato ? tr("I tuoi dati di prima sono ancora qui.") : QString();
}

bool BackupViewModel::inizia()
{
    if (m_diario.salvaTutto()) {
        mostra({});
        return true;
    }
    mostra(tr("L'ultima pagina di diario non è ancora salvata. Riprova dalla sezione Diario, poi torna qui."));
    return false;
}

void BackupViewModel::togliMessaggio()
{
    mostra({});
}

QUrl BackupViewModel::fileProposto() const
{
    const QDir documenti(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    return QUrl::fromLocalFile(documenti.filePath(QString::fromStdString(m_servizio.nomeFile())));
}

void BackupViewModel::esporta(const QUrl &file)
{
    if (!inizia())
        return;
    try {
        m_servizio.esporta(indirizzo(file));
        mostra(tr("Backup salvato."));
    } catch (const ErroreBackup &) {
        mostra(tr("Non è stato possibile salvare il backup. I tuoi dati sono ancora qui: puoi riprovare."));
    }
}

bool BackupViewModel::controlla(const QUrl &file)
{
    if (!inizia())
        return false;
    try {
        const ContenutoBackup contenuto = m_servizio.controlla(indirizzo(file));
        QString inizio;
        if (contenuto.vuoto)
            inizio = tr("Questo backup è vuoto.");
        else if (contenuto.ultimoGiorno)
            inizio = tr("Arriva fino a %1.").arg(dataEstesa(*contenuto.ultimoGiorno, true));
        else
            inizio = tr("Non contiene ancora giorni segnati né pagine di diario.");
        m_descrizione = tr("%1 Prenderà il posto di tutto quello che c'è ora in Bloom, diario compreso. "
                           "Se vuoi tenere i dati attuali, esportali prima.").arg(inizio);
        emit cambiato();
        return true;
    } catch (const ErroreBackup &errore) {
        mostra(spiega(errore));
        return false;
    }
}

void BackupViewModel::conferma()
{
    if (!inizia())
        return;
    try {
        m_servizio.conferma();
        m_pronto = true;
        emit cambiato();
    } catch (const ErroreBackup &errore) {
        mostra(spiega(errore));
    }
}

void BackupViewModel::annulla()
{
    m_servizio.annulla();
}

void BackupViewModel::mostra(const QString &messaggio)
{
    if (m_messaggio == messaggio)
        return;
    m_messaggio = messaggio;
    emit cambiato();
}

QString BackupViewModel::spiega(const ErroreBackup &errore)
{
    switch (errore.motivo()) {
    case ErroreBackup::Motivo::NonValido:
        return tr("Questo file non è un backup di Bloom, oppure è danneggiato. I tuoi dati non sono cambiati.");
    case ErroreBackup::Motivo::TroppoRecente:
        return tr("Questo backup viene da una versione più recente di Bloom. Aggiorna l'app e riprova.");
    case ErroreBackup::Motivo::NonLeggibile:
    case ErroreBackup::Motivo::NonScritto:
        break;
    }
    return tr("Non è stato possibile leggere il file. I tuoi dati non sono cambiati.");
}

} // namespace bloom
