#pragma once

#include "dominio/backup.h"

#include <QString>

namespace bloom {

enum class EsitoRipristino { Nessuno, Riuscito, NonRiuscito };

// Backup come copia completa del database SQLite. I file di lavoro stanno accanto al
// database, nella cartella privata dell'app, e si tolgono sempre.
class BackupSqlite final : public ArchivioBackup
{
public:
    explicit BackupSqlite(QString percorsoDatabase) : m_percorso(std::move(percorsoDatabase)) {}

    void esporta(const std::string &destinazione) override;
    ContenutoBackup controlla(const std::string &origine) override;
    void conferma() override;
    void annulla() override;

    // Da chiamare all'avvio, prima di aprire il database: applica il ripristino confermato.
    // Ogni ripristino si tenta una volta sola; se non riesce restano i dati di prima.
    static EsitoRipristino applicaRipristino(const QString &percorsoDatabase);

private:
    QString m_percorso;
};

} // namespace bloom
