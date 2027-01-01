#include "dominio/orologio.h"

namespace bloom {

std::string Istante::iso() const
{
    std::string risultato = data.iso();
    char separatore = 'T';
    for (int valore : {ora, minuto, secondo}) {
        risultato += separatore;
        risultato += static_cast<char>('0' + valore / 10);
        risultato += static_cast<char>('0' + valore % 10);
        separatore = ':';
    }
    return risultato;
}

Data giornataDi(const Istante &istante)
{
    return istante.ora < oraFineGiornata ? istante.data.piuGiorni(-1) : istante.data;
}

} // namespace bloom
