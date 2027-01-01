#pragma once

#include "dominio/data.h"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace bloom {

using Id = std::int64_t;

enum class TipoAbitudine { DaFare, DaEvitare };

// Stato di un segno. Un giorno non segnato non ha alcun segno.
enum class StatoSegno { Fatto, Minimo };

// Facoltativo: nomi del catalogo dell'interfaccia, vuoti se non si è scelto.
struct AspettoAbitudine
{
    std::string colore;
    std::string icona;
};

struct Abitudine
{
    Id id = 0;
    std::string nome;
    TipoAbitudine tipo = TipoAbitudine::DaFare;
    // Cosa vale come minimo. Solo per le abitudini da fare; se manca, il minimo non c'è.
    std::optional<std::string> descrizioneMinimo;
    int ordine = 0;
    Data creataIl;
    std::optional<Data> archiviataIl;
    AspettoAbitudine aspetto;

    bool archiviata() const { return archiviataIl.has_value(); }
    // Attiva dal giorno di creazione fino al giorno prima dell'archiviazione.
    bool attivaIl(const Data &giorno) const;
    bool ammette(StatoSegno stato) const;
};

struct Segno
{
    Id abitudineId = 0;
    Data data;
    StatoSegno stato = StatoSegno::Fatto;
};

// Effetto di un tocco: fatto toglie il segno; nessun segno e minimo diventano fatto.
std::optional<StatoSegno> dopoIlTocco(std::optional<StatoSegno> attuale);

// Valori usati nel database.
std::string_view testo(TipoAbitudine tipo);
std::string_view testo(StatoSegno stato);
std::optional<TipoAbitudine> tipoDaTesto(std::string_view testo);
std::optional<StatoSegno> statoDaTesto(std::string_view testo);

} // namespace bloom
