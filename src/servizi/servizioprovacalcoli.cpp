#include "servizi/servizioprovacalcoli.h"

#include "dominio/accoglienza.h"
#include "servizi/servizioabitudini.h"
#include "servizi/serviziodiario.h"
#include "servizi/serviziosegni.h"

#include <string_view>
#include <utility>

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
    abitudini.modifica(uno, "Uno bis", "");
    r.controlla("Senza più minimo, il segno resta", riga(segni, giorno3), "Tre=-, Due=-, Uno bis=minimo");
    r.controlla("Nomi doppi accettati", siNo(abitudini.modifica(due, "Tre", "").empty()), "sì");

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

    return r.concludi();
}

} // namespace bloom
