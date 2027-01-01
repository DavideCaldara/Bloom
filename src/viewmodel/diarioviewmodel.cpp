#include "viewmodel/diarioviewmodel.h"

#include "dominio/orologio.h"
#include "servizi/serviziodiario.h"
#include "viewmodel/formatodata.h"

#include <exception>
#include <utility>
#include <vector>

namespace bloom {

namespace {

// Abbastanza per le due righe dell'elenco, anche su uno schermo largo.
constexpr qsizetype lunghezzaInizio = 240;

QString inizio(const std::string &testo)
{
    QString risultato = QString::fromStdString(testo).simplified().left(lunghezzaInizio);
    // Non lascia a metà un'emoji tagliata.
    if (!risultato.isEmpty() && risultato.back().isHighSurrogate())
        risultato.chop(1);
    return risultato;
}

} // namespace

DiarioViewModel::DiarioViewModel(ServizioDiario &servizio, const Orologio &orologio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
    , m_orologio(orologio)
    , m_oggi(servizio)
    , m_passata(servizio)
{
    connect(&m_passata, &PaginaDiarioViewModel::scritta, this, &DiarioViewModel::leggiPassate);
    connect(&m_oggi, &PaginaDiarioViewModel::scritta, this, &DiarioViewModel::pagineCambiate);
    connect(&m_passata, &PaginaDiarioViewModel::scritta, this, &DiarioViewModel::pagineCambiate);
    m_oggi.apri(m_orologio.oggi());
    leggiPassate();
}

bool DiarioViewModel::apriPassata(const QString &giorno)
{
    const std::optional<Data> data = Data::daIso(giorno.toStdString());
    return data && m_passata.apri(*data);
}

bool DiarioViewModel::salvaTutto()
{
    const bool oggiSalvata = m_oggi.salva();
    const bool passataSalvata = m_passata.salva();
    return oggiSalvata && passataSalvata;
}

void DiarioViewModel::aggiornaGiorno()
{
    const Data oggi = m_orologio.oggi();
    if (m_oggi.leggibile() && m_oggi.giorno() == oggi) {
        m_oggi.salva();
        return;
    }
    if (m_oggi.apri(oggi))
        leggiPassate();
}

void DiarioViewModel::statoAppCambiato(Qt::ApplicationState stato)
{
    if (stato == Qt::ApplicationActive)
        aggiornaGiorno();
    else
        salvaTutto();
}

void DiarioViewModel::leggiPassate()
{
    QString errore;
    try {
        std::vector<ModelloPagine::Riga> righe;
        for (const PaginaDiario &pagina : m_servizio.passate()) {
            const auto umore = PaginaDiarioViewModel::umoreScelto(pagina.umore);
            righe.push_back({QString::fromStdString(pagina.data.iso()), dataEstesa(pagina.data, true), umore,
                             m_passata.nomeUmore(umore), inizio(pagina.testo)});
        }
        m_passate.imposta(std::move(righe));
    } catch (const std::exception &eccezione) {
        errore = tr("Qualcosa non ha funzionato: %1").arg(QString::fromUtf8(eccezione.what()));
    }
    if (m_errore != errore) {
        m_errore = errore;
        emit erroreCambiato();
    }
}

} // namespace bloom
