#pragma once

#include "dominio/orologio.h"
#include "dominio/repository.h"

#include <string>
#include <vector>

namespace bloom {

// Gestione delle abitudini. Le azioni restituiscono un messaggio per chi usa
// l'app, vuoto se sono riuscite; un errore del database solleva ErroreDati.
class ServizioAbitudini
{
public:
    ServizioAbitudini(Archivio &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    std::vector<Abitudine> inUso();
    std::vector<Abitudine> archiviate();

    // La nuova abitudine va in fondo all'elenco. Il minimo vale solo per quelle da fare.
    std::string aggiungi(const std::string &nome, TipoAbitudine tipo, const std::string &descrizioneMinimo,
                         const AspettoAbitudine &aspetto = {});
    // Il tipo non si cambia: darebbe un altro senso ai segni già messi.
    std::string modifica(Id id, const std::string &nome, const std::string &descrizioneMinimo,
                         const AspettoAbitudine &aspetto);
    // Scambia l'abitudine con quella prima (verso < 0) o dopo; ai bordi non fa nulla.
    void sposta(Id id, int verso);
    // Da oggi non è più attiva; i segni restano.
    void archivia(Id id);
    // Torna attiva, in fondo all'elenco, anche per i giorni passati in archivio.
    void ripristina(Id id);

private:
    std::vector<Abitudine> elenco(bool archiviate);
    int ultimoOrdine();

    Archivio &m_archivio;
    const Orologio &m_orologio;
};

} // namespace bloom
