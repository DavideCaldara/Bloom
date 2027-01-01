#pragma once

#include "dominio/abitudine.h"
#include "dominio/data.h"
#include "dominio/diario.h"

#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

namespace bloom {

// Interfacce dei repository: il dominio e i servizi conoscono solo queste,
// l'implementazione SQLite sta in src/dati. Un errore del database solleva ErroreDati.

class ErroreDati : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class RepositorioAbitudini
{
public:
    virtual ~RepositorioAbitudini() = default;

    // Tutte, anche archiviate, secondo l'ordine scelto.
    virtual std::vector<Abitudine> tutte() = 0;
    virtual std::optional<Abitudine> perId(Id id) = 0;
    // Assegna l'id all'abitudine passata.
    virtual void inserisci(Abitudine &abitudine) = 0;
    virtual void aggiorna(const Abitudine &abitudine) = 0;
};

class RepositorioSegni
{
public:
    virtual ~RepositorioSegni() = default;

    virtual std::vector<Segno> delGiorno(const Data &data) = 0;
    // I segni dei giorni indicati, estremi compresi.
    virtual std::vector<Segno> traDate(const Data &inizio, const Data &fine) = 0;
    // I giorni con almeno un segno, estremi compresi, in ordine e senza doppioni.
    virtual std::vector<Data> giorniSegnati(const Data &inizio, const Data &fine) = 0;
    // Il giorno del segno più vecchio, se ce n'è uno.
    virtual std::optional<Data> primaData() = 0;
    virtual std::optional<StatoSegno> stato(Id abitudineId, const Data &data) = 0;
    // Crea il segno o ne cambia lo stato.
    virtual void imposta(const Segno &segno) = 0;
    virtual void rimuovi(Id abitudineId, const Data &data) = 0;
};

class RepositorioDiario
{
public:
    virtual ~RepositorioDiario() = default;

    virtual std::optional<PaginaDiario> delGiorno(const Data &data) = 0;
    // Le pagine dei giorni precedenti, dalla più recente.
    virtual std::vector<PaginaDiario> primaDi(const Data &data) = 0;
    // I giorni con una pagina valida, estremi compresi, in ordine: il contenuto resta nel repository.
    virtual std::vector<Data> giorniConPagina(const Data &inizio, const Data &fine) = 0;
    // Il giorno della pagina più vecchia, se ce n'è una.
    virtual std::optional<Data> primaData() = 0;
    // Crea la pagina del giorno o la sostituisce.
    virtual void salva(const PaginaDiario &pagina) = 0;
    virtual void rimuovi(const Data &data) = 0;
};

class RepositorioBloom
{
public:
    virtual ~RepositorioBloom() = default;

    // Il numero di passi più alto mai raggiunto.
    virtual int passiMassimi() = 0;
    virtual void salvaPassiMassimi(int passi) = 0;
};

class Archivio
{
public:
    virtual ~Archivio() = default;

    virtual RepositorioAbitudini &abitudini() = 0;
    virtual RepositorioSegni &segni() = 0;
    virtual RepositorioDiario &diario() = 0;
    virtual RepositorioBloom &bloom() = 0;
    // Esegue l'operazione per intero o per niente. Non si può annidare.
    virtual void inTransazione(const std::function<void()> &operazione) = 0;
};

} // namespace bloom
