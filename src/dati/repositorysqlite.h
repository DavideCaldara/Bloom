#pragma once

#include "dominio/repository.h"

#include <QSqlDatabase>

namespace bloom {

class RepositorioAbitudiniSqlite final : public RepositorioAbitudini
{
public:
    explicit RepositorioAbitudiniSqlite(const QSqlDatabase &db) : m_db(db) {}

    std::vector<Abitudine> tutte() override;
    std::optional<Abitudine> perId(Id id) override;
    void inserisci(Abitudine &abitudine) override;
    void aggiorna(const Abitudine &abitudine) override;

private:
    QSqlDatabase m_db;
};

class RepositorioSegniSqlite final : public RepositorioSegni
{
public:
    explicit RepositorioSegniSqlite(const QSqlDatabase &db) : m_db(db) {}

    std::vector<Segno> delGiorno(const Data &data) override;
    std::vector<Segno> traDate(const Data &inizio, const Data &fine) override;
    std::vector<Data> giorniSegnati(const Data &inizio, const Data &fine) override;
    std::optional<Data> primaData() override;
    std::optional<StatoSegno> stato(Id abitudineId, const Data &data) override;
    void imposta(const Segno &segno) override;
    void rimuovi(Id abitudineId, const Data &data) override;

private:
    QSqlDatabase m_db;
};

class RepositorioDiarioSqlite final : public RepositorioDiario
{
public:
    explicit RepositorioDiarioSqlite(const QSqlDatabase &db) : m_db(db) {}

    std::optional<PaginaDiario> delGiorno(const Data &data) override;
    std::vector<PaginaDiario> primaDi(const Data &data) override;
    std::vector<Data> giorniConPagina(const Data &inizio, const Data &fine) override;
    std::optional<Data> primaData() override;
    void salva(const PaginaDiario &pagina) override;
    void rimuovi(const Data &data) override;

private:
    QSqlDatabase m_db;
};

class RepositorioBloomSqlite final : public RepositorioBloom
{
public:
    explicit RepositorioBloomSqlite(const QSqlDatabase &db) : m_db(db) {}

    int passiMassimi() override;
    void salvaPassiMassimi(int passi) override;

private:
    QSqlDatabase m_db;
};

} // namespace bloom
