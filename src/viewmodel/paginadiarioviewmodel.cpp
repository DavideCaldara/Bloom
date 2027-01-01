#include "viewmodel/paginadiarioviewmodel.h"

#include "servizi/serviziodiario.h"
#include "viewmodel/formatodata.h"

#include <chrono>
#include <exception>
#include <string>

namespace bloom {

using namespace std::chrono_literals;

PaginaDiarioViewModel::PaginaDiarioViewModel(ServizioDiario &servizio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
{
    m_pausa.setSingleShot(true);
    m_pausa.setInterval(1500ms);
    connect(&m_pausa, &QTimer::timeout, this, &PaginaDiarioViewModel::salva);
}

QString PaginaDiarioViewModel::data() const
{
    return dataEstesa(m_pagina.data, true);
}

bool PaginaDiarioViewModel::apri(const Data &giorno)
{
    if (!salva())
        return false;
    try {
        m_pagina = m_servizio.pagina(giorno);
    } catch (const std::exception &errore) {
        m_errore = tr("Non è stato possibile aprire la pagina: %1").arg(QString::fromUtf8(errore.what()));
        emit cambiata();
        return false;
    }
    m_leggibile = true;
    m_errore.clear();
    emit caricata();
    emit cambiata();
    return true;
}

PaginaDiarioViewModel::UmoreScelto PaginaDiarioViewModel::umoreScelto(std::optional<Umore> umore)
{
    if (!umore)
        return Nessuno;
    switch (*umore) {
    case Umore::Pesante: return Pesante;
    case Umore::CosiCosi: return CosiCosi;
    case Umore::Serena: break;
    }
    return Serena;
}

QString PaginaDiarioViewModel::nomeUmore(UmoreScelto umore) const
{
    switch (umore) {
    case Pesante: return tr("Pesante");
    case CosiCosi: return tr("Così così");
    case Serena: return tr("Sereno");
    case Nessuno: break;
    }
    return {};
}

void PaginaDiarioViewModel::scrivi(const QString &testo)
{
    std::string nuovo = testo.toStdString();
    if (!m_leggibile || nuovo == m_pagina.testo)
        return;
    m_pagina.testo = std::move(nuovo);
    m_daSalvare = true;
    m_pausa.start();
    emit cambiata();
}

void PaginaDiarioViewModel::toccaUmore(UmoreScelto umore)
{
    if (!m_leggibile)
        return;
    std::optional<Umore> scelto;
    switch (umore) {
    case Pesante: scelto = Umore::Pesante; break;
    case CosiCosi: scelto = Umore::CosiCosi; break;
    case Serena: scelto = Umore::Serena; break;
    case Nessuno: break;
    }
    if (scelto == m_pagina.umore)
        scelto.reset();
    m_pagina.umore = scelto;
    m_daSalvare = true;
    salva();
}

bool PaginaDiarioViewModel::salva()
{
    m_pausa.stop();
    if (!m_daSalvare)
        return true;
    try {
        m_daSalvare = !m_servizio.salva(m_pagina.data, m_pagina.umore, m_pagina.testo);
    } catch (const std::exception &) {
        // Resta da salvare: si riprova alla prossima modifica, uscendo o col pulsante.
    }
    m_errore = m_daSalvare ? tr("Non è stato possibile salvare. Il testo è ancora qui: puoi riprovare.") : QString();
    emit cambiata();
    if (!m_daSalvare)
        emit scritta();
    return !m_daSalvare;
}

} // namespace bloom
