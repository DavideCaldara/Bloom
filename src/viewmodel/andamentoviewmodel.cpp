#include "viewmodel/andamentoviewmodel.h"

#include "dominio/orologio.h"
#include "servizi/servizioandamento.h"
#include "servizi/serviziosegni.h"
#include "viewmodel/formatodata.h"

#include <algorithm>
#include <exception>
#include <optional>
#include <utility>
#include <vector>

namespace bloom {

namespace {

QString frasePer(const Costanza &costanza)
{
    const int giorni = costanza.giorniDiCura;
    const int totale = costanza.totale;
    if (totale == 0)
        return AndamentoViewModel::tr("Qui vedrai i tuoi giorni di cura.");
    if (giorni == 0)
        return AndamentoViewModel::tr("Sono qui, quando vuoi.");
    if (totale == 1)
        return AndamentoViewModel::tr("Oggi ti sei preso cura di te.");
    const bool primaSettimana = totale < giorniCostanza;
    if (giorni == totale)
        return (primaSettimana ? AndamentoViewModel::tr("Ti sei preso cura di te in tutti i primi %1 giorni.")
                               : AndamentoViewModel::tr("Ti sei preso cura di te in tutti gli ultimi %1 giorni."))
            .arg(totale);
    if (giorni == 1)
        return (primaSettimana ? AndamentoViewModel::tr("Ti sei preso cura di te in uno dei primi %1 giorni.")
                               : AndamentoViewModel::tr("Ti sei preso cura di te in uno degli ultimi %1 giorni."))
            .arg(totale);
    return (primaSettimana ? AndamentoViewModel::tr("Ti sei preso cura di te in %1 dei primi %2 giorni.")
                           : AndamentoViewModel::tr("Ti sei preso cura di te in %1 degli ultimi %2 giorni."))
        .arg(giorni)
        .arg(totale);
}

QString totalePer(const CalendarioAbitudine &calendario)
{
    if (calendario.totale == 0)
        return AndamentoViewModel::tr("Qui vedrai i giorni segnati.");
    const QString totale = AndamentoViewModel::tr("Giorni segnati nel mese: %1").arg(calendario.totale);
    return calendario.minimi == 0 ? totale
                                  : AndamentoViewModel::tr("%1, di cui al minimo: %2").arg(totale).arg(calendario.minimi);
}

ModelloGiorni::Aspetto aspettoDi(const GiornoMosaico &giorno)
{
    if (giorno.periodo == Periodo::Futuro)
        return ModelloGiorni::Futuro;
    if (giorno.periodo == Periodo::FuoriStorico)
        return ModelloGiorni::FuoriStorico;
    switch (giorno.colore) {
    case ColoreMosaico::Neutro: return ModelloGiorni::Neutro;
    case ColoreMosaico::Chiaro: return ModelloGiorni::Chiaro;
    case ColoreMosaico::Medio: return ModelloGiorni::Medio;
    case ColoreMosaico::Intenso: break;
    }
    return ModelloGiorni::Intenso;
}

ModelloGiorni::Aspetto aspettoDi(const GiornoAbitudine &giorno)
{
    if (giorno.periodo == Periodo::Futuro)
        return ModelloGiorni::Futuro;
    if (giorno.stato)
        return *giorno.stato == StatoSegno::Fatto ? ModelloGiorni::Fatto : ModelloGiorni::Minimo;
    return giorno.periodo == Periodo::FuoriStorico ? ModelloGiorni::FuoriStorico : ModelloGiorni::NonSegnato;
}

QString aParole(ModelloGiorni::Aspetto aspetto, bool daEvitare)
{
    switch (aspetto) {
    case ModelloGiorni::FuoriStorico: return AndamentoViewModel::tr("non ancora in uso, o in archivio");
    case ModelloGiorni::Futuro: return AndamentoViewModel::tr("giorno futuro");
    case ModelloGiorni::Neutro: return AndamentoViewModel::tr("nessun segno");
    case ModelloGiorni::Chiaro: return AndamentoViewModel::tr("un po' di cura");
    case ModelloGiorni::Medio: return AndamentoViewModel::tr("buona cura");
    case ModelloGiorni::Intenso: return AndamentoViewModel::tr("tanta cura");
    case ModelloGiorni::NonSegnato: return AndamentoViewModel::tr("non segnato");
    case ModelloGiorni::Minimo: return AndamentoViewModel::tr("fatto al minimo");
    case ModelloGiorni::Fatto: break;
    }
    return daEvitare ? AndamentoViewModel::tr("riuscito") : AndamentoViewModel::tr("fatto");
}

// I giorni del mese con la loro posizione nella griglia, settimana da lunedì.
template <typename Giorno>
std::vector<ModelloGiorni::Riga> righe(const std::vector<Giorno> &giorni, bool daEvitare = false)
{
    std::vector<ModelloGiorni::Riga> risultato;
    for (const Giorno &giorno : giorni) {
        const int vuote = inizioMese(giorno.data).giornoSettimana() - 1;
        const int casella = vuote + giorno.data.giorno() - 1;
        ModelloGiorni::Riga riga;
        riga.giorno = QString::fromStdString(giorno.data.iso());
        riga.numero = giorno.data.giorno();
        riga.colonna = casella % 7;
        riga.settimana = casella / 7;
        riga.aspetto = aspettoDi(giorno);
        riga.modificabile = giorno.periodo == Periodo::InStorico;
        riga.descrizione = dataEstesa(giorno.data) + QStringLiteral(", ") + aParole(riga.aspetto, daEvitare);
        risultato.push_back(std::move(riga));
    }
    return risultato;
}

} // namespace

AndamentoViewModel::AndamentoViewModel(ServizioAndamento &servizio, ServizioSegni &segni, const Orologio &orologio,
                                       QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
    , m_segni(segni)
    , m_orologio(orologio)
    , m_giorno(orologio.oggi())
{
    aggiorna();
}

QString AndamentoViewModel::mese() const
{
    return meseEsteso(m_mese);
}

QString AndamentoViewModel::titoloGiorno() const
{
    return dataEstesa(m_giorno);
}

void AndamentoViewModel::vaiAlPrecedente()
{
    esegui([this] { m_mese = mesePrecedente(m_mese); });
}

void AndamentoViewModel::vaiAlSuccessivo()
{
    esegui([this] { m_mese = meseSuccessivo(m_mese); });
}

void AndamentoViewModel::apriGiorno(const QString &giorno)
{
    if (const std::optional<Data> data = Data::daIso(giorno.toStdString()))
        esegui([&] { m_giorno = *data; });
}

void AndamentoViewModel::tocca(qint64 id)
{
    correggi([&] { m_segni.tocca(id, m_giorno); });
}

void AndamentoViewModel::imposta(qint64 id, ModelloAbitudini::Stato stato)
{
    correggi([&] { m_segni.imposta(id, m_giorno, ModelloAbitudini::segno(stato)); });
}

void AndamentoViewModel::scegliAbitudine(qint64 id)
{
    esegui([&] { m_scelta = id; });
}

QString AndamentoViewModel::titoloDi(const QString &giorno) const
{
    const std::optional<Data> data = Data::daIso(giorno.toStdString());
    return data ? dataEstesa(*data) : QString();
}

ModelloAbitudini::Stato AndamentoViewModel::statoDi(const QString &giorno) const
{
    switch (m_calendario.aspetto(giorno)) {
    case ModelloGiorni::Fatto: return ModelloAbitudini::Fatto;
    case ModelloGiorni::Minimo: return ModelloAbitudini::Minimo;
    default: return ModelloAbitudini::NonSegnato;
    }
}

void AndamentoViewModel::impostaScelta(const QString &giorno, ModelloAbitudini::Stato stato)
{
    if (const std::optional<Data> data = Data::daIso(giorno.toStdString()))
        correggi([&] { m_segni.imposta(m_scelta, *data, ModelloAbitudini::segno(stato)); });
}

void AndamentoViewModel::aggiorna()
{
    esegui([] {});
}

void AndamentoViewModel::correggi(const std::function<void()> &azione)
{
    if (esegui(azione))
        emit segniCambiati();
}

bool AndamentoViewModel::esegui(const std::function<void()> &azione)
{
    m_errore.clear();
    try {
        azione();
        leggi();
    } catch (const std::exception &errore) {
        m_errore = tr("Qualcosa non ha funzionato: %1").arg(QString::fromUtf8(errore.what()));
    }
    emit cambiato();
    return m_errore.isEmpty();
}

void AndamentoViewModel::leggi()
{
    const Data oggi = m_orologio.oggi();
    const Data meseCorrente = inizioMese(oggi);
    // Chi guarda il mese in corso passa al nuovo quando comincia.
    if (m_mese == m_ultimoMese)
        m_mese = meseCorrente;
    m_ultimoMese = meseCorrente;
    m_primoMese = std::min(inizioMese(m_servizio.primoUtilizzo().value_or(oggi)), meseCorrente);
    m_mese = std::clamp(m_mese, m_primoMese, m_ultimoMese);

    m_frase = frasePer(m_servizio.costanza());
    leggiMese();
    leggiCalendario();
    leggiGiorno();
}

void AndamentoViewModel::leggiMese()
{
    m_mosaico.imposta(righe(m_servizio.mosaico(m_mese)));

    std::vector<ModelloAbitudini::Riga> abitudini;
    for (const Abitudine &abitudine : m_servizio.abitudini()) {
        ModelloAbitudini::Riga riga = ModelloAbitudini::rigaBase(abitudine);
        if (abitudine.archiviata())
            riga.dettaglio = tr("In archivio");
        abitudini.push_back(std::move(riga));
    }
    m_abitudini.imposta(std::move(abitudini));
}

void AndamentoViewModel::leggiCalendario()
{
    if (m_scelta == 0)
        return;
    const std::optional<CalendarioAbitudine> calendario = m_servizio.calendario(m_scelta, m_mese);
    if (!calendario)
        return;
    const Abitudine &abitudine = calendario->abitudine;
    m_nomeAbitudine = QString::fromStdString(abitudine.nome);
    m_coloreAbitudine = QString::fromStdString(abitudine.aspetto.colore);
    m_daEvitare = abitudine.tipo == TipoAbitudine::DaEvitare;
    m_descrizioneMinimo = QString::fromStdString(abitudine.descrizioneMinimo.value_or(std::string()));
    m_totale = totalePer(*calendario);
    m_calendario.imposta(righe(calendario->giorni, m_daEvitare));
}

void AndamentoViewModel::leggiGiorno()
{
    std::vector<ModelloAbitudini::Riga> righe;
    for (const AbitudineDelGiorno &abitudine : m_segni.delGiorno(m_giorno))
        righe.push_back(ModelloAbitudini::rigaDelGiorno(abitudine));
    m_delGiorno.imposta(std::move(righe));
}

} // namespace bloom
