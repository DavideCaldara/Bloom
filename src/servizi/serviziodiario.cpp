#include "servizi/serviziodiario.h"

namespace bloom {

PaginaDiario ServizioDiario::pagina(const Data &giorno)
{
    if (std::optional<PaginaDiario> pagina = m_archivio.diario().delGiorno(giorno))
        return *pagina;
    PaginaDiario vuota;
    vuota.data = giorno;
    return vuota;
}

std::vector<PaginaDiario> ServizioDiario::passate()
{
    std::vector<PaginaDiario> pagine = m_archivio.diario().primaDi(m_orologio.oggi());
    std::erase_if(pagine, [](const PaginaDiario &pagina) { return !pagina.valida(); });
    return pagine;
}

bool ServizioDiario::salva(const Data &giorno, std::optional<Umore> umore, const std::string &testo)
{
    if (giorno > m_orologio.oggi())
        return false;
    const PaginaDiario pagina{giorno, umore, testo, m_orologio.adesso().iso()};
    if (pagina.valida())
        m_archivio.diario().salva(pagina);
    else
        m_archivio.diario().rimuovi(giorno);
    return true;
}

} // namespace bloom
