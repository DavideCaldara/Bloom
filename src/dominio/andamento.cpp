#include "dominio/andamento.h"

#include <algorithm>
#include <iterator>

namespace bloom {

// Il punteggio è mezziPunti / (2 * attive): le soglie di 1/3 e 2/3 si confrontano
// moltiplicando, perché con i decimali i casi esatti potrebbero sbagliare colore.
ColoreMosaico RiepilogoGiorno::colore() const
{
    if (!diCura())
        return ColoreMosaico::Neutro;
    if (3 * mezziPunti <= 2 * attive)
        return ColoreMosaico::Chiaro;
    return 3 * mezziPunti <= 4 * attive ? ColoreMosaico::Medio : ColoreMosaico::Intenso;
}

RiepilogoGiorno riepilogo(const Data &giorno, const std::vector<Abitudine> &abitudini,
                          const std::vector<Segno> &segni, bool conPagina)
{
    RiepilogoGiorno risultato;
    risultato.conPagina = conPagina;
    risultato.segnato = std::ranges::find(segni, giorno, &Segno::data) != segni.end();
    for (const Abitudine &abitudine : abitudini) {
        if (!abitudine.attivaIl(giorno))
            continue;
        ++risultato.attive;
        for (const Segno &segno : segni)
            if (segno.abitudineId == abitudine.id && segno.data == giorno)
                risultato.mezziPunti += segno.stato == StatoSegno::Fatto ? 2 : 1;
    }
    return risultato;
}

int contaGiorniDiCura(const std::vector<Data> &segnati, const std::vector<Data> &conPagina)
{
    std::vector<Data> giorni;
    std::ranges::set_union(segnati, conPagina, std::back_inserter(giorni));
    return static_cast<int>(giorni.size());
}

int totaleCostanza(const std::optional<Data> &primoUtilizzo, const Data &oggi)
{
    if (!primoUtilizzo || *primoUtilizzo > oggi)
        return 0;
    const std::int64_t giorni = oggi.numeroGiorno() - primoUtilizzo->numeroGiorno() + 1;
    return static_cast<int>(std::min<std::int64_t>(giorni, giorniCostanza));
}

Data inizioMese(const Data &giorno)
{
    return giorno.piuGiorni(1 - giorno.giorno());
}

Data mesePrecedente(const Data &giorno)
{
    return inizioMese(inizioMese(giorno).piuGiorni(-1));
}

Data meseSuccessivo(const Data &giorno)
{
    return inizioMese(giorno).piuGiorni(Data::giorniNelMese(giorno.anno(), giorno.mese()));
}

} // namespace bloom
