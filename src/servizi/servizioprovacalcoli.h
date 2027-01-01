#pragma once

#include "dominio/repository.h"

#include <functional>
#include <memory>
#include <string>
#include <utility>

namespace bloom {

// Prova delle regole con «--prova-calcoli»: usa un archivio vuoto in memoria e
// dati INVENTATI, e confronta ogni risultato con quello atteso.
class ServizioProvaCalcoli
{
public:
    using CreaArchivioVuoto = std::function<std::unique_ptr<Archivio>()>;

    struct Esito
    {
        std::string resoconto;
        bool riuscita = false;
    };

    explicit ServizioProvaCalcoli(CreaArchivioVuoto creaArchivioVuoto)
        : m_creaArchivioVuoto(std::move(creaArchivioVuoto)) {}

    Esito esegui();

private:
    CreaArchivioVuoto m_creaArchivioVuoto;
};

} // namespace bloom
