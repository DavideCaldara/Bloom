#pragma once

#include "viewmodel/modelloabitudini.h"

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include <functional>
#include <string>

namespace bloom {

class ServizioAbitudini;

// Gestione delle abitudini: aggiungere, modificare, riordinare, archiviare e ripristinare.
class AbitudiniViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(bloom::ModelloAbitudini *inUso READ inUso CONSTANT)
    Q_PROPERTY(bloom::ModelloAbitudini *archiviate READ archiviate CONSTANT)
    // Perché l'ultima azione non è riuscita, vuoto se è riuscita.
    Q_PROPERTY(QString errore READ errore NOTIFY erroreCambiato)

public:
    explicit AbitudiniViewModel(ServizioAbitudini &servizio, QObject *parent = nullptr);

    ModelloAbitudini *inUso() { return &m_inUso; }
    ModelloAbitudini *archiviate() { return &m_archiviate; }
    QString errore() const { return m_errore; }

    // Restituiscono vero se l'azione è riuscita.
    Q_INVOKABLE bool aggiungi(const QString &nome, bool daEvitare, const QString &descrizioneMinimo,
                              const QString &colore, const QString &icona);
    Q_INVOKABLE bool modifica(qint64 id, const QString &nome, const QString &descrizioneMinimo,
                              const QString &colore, const QString &icona);
    Q_INVOKABLE bool sposta(qint64 id, int verso);
    Q_INVOKABLE bool archivia(qint64 id);
    Q_INVOKABLE bool ripristina(qint64 id);
    Q_INVOKABLE void azzeraErrore();

signals:
    void erroreCambiato();
    void abitudiniCambiate();

private:
    // Esegue l'azione, che restituisce un messaggio se non è riuscita, e rilegge gli elenchi.
    bool esegui(const std::function<std::string()> &azione);
    void impostaErrore(const QString &errore);

    ServizioAbitudini &m_servizio;
    ModelloAbitudini m_inUso;
    ModelloAbitudini m_archiviate;
    QString m_errore;
};

} // namespace bloom
