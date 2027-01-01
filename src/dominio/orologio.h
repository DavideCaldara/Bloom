#pragma once

#include "dominio/data.h"

namespace bloom {

// Data e ora locali, senza fuso.
struct Istante
{
    Data data;
    int ora = 0;
    int minuto = 0;
    int secondo = 0;

    // «AAAA-MM-GGThh:mm:ss».
    std::string iso() const;
};

// La giornata di Bloom finisce alle 3 di notte: prima di quell'ora è ancora quella di ieri.
inline constexpr int oraFineGiornata = 3;
Data giornataDi(const Istante &istante);

// Fonte del tempo iniettabile: il dominio non legge mai l'orologio di sistema.
class Orologio
{
public:
    virtual ~Orologio() = default;

    virtual Istante adesso() const = 0;

    // Giornata in corso: non sempre è la data del calendario, vedi giornataDi().
    Data oggi() const { return giornataDi(adesso()); }
    // Ora locale, da 0 a 23.
    int ora() const { return adesso().ora; }
};

// Orologio regolato a mano, per le prove.
class OrologioManuale final : public Orologio
{
public:
    OrologioManuale(Data data, int ora) { imposta(data, ora); }

    Istante adesso() const override { return m_adesso; }
    void imposta(Data data, int ora) { m_adesso = {data, ora}; }

private:
    Istante m_adesso;
};

} // namespace bloom
