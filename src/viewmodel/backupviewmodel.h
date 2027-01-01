#pragma once

#include <QObject>
#include <QString>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

namespace bloom {

class DiarioViewModel;
class ErroreBackup;
class ServizioBackup;

// Backup e ripristino dalle impostazioni, con l'esito dell'ultimo ripristino.
class BackupViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    // Esito dell'ultima operazione, vuoto se non c'è nulla da dire.
    Q_PROPERTY(QString messaggio READ messaggio NOTIFY cambiato)
    // Testo della conferma per il backup scelto.
    Q_PROPERTY(QString descrizione READ descrizione NOTIFY cambiato)
    // Il ripristino è confermato: manca solo la riapertura dell'app.
    Q_PROPERTY(bool pronto READ pronto NOTIFY cambiato)
    // Ripristino applicato, o non riuscito, all'avvio. Vuoti se non c'è stato.
    Q_PROPERTY(QString titoloEsito READ titoloEsito CONSTANT)
    Q_PROPERTY(QString testoEsito READ testoEsito CONSTANT)

public:
    enum class Avvio { SenzaRipristino, Ripristinato, NonRipristinato };

    BackupViewModel(ServizioBackup &servizio, DiarioViewModel &diario, Avvio avvio, QObject *parent = nullptr);

    QString messaggio() const { return m_messaggio; }
    QString descrizione() const { return m_descrizione; }
    bool pronto() const { return m_pronto; }
    QString titoloEsito() const;
    QString testoEsito() const;

    // Toglie il messaggio e salva il diario. Falso se il testo in sospeso non si salva:
    // il backup sarebbe incompleto.
    Q_INVOKABLE bool inizia();
    Q_INVOKABLE void togliMessaggio();
    // Nome del file e, sul PC, cartella dei documenti.
    Q_INVOKABLE QUrl fileProposto() const;
    Q_INVOKABLE void esporta(const QUrl &file);
    // Vero se il file è un backup valido, da confermare con conferma() o annulla().
    Q_INVOKABLE bool controlla(const QUrl &file);
    Q_INVOKABLE void conferma();
    Q_INVOKABLE void annulla();

signals:
    void cambiato();

private:
    void mostra(const QString &messaggio);
    static QString spiega(const ErroreBackup &errore);

    ServizioBackup &m_servizio;
    DiarioViewModel &m_diario;
    Avvio m_avvio;
    QString m_messaggio;
    QString m_descrizione;
    bool m_pronto = false;
};

} // namespace bloom
