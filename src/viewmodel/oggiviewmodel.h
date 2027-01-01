#pragma once

#include "dominio/accoglienza.h"
#include "dominio/data.h"
#include "viewmodel/modelloabitudini.h"

#include <QObject>
#include <QString>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

#include <functional>

namespace bloom {

class Orologio;
class ServizioSegni;

// Schermata Oggi: saluto, data, frase di Bloom e abitudini del giorno.
class OggiViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(QString saluto READ saluto NOTIFY cambiato)
    Q_PROPERTY(QString data READ data NOTIFY cambiato)
    Q_PROPERTY(QString frase READ frase NOTIFY cambiato)
    Q_PROPERTY(bool senzaAbitudini READ senzaAbitudini NOTIFY cambiato)
    Q_PROPERTY(bloom::ModelloAbitudini *abitudini READ abitudini CONSTANT)
    // Messaggio dell'ultimo errore del database, vuoto se non c'è.
    Q_PROPERTY(QString errore READ errore NOTIFY cambiato)

public:
    OggiViewModel(ServizioSegni &servizio, const Orologio &orologio, QObject *parent = nullptr);

    QString saluto() const;
    QString data() const;
    QString frase() const;
    bool senzaAbitudini() const { return m_giornata == Giornata::SenzaAbitudini; }
    ModelloAbitudini *abitudini() { return &m_abitudini; }
    QString errore() const { return m_errore; }

    Q_INVOKABLE void tocca(qint64 id);
    Q_INVOKABLE void imposta(qint64 id, bloom::ModelloAbitudini::Stato stato);

public slots:
    void aggiorna();
    // Aggiorna solo se è cambiato il giorno o il momento della giornata.
    void controllaOrologio();

signals:
    void cambiato();

private:
    void esegui(const std::function<void()> &azione);

    ServizioSegni &m_servizio;
    const Orologio &m_orologio;
    Data m_giorno;
    MomentoGiorno m_momento = MomentoGiorno::Mattina;
    Giornata m_giornata = Giornata::SenzaAbitudini;
    ModelloAbitudini m_abitudini;
    QString m_errore;
    QTimer m_timer;
};

} // namespace bloom
