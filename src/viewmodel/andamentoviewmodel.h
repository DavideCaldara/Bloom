#pragma once

#include "dominio/data.h"
#include "viewmodel/modelloabitudini.h"
#include "viewmodel/modellogiorni.h"

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include <functional>

namespace bloom {

class Orologio;
class ServizioAndamento;
class ServizioSegni;

// Andamento: mosaico del mese, costanza, calendario di un'abitudine e correzione
// dei giorni passati. Mosaico e calendario mostrano lo stesso mese.
class AndamentoViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(QString frase READ frase NOTIFY cambiato)
    Q_PROPERTY(QString mese READ mese NOTIFY cambiato)
    Q_PROPERTY(int settimane READ settimane NOTIFY cambiato)
    Q_PROPERTY(bool haPrecedente READ haPrecedente NOTIFY cambiato)
    Q_PROPERTY(bool haSuccessivo READ haSuccessivo NOTIFY cambiato)
    Q_PROPERTY(bloom::ModelloGiorni *mosaico READ mosaico CONSTANT)

    // Abitudini fra cui scegliere, con quelle archiviate in fondo.
    Q_PROPERTY(bloom::ModelloAbitudini *abitudini READ abitudini CONSTANT)
    // Quella scelta, con i suoi giorni e il totale del mese.
    Q_PROPERTY(QString nomeAbitudine READ nomeAbitudine NOTIFY cambiato)
    // Nome del catalogo, vuoto se non scelto.
    Q_PROPERTY(QString coloreAbitudine READ coloreAbitudine NOTIFY cambiato)
    Q_PROPERTY(bool daEvitare READ daEvitare NOTIFY cambiato)
    Q_PROPERTY(QString descrizioneMinimo READ descrizioneMinimo NOTIFY cambiato)
    Q_PROPERTY(QString totale READ totale NOTIFY cambiato)
    Q_PROPERTY(bloom::ModelloGiorni *calendario READ calendario CONSTANT)

    // Il giorno aperto dal mosaico, con le abitudini che erano attive.
    Q_PROPERTY(QString titoloGiorno READ titoloGiorno NOTIFY cambiato)
    Q_PROPERTY(bloom::ModelloAbitudini *delGiorno READ delGiorno CONSTANT)

    // Messaggio dell'ultimo errore del database, vuoto se non c'è.
    Q_PROPERTY(QString errore READ errore NOTIFY cambiato)

public:
    AndamentoViewModel(ServizioAndamento &servizio, ServizioSegni &segni, const Orologio &orologio,
                       QObject *parent = nullptr);

    QString frase() const { return m_frase; }
    QString mese() const;
    int settimane() const { return m_mosaico.settimane(); }
    bool haPrecedente() const { return m_mese > m_primoMese; }
    bool haSuccessivo() const { return m_mese < m_ultimoMese; }
    ModelloGiorni *mosaico() { return &m_mosaico; }
    ModelloAbitudini *abitudini() { return &m_abitudini; }
    QString nomeAbitudine() const { return m_nomeAbitudine; }
    QString coloreAbitudine() const { return m_coloreAbitudine; }
    bool daEvitare() const { return m_daEvitare; }
    QString descrizioneMinimo() const { return m_descrizioneMinimo; }
    QString totale() const { return m_totale; }
    ModelloGiorni *calendario() { return &m_calendario; }
    QString titoloGiorno() const;
    ModelloAbitudini *delGiorno() { return &m_delGiorno; }
    QString errore() const { return m_errore; }

    Q_INVOKABLE void vaiAlPrecedente();
    Q_INVOKABLE void vaiAlSuccessivo();

    Q_INVOKABLE void apriGiorno(const QString &giorno);
    // Agiscono sul giorno aperto, come in Oggi.
    Q_INVOKABLE void tocca(qint64 id);
    Q_INVOKABLE void imposta(qint64 id, bloom::ModelloAbitudini::Stato stato);

    Q_INVOKABLE void scegliAbitudine(qint64 id);
    // Data estesa e stato dell'abitudine scelta in un giorno del mese mostrato.
    Q_INVOKABLE QString titoloDi(const QString &giorno) const;
    Q_INVOKABLE bloom::ModelloAbitudini::Stato statoDi(const QString &giorno) const;
    Q_INVOKABLE void impostaScelta(const QString &giorno, bloom::ModelloAbitudini::Stato stato);

public slots:
    void aggiorna();

signals:
    void cambiato();
    // Un segno è stato corretto da qui.
    void segniCambiati();

private:
    // Esegue l'azione e rilegge tutto; vero se non ci sono stati errori.
    bool esegui(const std::function<void()> &azione);
    void correggi(const std::function<void()> &azione);
    void leggi();
    void leggiMese();
    void leggiCalendario();
    void leggiGiorno();

    ServizioAndamento &m_servizio;
    ServizioSegni &m_segni;
    const Orologio &m_orologio;

    // I mesi sono indicati dal loro primo giorno.
    Data m_mese;
    Data m_primoMese;
    Data m_ultimoMese;
    QString m_frase;
    ModelloGiorni m_mosaico;

    ModelloAbitudini m_abitudini;
    qint64 m_scelta = 0;
    QString m_nomeAbitudine;
    QString m_coloreAbitudine;
    bool m_daEvitare = false;
    QString m_descrizioneMinimo;
    QString m_totale;
    ModelloGiorni m_calendario;

    Data m_giorno;
    ModelloAbitudini m_delGiorno;
    QString m_errore;
};

} // namespace bloom
