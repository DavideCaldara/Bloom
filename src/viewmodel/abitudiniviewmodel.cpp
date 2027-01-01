#include "viewmodel/abitudiniviewmodel.h"

#include "servizi/servizioabitudini.h"

#include <exception>
#include <utility>
#include <vector>

namespace bloom {

namespace {

std::vector<ModelloAbitudini::Riga> righe(const std::vector<Abitudine> &abitudini)
{
    std::vector<ModelloAbitudini::Riga> risultato;
    for (const Abitudine &abitudine : abitudini) {
        ModelloAbitudini::Riga riga = ModelloAbitudini::rigaBase(abitudine);
        riga.daEvitare = abitudine.tipo == TipoAbitudine::DaEvitare;
        riga.descrizioneMinimo = QString::fromStdString(abitudine.descrizioneMinimo.value_or(std::string()));
        if (riga.daEvitare)
            riga.dettaglio = AbitudiniViewModel::tr("Da evitare");
        else if (!riga.descrizioneMinimo.isEmpty())
            riga.dettaglio = AbitudiniViewModel::tr("Al minimo: %1").arg(riga.descrizioneMinimo);
        risultato.push_back(std::move(riga));
    }
    return risultato;
}

} // namespace

AbitudiniViewModel::AbitudiniViewModel(ServizioAbitudini &servizio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
{
    esegui([] { return std::string(); });
}

// simplified() toglie anche gli a capo incollati e gli spazi non ASCII ai lati.
bool AbitudiniViewModel::aggiungi(const QString &nome, bool daEvitare, const QString &descrizioneMinimo,
                                  const QString &colore, const QString &icona)
{
    return esegui([&] {
        return m_servizio.aggiungi(nome.simplified().toStdString(),
                                   daEvitare ? TipoAbitudine::DaEvitare : TipoAbitudine::DaFare,
                                   descrizioneMinimo.simplified().toStdString(),
                                   {colore.toStdString(), icona.toStdString()});
    });
}

bool AbitudiniViewModel::modifica(qint64 id, const QString &nome, const QString &descrizioneMinimo,
                                  const QString &colore, const QString &icona)
{
    return esegui([&] {
        return m_servizio.modifica(id, nome.simplified().toStdString(), descrizioneMinimo.simplified().toStdString(),
                                   {colore.toStdString(), icona.toStdString()});
    });
}

bool AbitudiniViewModel::sposta(qint64 id, int verso)
{
    return esegui([&] { m_servizio.sposta(id, verso); return std::string(); });
}

bool AbitudiniViewModel::archivia(qint64 id)
{
    return esegui([&] { m_servizio.archivia(id); return std::string(); });
}

bool AbitudiniViewModel::ripristina(qint64 id)
{
    return esegui([&] { m_servizio.ripristina(id); return std::string(); });
}

void AbitudiniViewModel::azzeraErrore()
{
    impostaErrore({});
}

bool AbitudiniViewModel::esegui(const std::function<std::string()> &azione)
{
    try {
        if (const std::string messaggio = azione(); !messaggio.empty()) {
            impostaErrore(QString::fromStdString(messaggio));
            return false;
        }
        m_inUso.imposta(righe(m_servizio.inUso()));
        m_archiviate.imposta(righe(m_servizio.archiviate()));
    } catch (const std::exception &errore) {
        impostaErrore(tr("Qualcosa non ha funzionato: %1").arg(QString::fromUtf8(errore.what())));
        return false;
    }
    impostaErrore({});
    emit abitudiniCambiate();
    return true;
}

void AbitudiniViewModel::impostaErrore(const QString &errore)
{
    if (m_errore == errore)
        return;
    m_errore = errore;
    emit erroreCambiato();
}

} // namespace bloom
