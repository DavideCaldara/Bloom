#pragma once

#include "dominio/orologio.h"
#include "dominio/repository.h"

#include <optional>
#include <string>
#include <vector>

namespace bloom {

// Pagine di diario. Un errore del database solleva ErroreDati.
class ServizioDiario
{
public:
    ServizioDiario(Archivio &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    // La pagina del giorno, vuota se non è mai stata scritta.
    PaginaDiario pagina(const Data &giorno);
    // Le pagine valide dei giorni prima di oggi, dalla più recente.
    std::vector<PaginaDiario> passate();
    // Una pagina non più valida viene tolta. Falso, senza cambiare nulla, se il giorno è futuro.
    bool salva(const Data &giorno, std::optional<Umore> umore, const std::string &testo);

private:
    Archivio &m_archivio;
    const Orologio &m_orologio;
};

} // namespace bloom
