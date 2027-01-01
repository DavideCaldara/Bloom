#pragma once

#include "dominio/abitudine.h"
#include "dominio/data.h"

#include <optional>
#include <vector>

namespace bloom {

// Colore di un giorno nel mosaico del mese.
enum class ColoreMosaico { Neutro, Chiaro, Medio, Intenso };

// Quello che serve per giudicare un giorno: si calcola, non si memorizza.
struct RiepilogoGiorno
{
    int attive = 0;
    // Somma dei segni in mezzi punti (fatto = 2, minimo = 1), per confrontare solo numeri interi.
    int mezziPunti = 0;
    // Almeno un segno, anche di un'abitudine archiviata quel giorno.
    bool segnato = false;
    // C'è una pagina di diario valida.
    bool conPagina = false;

    bool diCura() const { return segnato || conPagina; }
    ColoreMosaico colore() const;
};

// Considera solo i segni del giorno indicato; gli altri possono esserci.
RiepilogoGiorno riepilogo(const Data &giorno, const std::vector<Abitudine> &abitudini,
                          const std::vector<Segno> &segni, bool conPagina);

// Quanti giorni di cura ci sono: un giorno con segni e pagina conta una volta sola.
// I due elenchi sono in ordine di data e senza doppioni.
int contaGiorniDiCura(const std::vector<Data> &segnati, const std::vector<Data> &conPagina);

// Giorni guardati dalla costanza, oggi compreso.
inline constexpr int giorniCostanza = 7;

// Su quanti giorni si guarda: 7, meno nella prima settimana, zero se l'app non è mai stata usata.
int totaleCostanza(const std::optional<Data> &primoUtilizzo, const Data &oggi);

Data inizioMese(const Data &giorno);
Data mesePrecedente(const Data &giorno);
Data meseSuccessivo(const Data &giorno);

} // namespace bloom
