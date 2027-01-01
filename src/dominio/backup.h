#pragma once

#include "dominio/data.h"

#include <optional>
#include <stdexcept>
#include <string>

namespace bloom {

// Cosa contiene un backup, per riconoscerlo senza mostrare il diario.
struct ContenutoBackup
{
    // Né abitudini, né segni, né pagine.
    bool vuoto = true;
    // L'ultimo giorno con un segno o una pagina di diario.
    std::optional<Data> ultimoGiorno;
};

class ErroreBackup : public std::runtime_error
{
public:
    enum class Motivo { NonScritto, NonLeggibile, NonValido, TroppoRecente };

    ErroreBackup(Motivo motivo, const std::string &dettaglio)
        : std::runtime_error(dettaglio), m_motivo(motivo) {}

    Motivo motivo() const { return m_motivo; }

private:
    Motivo m_motivo;
};

// Copia dei dati su un file e ritorno. Un file si indica con un percorso o, su Android, con
// l'indirizzo «content://» scelto dall'utente. Gli errori sono ErroreBackup: i dati in uso
// restano com'erano.
class ArchivioBackup
{
public:
    virtual ~ArchivioBackup() = default;

    // Torna solo dopo aver scritto e chiuso il file senza errori.
    virtual void esporta(const std::string &destinazione) = 0;

    // Il ripristino ha due passi: si controlla una copia del file, poi la si conferma.
    // I dati si sostituiscono alla riapertura dell'app.
    virtual ContenutoBackup controlla(const std::string &origine) = 0;
    virtual void conferma() = 0;
    // Dimentica la copia controllata; non fa nulla se è già stata confermata.
    virtual void annulla() = 0;
};

} // namespace bloom
