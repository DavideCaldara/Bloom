#pragma once

#include <string>

namespace bloom {

struct EsitoProvaBackup
{
    std::string resoconto;
    bool riuscita = false;
};

// Prova di «--prova-backup»: esporta, controlla e ripristina dati INVENTATI in una cartella
// temporanea, che alla fine si cancella.
EsitoProvaBackup provaBackup();

} // namespace bloom
