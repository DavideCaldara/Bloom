#include "dominio/accoglienza.h"

namespace bloom {

MomentoGiorno momentoDelGiorno(int ora)
{
    if (ora >= 5 && ora < 12)
        return MomentoGiorno::Mattina;
    if (ora >= 12 && ora < 18)
        return MomentoGiorno::Pomeriggio;
    return MomentoGiorno::Sera;
}

Giornata giornata(int abitudiniAttive, int abitudiniSegnate)
{
    if (abitudiniAttive <= 0)
        return Giornata::SenzaAbitudini;
    if (abitudiniSegnate <= 0)
        return Giornata::NessunSegno;
    return abitudiniSegnate < abitudiniAttive ? Giornata::QualcheSegno : Giornata::TuttoSegnato;
}

} // namespace bloom
