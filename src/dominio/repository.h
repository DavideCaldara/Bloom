#pragma once

#include "dominio/abitudine.h"
#include "dominio/data.h"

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
    virtual std::optional<StatoSegno> stato(Id abitudineId, const Data &data) = 0;
    // Crea il segno o ne cambia lo stato.
    virtual void imposta(const Segno &segno) = 0;
    virtual void rimuovi(Id abitudineId, const Data &data) = 0;
};

class Archivio
{
public:
    virtual ~Archivio() = default;

    virtual RepositorioAbitudini &abitudini() = 0;
    virtual RepositorioSegni &segni() = 0;
    // Esegue l'operazione per intero o per niente. Non si può annidare.
    virtual void inTransazione(const std::function<void()> &operazione) = 0;
};

} // namespace bloom
