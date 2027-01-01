#pragma once

#include "dominio/backup.h"
#include "dominio/orologio.h"

#include <string>

namespace bloom {

// Esportazione e ripristino dei dati. Gli errori sono ErroreBackup.
class ServizioBackup
{
public:
    ServizioBackup(ArchivioBackup &archivio, const Orologio &orologio)
        : m_archivio(archivio), m_orologio(orologio) {}

    // «bloom-AAAA-MM-GG.db», con la giornata in corso.
    std::string nomeFile() const;
    void esporta(const std::string &destinazione) { m_archivio.esporta(destinazione); }
    ContenutoBackup controlla(const std::string &origine) { return m_archivio.controlla(origine); }
    void conferma() { m_archivio.conferma(); }
    void annulla() { m_archivio.annulla(); }

private:
    ArchivioBackup &m_archivio;
    const Orologio &m_orologio;
};

} // namespace bloom
