#pragma once

#include "dominio/orologio.h"
#include "dominio/repository.h"

#include <optional>
#include <vector>

namespace bloom {

// Abitudine attiva in un giorno, con il suo segno se c'è.
struct AbitudineDelGiorno
{
    Abitudine abitudine;
    std::optional<StatoSegno> stato;
};

// Segni dei giorni. Un errore del database solleva ErroreDati.
class ServizioSegni
{
public:
    ServizioSegni(Archivio &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    std::vector<AbitudineDelGiorno> delGiorno(const Data &giorno);

    // Alterna fatto e non segnato. Falso se il segno non è ammesso, come per imposta().
    bool tocca(Id abitudineId, const Data &giorno);
    // Imposta lo stato, o toglie il segno se manca. Falso, senza cambiare nulla, se il
    // giorno è futuro, l'abitudine non era attiva o non ammette quello stato.
    bool imposta(Id abitudineId, const Data &giorno, std::optional<StatoSegno> stato);

private:
    Archivio &m_archivio;
    const Orologio &m_orologio;
};

} // namespace bloom
