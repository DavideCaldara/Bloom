#pragma once

#include "dominio/repository.h"

#include <QString>

#include <memory>

namespace bloom {

class RepositorioAbitudiniSqlite;
class RepositorioBloomSqlite;
class RepositorioDiarioSqlite;
class RepositorioSegniSqlite;

// Archivio su un file SQLite: apre la connessione, attiva le chiavi esterne,
// applica le migrazioni e possiede i repository.
class ArchivioSqlite final : public Archivio
{
    // Chiave privata: solo apri() può costruire un archivio.
    struct Chiave { explicit Chiave() = default; };

public:
    // Percorso speciale per un database temporaneo in memoria.
    static inline const QString inMemoria = QStringLiteral(":memory:");

    // Apre (o crea) il database e lo porta all'ultima versione dello schema.
    // Solleva ErroreDati in caso di errore.
    static std::unique_ptr<ArchivioSqlite> apri(const QString &percorso);

    ArchivioSqlite(Chiave, QString nomeConnessione);
    ~ArchivioSqlite() override;

    ArchivioSqlite(const ArchivioSqlite &) = delete;
    ArchivioSqlite &operator=(const ArchivioSqlite &) = delete;

    RepositorioAbitudini &abitudini() override;
    RepositorioSegni &segni() override;
    RepositorioDiario &diario() override;
    RepositorioBloom &bloom() override;
    void inTransazione(const std::function<void()> &operazione) override;

private:
    QString m_nomeConnessione;
    std::unique_ptr<RepositorioAbitudiniSqlite> m_abitudini;
    std::unique_ptr<RepositorioSegniSqlite> m_segni;
    std::unique_ptr<RepositorioDiarioSqlite> m_diario;
    std::unique_ptr<RepositorioBloomSqlite> m_bloom;
};

} // namespace bloom
