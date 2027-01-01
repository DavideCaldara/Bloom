#pragma once

#include "dominio/andamento.h"
#include "dominio/orologio.h"
#include "dominio/repository.h"

#include <optional>
#include <vector>

namespace bloom {

// Posizione di un giorno rispetto a ciò che si può guardare e correggere.
enum class Periodo { FuoriStorico, InStorico, Futuro };

// Un giorno nel mosaico. È fuori dallo storico prima del primo utilizzo.
struct GiornoMosaico
{
    Data data;
    Periodo periodo = Periodo::InStorico;
    ColoreMosaico colore = ColoreMosaico::Neutro;
};

// Un giorno nel calendario di un'abitudine. È fuori dallo storico se non era attiva:
// un segno del giorno dell'archiviazione si vede, ma non si modifica.
struct GiornoAbitudine
{
    Data data;
    Periodo periodo = Periodo::InStorico;
    std::optional<StatoSegno> stato;
};

struct CalendarioAbitudine
{
    Abitudine abitudine;
    std::vector<GiornoAbitudine> giorni;
    // Giorni segnati nel mese, e quanti di questi al minimo.
    int totale = 0;
    int minimi = 0;
};

struct Costanza
{
    int giorniDiCura = 0;
    // Zero se l'app non è mai stata usata.
    int totale = 0;
};

// Andamento: mosaico del mese, costanza e calendario per abitudine. I mesi si
// indicano con un loro giorno qualsiasi. Un errore del database solleva ErroreDati.
class ServizioAndamento
{
public:
    ServizioAndamento(Archivio &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    // La data più vecchia tra creazione delle abitudini, segni e pagine di diario.
    std::optional<Data> primoUtilizzo();
    Costanza costanza();
    std::vector<GiornoMosaico> mosaico(const Data &mese);
    // Nullo se l'abitudine non esiste.
    std::optional<CalendarioAbitudine> calendario(Id abitudineId, const Data &mese);
    // Quelle in uso, poi quelle archiviate.
    std::vector<Abitudine> abitudini();

private:
    Archivio &m_archivio;
    const Orologio &m_orologio;
};

} // namespace bloom
