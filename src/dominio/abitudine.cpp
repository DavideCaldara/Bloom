#include "dominio/abitudine.h"

namespace bloom {

bool Abitudine::attivaIl(const Data &giorno) const
{
    return creataIl <= giorno && (!archiviataIl || giorno < *archiviataIl);
}

bool Abitudine::ammette(StatoSegno stato) const
{
    return stato == StatoSegno::Fatto || (tipo == TipoAbitudine::DaFare && descrizioneMinimo.has_value());
}

std::optional<StatoSegno> dopoIlTocco(std::optional<StatoSegno> attuale)
{
    if (attuale == StatoSegno::Fatto)
        return std::nullopt;
    return StatoSegno::Fatto;
}

std::string_view testo(TipoAbitudine tipo)
{
    return tipo == TipoAbitudine::DaFare ? "da_fare" : "da_evitare";
}

std::string_view testo(StatoSegno stato)
{
    return stato == StatoSegno::Fatto ? "fatto" : "minimo";
}

std::optional<TipoAbitudine> tipoDaTesto(std::string_view valore)
{
    for (TipoAbitudine tipo : {TipoAbitudine::DaFare, TipoAbitudine::DaEvitare})
        if (valore == testo(tipo))
            return tipo;
    return std::nullopt;
}

std::optional<StatoSegno> statoDaTesto(std::string_view valore)
{
    for (StatoSegno stato : {StatoSegno::Fatto, StatoSegno::Minimo})
        if (valore == testo(stato))
            return stato;
    return std::nullopt;
}

} // namespace bloom
