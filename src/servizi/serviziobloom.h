#pragma once

#include "dominio/bloom.h"
#include "dominio/orologio.h"
#include "dominio/repository.h"

namespace bloom {

// Crescita di Bloom. Un errore del database solleva ErroreDati.
class ServizioBloom
{
public:
    ServizioBloom(Archivio &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    // Giorni di cura di tutto lo storico, mai meno del massimo già raggiunto.
    // Se il massimo cresce, lo salva.
    int passi();
    Stadio stadio() { return stadioPerPassi(passi()); }

private:
    Archivio &m_archivio;
    const Orologio &m_orologio;
};

// «--simula-giorni» (sviluppo): in un archivio vuoto crea un'abitudine INVENTATA,
// segnata per quei giorni fino a ieri.
void simulaGiorniDiCura(Archivio &archivio, const Data &oggi, int giorni);

} // namespace bloom
