#include "viewmodel/oggiviewmodel.h"

#include "dominio/orologio.h"
#include "servizi/serviziosegni.h"
#include "viewmodel/formatodata.h"

#include <chrono>
#include <exception>
#include <utility>

namespace bloom {

OggiViewModel::OggiViewModel(ServizioSegni &servizio, const Orologio &orologio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
    , m_orologio(orologio)
{
    connect(&m_timer, &QTimer::timeout, this, &OggiViewModel::controllaOrologio);
    m_timer.start(std::chrono::seconds(30));
    aggiorna();
}

QString OggiViewModel::saluto() const
{
    switch (m_momento) {
    case MomentoGiorno::Mattina: return tr("Buongiorno");
    case MomentoGiorno::Pomeriggio: return tr("Buon pomeriggio");
    case MomentoGiorno::Sera: break;
    }
    return tr("Buonasera");
}

QString OggiViewModel::data() const
{
    return dataEstesa(m_giorno);
}

QString OggiViewModel::frase() const
{
    switch (m_giornata) {
    case Giornata::SenzaAbitudini: return tr("Ciao, sono Bloom. Cominciamo con calma.");
    case Giornata::NessunSegno: return tr("Sono qui, senza fretta.");
    case Giornata::QualcheSegno: return tr("Un po' di cura c'è già.");
    case Giornata::TuttoSegnato: break;
    }
    return tr("Che bella giornata di cura.");
}

// Il segno va al giorno mostrato, anche se nel frattempo è cominciata la giornata nuova.
void OggiViewModel::tocca(qint64 id)
{
    esegui([&] { m_servizio.tocca(id, m_giorno); });
}

void OggiViewModel::imposta(qint64 id, ModelloAbitudini::Stato stato)
{
    esegui([&] { m_servizio.imposta(id, m_giorno, ModelloAbitudini::segno(stato)); });
}

void OggiViewModel::aggiorna()
{
    esegui([] {});
}

void OggiViewModel::controllaOrologio()
{
    if (m_orologio.oggi() != m_giorno || momentoDelGiorno(m_orologio.ora()) != m_momento)
        aggiorna();
}

void OggiViewModel::esegui(const std::function<void()> &azione)
{
    m_errore.clear();
    try {
        azione();
        const Data oggi = m_orologio.oggi();
        std::vector<ModelloAbitudini::Riga> righe;
        int segnate = 0;
        for (const AbitudineDelGiorno &a : m_servizio.delGiorno(oggi)) {
            segnate += a.stato ? 1 : 0;
            righe.push_back(ModelloAbitudini::rigaDelGiorno(a));
        }
        m_giorno = oggi;
        m_momento = momentoDelGiorno(m_orologio.ora());
        m_giornata = giornata(static_cast<int>(righe.size()), segnate);
        m_abitudini.imposta(std::move(righe));
    } catch (const std::exception &errore) {
        m_errore = tr("Qualcosa non ha funzionato: %1").arg(QString::fromUtf8(errore.what()));
    }
    emit cambiato();
}

} // namespace bloom
