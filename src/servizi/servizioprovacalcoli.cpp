#include "servizi/servizioprovacalcoli.h"

#include "dominio/accoglienza.h"
#include "servizi/servizioabitudini.h"
#include "servizi/servizioandamento.h"
#include "servizi/serviziobloom.h"
#include "servizi/serviziodiario.h"
#include "servizi/serviziosegni.h"

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace bloom {

namespace {

// Raccoglie i controlli in un resoconto leggibile.
class Resoconto
{
public:
    void sezione(std::string_view titolo) { (m_testo += "\n") += titolo; m_testo += "\n"; }

    void controlla(std::string_view regola, const std::string &ottenuto, std::string_view atteso)
    {
        const bool giusto = ottenuto == atteso;
        ++m_controlli;
        m_diversi += giusto ? 0 : 1;
        ((m_testo += giusto ? "  ok      " : "  DIVERSO ") += regola) += ": ";
        m_testo += ottenuto;
        if (!giusto)
            (m_testo += " (atteso: ") += std::string(atteso) + ")";
        m_testo += "\n";
    }

    ServizioProvaCalcoli::Esito concludi()
    {
        m_testo += "\nControlli: " + std::to_string(m_controlli) + ", diversi: " + std::to_string(m_diversi) + "\n";
        return {m_testo, m_diversi == 0};
    }

private:
    std::string m_testo = "Prova delle regole su dati inventati\n";
    int m_controlli = 0;
    int m_diversi = 0;
};

std::string siNo(bool valore) { return valore ? "sì" : "no"; }

// Le righe di un giorno: «Uno=fatto, Due=-».
std::string riga(ServizioSegni &segni, const Data &giorno)
{
    std::string risultato;
    for (const AbitudineDelGiorno &a : segni.delGiorno(giorno)) {
        risultato += risultato.empty() ? "" : ", ";
        risultato += a.abitudine.nome + "=";
        risultato += a.stato ? testo(*a.stato) : "-";
    }
    return risultato.empty() ? "nessuna" : risultato;
}

// Le pagine dell'elenco: «2024-02-28 serena [testo]».
std::string elenco(const std::vector<PaginaDiario> &pagine)
{
    std::string risultato;
    for (const PaginaDiario &p : pagine) {
        risultato += risultato.empty() ? "" : ", ";
        risultato += p.data.iso() + " ";
        risultato += p.umore ? testo(*p.umore) : "-";
        risultato += " [" + p.testo + "]";
    }
    return risultato.empty() ? "nessuna" : risultato;
}

std::string nome(MomentoGiorno momento)
{
    switch (momento) {
    case MomentoGiorno::Mattina: return "mattina";
    case MomentoGiorno::Pomeriggio: return "pomeriggio";
    case MomentoGiorno::Sera: break;
    }
    return "sera";
}

std::string nome(Giornata giornata)
{
    switch (giornata) {
    case Giornata::SenzaAbitudini: return "senza abitudini";
    case Giornata::NessunSegno: return "nessun segno";
    case Giornata::QualcheSegno: return "qualche segno";
    case Giornata::TuttoSegnato: break;
    }
    return "tutto segnato";
}

// Il mosaico, un carattere per giorno: «.» fuori dallo storico, «>» futuro, poi
// N neutro, C chiaro, M medio, I intenso.
std::string riga(const std::vector<GiornoMosaico> &giorni)
{
    std::string risultato;
    for (const GiornoMosaico &g : giorni) {
        if (g.periodo == Periodo::FuoriStorico)
            risultato += '.';
        else if (g.periodo == Periodo::Futuro)
            risultato += '>';
        else
            risultato += std::string_view("NCMI")[static_cast<std::size_t>(g.colore)];
    }
    return risultato;
}

// Il calendario, un carattere per giorno: f fatto, m minimo, «-» non segnato; in
// maiuscolo un segno che non si modifica. In fondo totale e minimi.
std::string riga(const std::optional<CalendarioAbitudine> &calendario)
{
    if (!calendario)
        return "nessuno";
    std::string risultato;
    for (const GiornoAbitudine &g : calendario->giorni) {
        const bool inStorico = g.periodo == Periodo::InStorico;
        if (g.periodo == Periodo::Futuro)
            risultato += '>';
        else if (!g.stato)
            risultato += inStorico ? '-' : '.';
        else if (*g.stato == StatoSegno::Fatto)
            risultato += inStorico ? 'f' : 'F';
        else
            risultato += inStorico ? 'm' : 'M';
    }
    return risultato + " " + std::to_string(calendario->totale) + "/" + std::to_string(calendario->minimi);
}

std::string nome(Stadio stadio)
{
    switch (stadio) {
    case Stadio::Seme: return "seme";
    case Stadio::Germoglio: return "germoglio";
    case Stadio::PrimeFoglie: return "prime foglie";
    case Stadio::FoglieNuove: return "foglie nuove";
    case Stadio::Piantina: return "piantina";
    case Stadio::InFiore: return "in fiore";
    case Stadio::PienaFioritura: break;
    }
    return "piena fioritura";
}

std::string riga(const Costanza &costanza)
{
    return std::to_string(costanza.giorniDiCura) + " di " + std::to_string(costanza.totale);
}

// Aprile 2024: un mese inventato, usato dal 3 e guardato il 20.
void provaAndamento(Resoconto &r, Archivio &archivio)
{
    const auto aprile = [](int giorno) { return *Data::crea(2024, 4, giorno); };
    OrologioManuale orologio(aprile(3), 9);
    ServizioAbitudini abitudini(archivio, orologio);
    ServizioSegni segni(archivio, orologio);
    ServizioDiario diario(archivio, orologio);
    ServizioAndamento andamento(archivio, orologio);

    r.sezione("Mesi");
    r.controlla("Prima del 31 marzo", mesePrecedente(*Data::crea(2024, 3, 31)).iso(), "2024-02-01");
    r.controlla("Prima di gennaio", mesePrecedente(*Data::crea(2024, 1, 15)).iso(), "2023-12-01");
    r.controlla("Dopo il 31 gennaio", meseSuccessivo(*Data::crea(2024, 1, 31)).iso(), "2024-02-01");
    r.controlla("Dopo dicembre", meseSuccessivo(*Data::crea(2024, 12, 31)).iso(), "2025-01-01");

    r.sezione("Andamento, app mai usata");
    r.controlla("Primo utilizzo", siNo(andamento.primoUtilizzo().has_value()), "no");
    r.controlla("Costanza", riga(andamento.costanza()), "0 di 0");
    r.controlla("Mosaico", riga(andamento.mosaico(aprile(1))), "...>>>>>>>>>>>>>>>>>>>>>>>>>>>");

    abitudini.aggiungi("Uno", TipoAbitudine::DaFare, "poco");
    abitudini.aggiungi("Due", TipoAbitudine::DaFare, "");
    abitudini.aggiungi("Tre", TipoAbitudine::DaEvitare, "");
    orologio.imposta(aprile(17), 9);
    abitudini.aggiungi("Quattro", TipoAbitudine::DaFare, "");
    const std::vector<Abitudine> create = abitudini.inUso();
    if (create.size() != 4) {
        r.controlla("Numero di abitudini", std::to_string(create.size()), "4");
        return;
    }
    const Id uno = create[0].id;
    const Id due = create[1].id;
    const Id tre = create[2].id;
    const Id quattro = create[3].id;

    // «Due» si archivia il 13, dopo averla segnata quel giorno.
    orologio.imposta(aprile(13), 9);
    for (int giorno : {6, 7, 8, 9, 13})
        segni.tocca(due, aprile(giorno));
    abitudini.archivia(due);
    orologio.imposta(aprile(20), 9);
    for (int giorno : {4, 6, 8, 14, 16})
        segni.imposta(uno, aprile(giorno), StatoSegno::Minimo);
    for (int giorno : {5, 7, 9, 15, 17, 19, 20})
        segni.tocca(uno, aprile(giorno));
    for (int giorno : {8, 9, 16, 19, 20})
        segni.tocca(tre, aprile(giorno));
    segni.tocca(quattro, aprile(19));
    diario.salva(aprile(10), Umore::Serena, "");
    diario.salva(aprile(11), std::nullopt, " \n");

    r.sezione("Andamento, aprile 2024 inventato");
    r.controlla("Primo utilizzo", andamento.primoUtilizzo().value_or(Data()).iso(), "2024-04-03");
    // 5: 1/3 esatto; 7 e 20: 2/3 esatti; 10: solo diario; 13: solo il segno dell'archiviazione.
    r.controlla("Mosaico", riga(andamento.mosaico(aprile(1))), "..NCCMMIICNNCCMICNIM>>>>>>>>>>");
    r.controlla("Mese prima", riga(andamento.mosaico(*Data::crea(2024, 2, 1))), std::string(29, '.'));
    r.controlla("Uno", riga(andamento.calendario(uno, aprile(30))), "..-mfmfmf----mfmf-ff>>>>>>>>>> 12/5");
    r.controlla("Due, archiviata il 13", riga(andamento.calendario(due, aprile(1))),
                "..---ffff---F.......>>>>>>>>>> 5/0");
    r.controlla("Quattro, creata il 17", riga(andamento.calendario(quattro, aprile(1))),
                "................--f->>>>>>>>>> 1/0");
    r.controlla("Abitudine inesistente", riga(andamento.calendario(quattro + 1, aprile(1))), "nessuno");
    std::string nomi;
    for (const Abitudine &a : andamento.abitudini())
        nomi += a.nome + " ";
    r.controlla("Archiviate in fondo", nomi, "Uno Tre Quattro Due ");

    r.controlla("Costanza il 20", riga(andamento.costanza()), "6 di 7");
    orologio.imposta(aprile(3), 9);
    r.controlla("Costanza il primo giorno", riga(andamento.costanza()), "0 di 1");
    orologio.imposta(aprile(5), 9);
    r.controlla("Costanza il terzo giorno", riga(andamento.costanza()), "2 di 3");
    orologio.imposta(aprile(9), 9);
    r.controlla("Costanza il settimo giorno", riga(andamento.costanza()), "6 di 7");
    orologio.imposta(aprile(12), 9);
    r.controlla("Costanza il 12, con una pagina", riga(andamento.costanza()), "5 di 7");

    r.sezione("Andamento dopo una correzione");
    orologio.imposta(aprile(20), 9);
    abitudini.ripristina(due);
    r.controlla("Ripristinata: cambiano 15 e 16", riga(andamento.mosaico(aprile(1))),
                "..NCCMMIICNNCCCMCNIM>>>>>>>>>>");
    segni.tocca(uno, aprile(12));
    segni.tocca(uno, aprile(5));
    diario.salva(aprile(1), std::nullopt, "prima");
    r.controlla("Corretti 5 e 12, pagina il 1°", riga(andamento.mosaico(aprile(1))),
                "CNNCNMMIICNCCCCMCNIM>>>>>>>>>>");
}

// Un giorno di cura alla volta, da maggio 2024, fino a vedere tutti gli stadi.
void provaCrescita(Resoconto &r, Archivio &archivio)
{
    const Data inizio = *Data::crea(2024, 5, 1);
    OrologioManuale orologio(inizio, 9);
    ServizioAbitudini abitudini(archivio, orologio);
    ServizioSegni segni(archivio, orologio);
    ServizioDiario diario(archivio, orologio);
    ServizioBloom bloom(archivio, orologio);

    r.sezione("Stadi di Bloom, 60 giorni inventati");
    r.controlla("App mai usata", nome(bloom.stadio()), "seme");
    abitudini.aggiungi("Uno", TipoAbitudine::DaFare, "poco");
    abitudini.aggiungi("Due", TipoAbitudine::DaFare, "");
    const std::vector<Abitudine> create = abitudini.inUso();
    if (create.size() != 2) {
        r.controlla("Numero di abitudini", std::to_string(create.size()), "2");
        return;
    }
    const Id uno = create[0].id;
    const Id due = create[1].id;

    // A rotazione: due segni, solo il minimo, solo il diario, segno e diario insieme.
    std::string passaggi;
    Stadio ultimo = Stadio::Seme;
    for (int fatti = 1; fatti <= 60; ++fatti) {
        const Data giorno = inizio.piuGiorni(fatti - 1);
        orologio.imposta(giorno, 9);
        if (fatti % 4 == 1)
            segni.tocca(due, giorno);
        if (fatti % 4 != 3)
            segni.imposta(uno, giorno, StatoSegno::Minimo);
        if (fatti % 4 == 3 || fatti % 4 == 0)
            diario.salva(giorno, Umore::Serena, "");
        if (const Stadio stadio = bloom.stadio(); stadio != ultimo) {
            passaggi += (passaggi.empty() ? "" : ", ") + std::to_string(fatti) + " " + nome(stadio);
            ultimo = stadio;
        }
    }
    r.controlla("Passaggi", passaggi,
                "1 germoglio, 3 prime foglie, 7 foglie nuove, 14 piantina, 30 in fiore, 60 piena fioritura");
    r.controlla("Passi dopo 60 giorni", std::to_string(bloom.passi()), "60");

    r.sezione("Bloom non torna indietro");
    const Data ultimoGiorno = inizio.piuGiorni(59);
    for (int fa = 0; fa < 4; ++fa) {
        const Data giorno = ultimoGiorno.piuGiorni(-fa);
        segni.imposta(uno, giorno, std::nullopt);
        segni.imposta(due, giorno, std::nullopt);
        diario.salva(giorno, std::nullopt, "");
    }
    r.controlla("Tolti quattro giorni", std::to_string(bloom.passi()), "60");
    abitudini.archivia(uno);
    r.controlla("Archiviata un'abitudine", std::to_string(bloom.passi()), "60");
    for (int dopo = 1; dopo <= 4; ++dopo) {
        orologio.imposta(ultimoGiorno.piuGiorni(dopo), 9);
        segni.tocca(due, ultimoGiorno.piuGiorni(dopo));
    }
    r.controlla("Quattro giorni nuovi pareggiano", std::to_string(bloom.passi()), "60");
    segni.tocca(due, ultimoGiorno);
    r.controlla("Il giorno dopo ancora fa crescere", std::to_string(bloom.passi()), "61");
}

// Chi usava l'app prima degli stadi: il massimo è zero e c'è già uno storico.
void provaStorico(Resoconto &r, Archivio &archivio)
{
    const Data oggi = *Data::crea(2024, 6, 20);
    OrologioManuale orologio(oggi, 9);
    ServizioDiario diario(archivio, orologio);
    ServizioBloom bloom(archivio, orologio);

    r.sezione("Bloom con uno storico già presente");
    simulaGiorniDiCura(archivio, oggi, 29);
    r.controlla("Massimo prima", std::to_string(archivio.bloom().passiMassimi()), "0");
    r.controlla("29 giorni fino a ieri", nome(bloom.stadio()), "piantina");
    r.controlla("Massimo salvato", std::to_string(archivio.bloom().passiMassimi()), "29");
    orologio.imposta(oggi.piuGiorni(-10), 9);
    r.controlla("Orologio spostato indietro", std::to_string(bloom.passi()), "29");
    orologio.imposta(oggi, 9);
    archivio.diario().salva({oggi.piuGiorni(1), std::nullopt, "domani", ""});
    r.controlla("Un giorno futuro non conta", std::to_string(bloom.passi()), "29");
    diario.salva(oggi, std::nullopt, std::string(100, ' ') + "testo dopo molti spazi");
    r.controlla("Una pagina oggi: il fiore", nome(bloom.stadio()), "in fiore");
}

} // namespace

ServizioProvaCalcoli::Esito ServizioProvaCalcoli::esegui()
{
    Resoconto r;
    const std::unique_ptr<Archivio> archivio = m_creaArchivioVuoto();
    const Data giorno1 = *Data::crea(2024, 2, 28);
    const Data giorno2 = giorno1.piuGiorni(1);
    const Data giorno3 = giorno1.piuGiorni(2);
    OrologioManuale orologio(giorno1, 9);
    ServizioAbitudini abitudini(*archivio, orologio);
    ServizioSegni segni(*archivio, orologio);

    r.sezione("Date");
    r.controlla("Giorno dopo il 28 febbraio 2024", giorno2.iso(), "2024-02-29");
    r.controlla("Due giorni dopo", giorno3.iso(), "2024-03-01");
    r.controlla("29 febbraio 2023 valido", siNo(Data::daIso("2023-02-29").has_value()), "no");

    r.sezione("Creazione");
    r.controlla("App vuota", riga(segni, giorno1), "nessuna");
    r.controlla("Nome di soli spazi accettato", siNo(abitudini.aggiungi("  ", TipoAbitudine::DaFare, "").empty()), "no");
    abitudini.aggiungi(" Uno ", TipoAbitudine::DaFare, "poco");
    abitudini.aggiungi("Due", TipoAbitudine::DaFare, "  ");
    abitudini.aggiungi("Tre", TipoAbitudine::DaEvitare, "poco");
    r.controlla("Tre abitudini create", riga(segni, giorno1), "Uno=-, Due=-, Tre=-");
    r.controlla("Attive il giorno prima della creazione", riga(segni, giorno1.piuGiorni(-1)), "nessuna");

    const std::vector<Abitudine> create = abitudini.inUso();
    if (create.size() != 3) {
        r.controlla("Numero di abitudini", std::to_string(create.size()), "3");
        return r.concludi();
    }
    const Id uno = create[0].id;
    const Id due = create[1].id;
    const Id tre = create[2].id;

    r.sezione("Stati");
    r.controlla("Minimo con descrizione", siNo(segni.imposta(uno, giorno1, StatoSegno::Minimo)), "sì");
    r.controlla("Minimo senza descrizione", siNo(segni.imposta(due, giorno1, StatoSegno::Minimo)), "no");
    r.controlla("Minimo su una da evitare", siNo(segni.imposta(tre, giorno1, StatoSegno::Minimo)), "no");
    r.controlla("Dopo le prove", riga(segni, giorno1), "Uno=minimo, Due=-, Tre=-");
    segni.tocca(uno, giorno1);
    segni.tocca(due, giorno1);
    r.controlla("Tocco su minimo e su non segnato", riga(segni, giorno1), "Uno=fatto, Due=fatto, Tre=-");
    segni.tocca(due, giorno1);
    r.controlla("Tocco su fatto", riga(segni, giorno1), "Uno=fatto, Due=-, Tre=-");

    r.sezione("Cambio di giorno");
    r.controlla("Segnare domani", siNo(segni.tocca(uno, giorno2)), "no");
    orologio.imposta(giorno2, 9);
    r.controlla("Il giorno nuovo è vuoto", riga(segni, giorno2), "Uno=-, Due=-, Tre=-");
    r.controlla("Segnare ieri", siNo(segni.tocca(tre, giorno1)), "sì");
    r.controlla("Ieri", riga(segni, giorno1), "Uno=fatto, Due=-, Tre=fatto");

    r.sezione("Ordine, archivio e ripristino");
    abitudini.sposta(tre, -1);
    abitudini.sposta(uno, -1);
    r.controlla("Tre sale, Uno era già in cima", riga(segni, giorno2), "Uno=-, Tre=-, Due=-");
    segni.tocca(uno, giorno2);
    abitudini.archivia(uno);
    r.controlla("Archiviata oggi", riga(segni, giorno2), "Tre=-, Due=-");
    r.controlla("Ieri era ancora attiva", riga(segni, giorno1), "Uno=fatto, Tre=fatto, Due=-");
    r.controlla("Segnare un'archiviata", siNo(segni.tocca(uno, giorno2)), "no");
    orologio.imposta(giorno3, 9);
    abitudini.ripristina(uno);
    r.controlla("Ripristinata, in fondo", riga(segni, giorno3), "Tre=-, Due=-, Uno=-");
    r.controlla("Di nuovo attiva nei giorni in archivio", riga(segni, giorno2), "Tre=-, Due=-, Uno=fatto");

    r.sezione("Modifica");
    segni.imposta(uno, giorno3, StatoSegno::Minimo);
    abitudini.modifica(uno, "Uno bis", "", {});
    r.controlla("Senza più minimo, il segno resta", riga(segni, giorno3), "Tre=-, Due=-, Uno bis=minimo");
    r.controlla("Nomi doppi accettati", siNo(abitudini.modifica(due, "Tre", "", {}).empty()), "sì");

    r.sezione("Fine della giornata, alle 3");
    orologio.imposta(giorno3, 2);
    r.controlla("Ore 2 del 1° marzo", orologio.oggi().iso(), "2024-02-29");
    orologio.imposta(giorno3, 3);
    r.controlla("Ore 3 del 1° marzo", orologio.oggi().iso(), "2024-03-01");
    r.controlla("Istante", Istante{giorno3, 9, 5, 0}.iso(), "2024-03-01T09:05:00");

    r.sezione("Diario");
    ServizioDiario diario(*archivio, orologio);
    const std::string conSpazi = "  Prima riga\n\nseconda, così \n";
    r.controlla("Pagina mai scritta valida", siNo(diario.pagina(giorno3).valida()), "no");
    diario.salva(giorno1, std::nullopt, conSpazi);
    r.controlla("Il testo si conserva com'è", siNo(diario.pagina(giorno1).testo == conSpazi), "sì");
    diario.salva(giorno1, std::nullopt, "uno");
    diario.salva(giorno2, Umore::CosiCosi, "");
    diario.salva(giorno3, Umore::Serena, "tre");
    r.controlla("Passate, senza oggi", elenco(diario.passate()), "2024-02-29 cosi_cosi [], 2024-02-28 - [uno]");
    r.controlla("Scritta il", diario.pagina(giorno3).aggiornataIl, "2024-03-01T03:00:00");
    r.controlla("Scrivere domani", siNo(diario.salva(giorno3.piuGiorni(1), std::nullopt, "no")), "no");
    diario.salva(giorno1, Umore::Pesante, "uno bis");
    diario.salva(giorno2, std::nullopt, " \n\t\xC2\xA0");
    r.controlla("Modificata una, svuotata l'altra", elenco(diario.passate()), "2024-02-28 pesante [uno bis]");
    r.controlla("La pagina svuotata è stata tolta", siNo(archivio->diario().delGiorno(giorno2).has_value()), "no");

    r.sezione("Accoglienza");
    constexpr std::pair<int, std::string_view> ore[] = {{4, "sera"}, {5, "mattina"}, {11, "mattina"},
                                                        {12, "pomeriggio"}, {17, "pomeriggio"}, {18, "sera"}};
    for (const auto &[ora, atteso] : ore)
        r.controlla("Ore " + std::to_string(ora), nome(momentoDelGiorno(ora)), atteso);
    r.controlla("0 abitudini", nome(giornata(0, 0)), "senza abitudini");
    r.controlla("0 segni su 3", nome(giornata(3, 0)), "nessun segno");
    r.controlla("2 segni su 3", nome(giornata(3, 2)), "qualche segno");
    r.controlla("3 segni su 3", nome(giornata(3, 3)), "tutto segnato");

    // In un archivio a parte: il primo utilizzo dipende da tutto il contenuto.
    const std::unique_ptr<Archivio> archivioAndamento = m_creaArchivioVuoto();
    provaAndamento(r, *archivioAndamento);
    const std::unique_ptr<Archivio> archivioCrescita = m_creaArchivioVuoto();
    provaCrescita(r, *archivioCrescita);
    const std::unique_ptr<Archivio> archivioStorico = m_creaArchivioVuoto();
    provaStorico(r, *archivioStorico);

    return r.concludi();
}

} // namespace bloom
