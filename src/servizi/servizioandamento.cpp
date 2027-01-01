#include "servizi/servizioandamento.h"

#include <algorithm>

namespace bloom {

namespace {

bool contiene(const std::vector<Data> &giorni, const Data &giorno)
{
    return std::ranges::find(giorni, giorno) != giorni.end();
}

} // namespace

std::optional<Data> ServizioAndamento::primoUtilizzo()
{
    std::optional<Data> primo = m_archivio.segni().primaData();
    const auto considera = [&primo](const std::optional<Data> &data) {
        if (data && (!primo || *data < *primo))
            primo = data;
    };
    considera(m_archivio.diario().primaData());
    for (const Abitudine &abitudine : m_archivio.abitudini().tutte())
        considera(abitudine.creataIl);
    return primo;
}

Costanza ServizioAndamento::costanza()
{
    const Data oggi = m_orologio.oggi();
    Costanza risultato;
    risultato.totale = totaleCostanza(primoUtilizzo(), oggi);
    if (risultato.totale == 0)
        return risultato;
    const Data inizio = oggi.piuGiorni(1 - risultato.totale);
    std::vector<Data> giorni = m_archivio.diario().giorniConPagina(inizio, oggi);
    for (const Segno &segno : m_archivio.segni().traDate(inizio, oggi))
        if (!contiene(giorni, segno.data))
            giorni.push_back(segno.data);
    risultato.giorniDiCura = static_cast<int>(giorni.size());
    return risultato;
}

std::vector<GiornoMosaico> ServizioAndamento::mosaico(const Data &mese)
{
    const Data inizio = inizioMese(mese);
    const Data fine = meseSuccessivo(mese).piuGiorni(-1);
    const Data oggi = m_orologio.oggi();
    const std::optional<Data> primo = primoUtilizzo();
    const std::vector<Abitudine> abitudini = m_archivio.abitudini().tutte();
    const std::vector<Segno> segni = m_archivio.segni().traDate(inizio, fine);
    const std::vector<Data> pagine = m_archivio.diario().giorniConPagina(inizio, fine);

    std::vector<GiornoMosaico> giorni;
    for (Data giorno = inizio; giorno <= fine; giorno = giorno.piuGiorni(1)) {
        GiornoMosaico voce;
        voce.data = giorno;
        if (giorno > oggi)
            voce.periodo = Periodo::Futuro;
        else if (!primo || giorno < *primo)
            voce.periodo = Periodo::FuoriStorico;
        else
            voce.colore = riepilogo(giorno, abitudini, segni, contiene(pagine, giorno)).colore();
        giorni.push_back(voce);
    }
    return giorni;
}

std::optional<CalendarioAbitudine> ServizioAndamento::calendario(Id abitudineId, const Data &mese)
{
    const std::optional<Abitudine> abitudine = m_archivio.abitudini().perId(abitudineId);
    if (!abitudine)
        return std::nullopt;
    const Data inizio = inizioMese(mese);
    const Data fine = meseSuccessivo(mese).piuGiorni(-1);
    const Data oggi = m_orologio.oggi();
    std::vector<Segno> segni = m_archivio.segni().traDate(inizio, fine);
    std::erase_if(segni, [abitudineId](const Segno &s) { return s.abitudineId != abitudineId; });

    CalendarioAbitudine risultato;
    risultato.abitudine = *abitudine;
    for (Data giorno = inizio; giorno <= fine; giorno = giorno.piuGiorni(1)) {
        GiornoAbitudine voce;
        voce.data = giorno;
        if (giorno > oggi) {
            voce.periodo = Periodo::Futuro;
        } else {
            if (!abitudine->attivaIl(giorno))
                voce.periodo = Periodo::FuoriStorico;
            if (const auto segno = std::ranges::find(segni, giorno, &Segno::data); segno != segni.end()) {
                voce.stato = segno->stato;
                ++risultato.totale;
                risultato.minimi += segno->stato == StatoSegno::Minimo ? 1 : 0;
            }
        }
        risultato.giorni.push_back(voce);
    }
    return risultato;
}

std::vector<Abitudine> ServizioAndamento::abitudini()
{
    std::vector<Abitudine> abitudini = m_archivio.abitudini().tutte();
    std::ranges::stable_partition(abitudini, [](const Abitudine &a) { return !a.archiviata(); });
    return abitudini;
}

} // namespace bloom
