#include "servizi/serviziobloom.h"

#include "dominio/andamento.h"

namespace bloom {

int ServizioBloom::passi()
{
    const Data inizio = Data::daNumeroGiorno(0);
    const Data oggi = m_orologio.oggi();
    const int contati = contaGiorniDiCura(m_archivio.segni().giorniSegnati(inizio, oggi),
                                          m_archivio.diario().giorniConPagina(inizio, oggi));
    const int massimo = m_archivio.bloom().passiMassimi();
    if (contati <= massimo)
        return massimo;
    m_archivio.bloom().salvaPassiMassimi(contati);
    return contati;
}

void simulaGiorniDiCura(Archivio &archivio, const Data &oggi, int giorni)
{
    archivio.inTransazione([&] {
        Abitudine abitudine;
        abitudine.nome = "Abitudine inventata";
        abitudine.creataIl = oggi.piuGiorni(-giorni);
        archivio.abitudini().inserisci(abitudine);
        for (int fa = giorni; fa > 0; --fa)
            archivio.segni().imposta({abitudine.id, oggi.piuGiorni(-fa), StatoSegno::Fatto});
    });
}

} // namespace bloom
