#pragma once

#include "dominio/diario.h"

#include <QObject>
#include <QString>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace bloom {

class ServizioDiario;

// Una pagina di diario aperta: si salva da sola dopo una breve pausa nella scrittura.
// Se il salvataggio non riesce il testo resta qui, in attesa del tentativo successivo.
class PaginaDiarioViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(QString data READ data NOTIFY cambiata)
    Q_PROPERTY(UmoreScelto umore READ umore NOTIFY cambiata)
    // Testo da mostrare quando arriva caricata(); poi è il campo a comunicarlo con scrivi().
    Q_PROPERTY(QString testo READ testo NOTIFY caricata)
    // Falso finché la pagina non è stata letta: scriverci sopra potrebbe cancellarla.
    Q_PROPERTY(bool leggibile READ leggibile NOTIFY cambiata)
    // La pagina ha un contenuto e non ci sono modifiche in sospeso.
    Q_PROPERTY(bool salvata READ salvata NOTIFY cambiata)
    Q_PROPERTY(QString errore READ errore NOTIFY cambiata)

public:
    enum UmoreScelto { Nessuno, Pesante, CosiCosi, Serena };
    Q_ENUM(UmoreScelto)

    explicit PaginaDiarioViewModel(ServizioDiario &servizio, QObject *parent = nullptr);

    QString data() const;
    UmoreScelto umore() const { return umoreScelto(m_pagina.umore); }
    QString testo() const { return QString::fromStdString(m_pagina.testo); }
    bool leggibile() const { return m_leggibile; }
    bool salvata() const { return m_leggibile && !m_daSalvare && m_pagina.valida(); }
    QString errore() const { return m_errore; }
    const Data &giorno() const { return m_pagina.data; }

    // Apre la pagina di un giorno dopo aver salvato quella attuale. Falso, lasciando
    // tutto com'è, se una delle due cose non riesce.
    bool apri(const Data &giorno);

    static UmoreScelto umoreScelto(std::optional<Umore> umore);
    Q_INVOKABLE QString nomeUmore(bloom::PaginaDiarioViewModel::UmoreScelto umore) const;

    Q_INVOKABLE void scrivi(const QString &testo);
    // Sceglie l'umore, o lo toglie se era già quello.
    Q_INVOKABLE void toccaUmore(bloom::PaginaDiarioViewModel::UmoreScelto umore);
    // Salva subito le modifiche in sospeso; vero se non ne restano.
    Q_INVOKABLE bool salva();

signals:
    void cambiata();
    // È stata aperta una pagina: il campo di testo va riempito da capo.
    void caricata();
    // Il contenuto del database è cambiato.
    void scritta();

private:
    ServizioDiario &m_servizio;
    PaginaDiario m_pagina;
    bool m_leggibile = false;
    bool m_daSalvare = false;
    QString m_errore;
    QTimer m_pausa;
};

} // namespace bloom
