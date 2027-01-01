#pragma once

#include "dominio/data.h"

#include <optional>
#include <string>
#include <string_view>

namespace bloom {

enum class Umore { Pesante, CosiCosi, Serena };

struct PaginaDiario
{
    Data data;
    std::optional<Umore> umore;
    // Conservato com'è, compresi spazi e a capo ai lati.
    std::string testo;
    // «AAAA-MM-GGThh:mm:ss», vuoto se la pagina non è mai stata salvata.
    std::string aggiornataIl;

    // Ha un umore o un testo che non è fatto di soli spazi.
    bool valida() const;
};

// Valori usati nel database.
std::string_view testo(Umore umore);
std::optional<Umore> umoreDaTesto(std::string_view testo);

} // namespace bloom
