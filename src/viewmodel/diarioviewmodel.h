#pragma once

#include "viewmodel/modellopagine.h"
#include "viewmodel/paginadiarioviewmodel.h"

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace bloom {

class Orologio;
class ServizioDiario;

// Diario: la pagina di oggi, l'elenco di quelle passate e quella passata aperta.
class DiarioViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(bloom::PaginaDiarioViewModel *oggi READ oggi CONSTANT)
    Q_PROPERTY(bloom::PaginaDiarioViewModel *passata READ passata CONSTANT)
    Q_PROPERTY(bloom::ModelloPagine *passate READ passate CONSTANT)
    // Perché l'elenco non è stato letto, vuoto se non ci sono errori.
    Q_PROPERTY(QString errore READ errore NOTIFY erroreCambiato)

public:
    DiarioViewModel(ServizioDiario &servizio, const Orologio &orologio, QObject *parent = nullptr);

    PaginaDiarioViewModel *oggi() { return &m_oggi; }
    PaginaDiarioViewModel *passata() { return &m_passata; }
    ModelloPagine *passate() { return &m_passate; }
    QString errore() const { return m_errore; }

    // Vero se la pagina è stata aperta.
    Q_INVOKABLE bool apriPassata(const QString &giorno);
    // Vero se non restano modifiche in sospeso.
    Q_INVOKABLE bool salvaTutto();

public slots:
    // Salva la pagina di oggi e, se intanto è cominciata un'altra giornata, apre quella nuova.
    // Si chiama solo entrando o tornando nel diario: chi sta scrivendo resta sulla sua pagina.
    void aggiornaGiorno();
    // In secondo piano Android può chiudere l'app senza altri avvisi: si salva prima di uscire da qui.
    void statoAppCambiato(Qt::ApplicationState stato);

signals:
    void erroreCambiato();
    // È stata salvata o tolta una pagina, di oggi o passata.
    void pagineCambiate();

private:
    void leggiPassate();

    ServizioDiario &m_servizio;
    const Orologio &m_orologio;
    PaginaDiarioViewModel m_oggi;
    PaginaDiarioViewModel m_passata;
    ModelloPagine m_passate;
    QString m_errore;
};

} // namespace bloom
