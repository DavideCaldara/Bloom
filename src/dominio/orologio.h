#pragma once

#include "dominio/data.h"

namespace bloom {

// Fonte del tempo iniettabile: il dominio non legge mai l'orologio di sistema.
class Orologio
{
public:
    virtual ~Orologio() = default;

    // Data locale di oggi: il giorno cambia a mezzanotte.
    virtual Data oggi() const = 0;
    // Ora locale, da 0 a 23.
    virtual int ora() const = 0;
};

// Orologio regolato a mano, per le prove.
class OrologioManuale final : public Orologio
{
public:
    OrologioManuale(Data oggi, int ora) : m_oggi(oggi), m_ora(ora) {}

    Data oggi() const override { return m_oggi; }
    int ora() const override { return m_ora; }
    void imposta(Data oggi, int ora) { m_oggi = oggi; m_ora = ora; }

private:
    Data m_oggi;
    int m_ora;
};

} // namespace bloom
