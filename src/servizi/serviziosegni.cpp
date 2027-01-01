#include "servizi/serviziosegni.h"

#include <algorithm>

namespace bloom {

std::vector<AbitudineDelGiorno> ServizioSegni::delGiorno(const Data &giorno)
{
    const std::vector<Segno> segni = m_archivio.segni().delGiorno(giorno);
    std::vector<AbitudineDelGiorno> risultato;
    for (const Abitudine &abitudine : m_archivio.abitudini().tutte()) {
        if (!abitudine.attivaIl(giorno))
            continue;
        const auto segno = std::ranges::find(segni, abitudine.id, &Segno::abitudineId);
        risultato.push_back({abitudine, segno == segni.end() ? std::nullopt : std::optional(segno->stato)});
    }
    return risultato;
}

bool ServizioSegni::tocca(Id abitudineId, const Data &giorno)
{
    return imposta(abitudineId, giorno, dopoIlTocco(m_archivio.segni().stato(abitudineId, giorno)));
}

bool ServizioSegni::imposta(Id abitudineId, const Data &giorno, std::optional<StatoSegno> stato)
{
    if (giorno > m_orologio.oggi())
        return false;
    const std::optional<Abitudine> abitudine = m_archivio.abitudini().perId(abitudineId);
    if (!abitudine || !abitudine->attivaIl(giorno) || (stato && !abitudine->ammette(*stato)))
        return false;
    if (stato)
        m_archivio.segni().imposta({abitudineId, giorno, *stato});
    else
        m_archivio.segni().rimuovi(abitudineId, giorno);
    return true;
}

} // namespace bloom
