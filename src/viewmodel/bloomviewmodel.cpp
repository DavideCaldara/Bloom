#include "viewmodel/bloomviewmodel.h"

#include "servizi/serviziobloom.h"

#include <QtDebug>

#include <exception>

namespace bloom {

BloomViewModel::BloomViewModel(ServizioBloom &servizio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
{
    aggiorna();
}

QString BloomViewModel::nome() const
{
    switch (m_stadio) {
    case Stadio::Seme: return tr("Seme");
    case Stadio::Germoglio: return tr("Germoglio");
    case Stadio::PrimeFoglie: return tr("Prime foglie");
    case Stadio::FoglieNuove: return tr("Foglie nuove");
    case Stadio::Piantina: return tr("Piantina");
    case Stadio::InFiore: return tr("In fiore");
    case Stadio::PienaFioritura: break;
    }
    return tr("In piena fioritura");
}

QString BloomViewModel::frase() const
{
    if (!m_conFrase)
        return {};
    if (m_visto == Stadio::InFiore)
        return tr("Guarda, è spuntato un fiore.");
    if (m_visto == Stadio::PienaFioritura)
        return tr("Guarda, sono tutta in fiore.");
    return tr("Guarda, sono cresciuta un po'.");
}

void BloomViewModel::mostraCrescita()
{
    if (!cresciuta())
        return;
    m_visto = m_stadio;
    m_conFrase = true;
    emit cambiato();
}

void BloomViewModel::togliFrase()
{
    if (!m_conFrase)
        return;
    m_conFrase = false;
    emit cambiato();
}

void BloomViewModel::aggiorna()
{
    try {
        m_stadio = m_servizio.stadio();
    } catch (const std::exception &errore) {
        // Il segno o la pagina sono già salvati: Bloom resta com'è e riprova al prossimo aggiornamento.
        qWarning().noquote() << "Passi di Bloom non aggiornati:" << errore.what();
        return;
    }
    if (!m_letto) {
        m_letto = true;
        m_visto = m_stadio;
    }
    emit cambiato();
}

} // namespace bloom
