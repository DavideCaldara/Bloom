#include "dominio/diario.h"

namespace bloom {

namespace {

bool soloSpazi(std::string_view testo)
{
    // In UTF-8 lo spazio unificatore, che le tastiere possono inserire, occupa due byte.
    constexpr std::string_view unificatore = "\xC2\xA0";
    while (!testo.empty()) {
        if (std::string_view(" \t\r\n").find(testo.front()) != std::string_view::npos)
            testo.remove_prefix(1);
        else if (testo.starts_with(unificatore))
            testo.remove_prefix(unificatore.size());
        else
            return false;
    }
    return true;
}

} // namespace

bool PaginaDiario::valida() const
{
    return umore.has_value() || !soloSpazi(testo);
}

std::string_view testo(Umore umore)
{
    switch (umore) {
    case Umore::Pesante: return "pesante";
    case Umore::CosiCosi: return "cosi_cosi";
    case Umore::Serena: break;
    }
    return "serena";
}

std::optional<Umore> umoreDaTesto(std::string_view valore)
{
    for (Umore umore : {Umore::Pesante, Umore::CosiCosi, Umore::Serena})
        if (valore == testo(umore))
            return umore;
    return std::nullopt;
}

} // namespace bloom
