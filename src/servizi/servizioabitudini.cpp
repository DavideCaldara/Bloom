#include "servizi/servizioabitudini.h"

#include <algorithm>
#include <optional>
#include <string_view>
#include <utility>

namespace bloom {

namespace {

std::string senzaSpaziAiLati(std::string_view testo)
{
    constexpr std::string_view spazi = " \t\r\n";
    const std::size_t inizio = testo.find_first_not_of(spazi);
    if (inizio == std::string_view::npos)
        return {};
    return std::string(testo.substr(inizio, testo.find_last_not_of(spazi) - inizio + 1));
}

// Applica nome e minimo; restituisce il messaggio se il nome manca.
std::string compila(Abitudine &abitudine, const std::string &nome, const std::string &descrizioneMinimo)
{
    abitudine.nome = senzaSpaziAiLati(nome);
    if (abitudine.nome.empty())
        return "Scrivi un nome per l'abitudine.";
    const std::string minimo = senzaSpaziAiLati(descrizioneMinimo);
    abitudine.descrizioneMinimo.reset();
    if (abitudine.tipo == TipoAbitudine::DaFare && !minimo.empty())
        abitudine.descrizioneMinimo = minimo;
    return {};
}

} // namespace

std::vector<Abitudine> ServizioAbitudini::elenco(bool archiviate)
{
    std::vector<Abitudine> abitudini = m_archivio.abitudini().tutte();
    std::erase_if(abitudini, [archiviate](const Abitudine &a) { return a.archiviata() != archiviate; });
    return abitudini;
}

std::vector<Abitudine> ServizioAbitudini::inUso()
{
    return elenco(false);
}

std::vector<Abitudine> ServizioAbitudini::archiviate()
{
    return elenco(true);
}

int ServizioAbitudini::ultimoOrdine()
{
    int ultimo = 0;
    for (const Abitudine &a : m_archivio.abitudini().tutte())
        ultimo = std::max(ultimo, a.ordine);
    return ultimo;
}

std::string ServizioAbitudini::aggiungi(const std::string &nome, TipoAbitudine tipo, const std::string &descrizioneMinimo,
                                        const AspettoAbitudine &aspetto)
{
    Abitudine abitudine;
    abitudine.tipo = tipo;
    if (std::string errore = compila(abitudine, nome, descrizioneMinimo); !errore.empty())
        return errore;
    abitudine.aspetto = aspetto;
    abitudine.ordine = ultimoOrdine() + 1;
    abitudine.creataIl = m_orologio.oggi();
    m_archivio.abitudini().inserisci(abitudine);
    return {};
}

std::string ServizioAbitudini::modifica(Id id, const std::string &nome, const std::string &descrizioneMinimo,
                                        const AspettoAbitudine &aspetto)
{
    std::optional<Abitudine> abitudine = m_archivio.abitudini().perId(id);
    if (!abitudine)
        return "Questa abitudine non c'è più.";
    if (std::string errore = compila(*abitudine, nome, descrizioneMinimo); !errore.empty())
        return errore;
    abitudine->aspetto = aspetto;
    m_archivio.abitudini().aggiorna(*abitudine);
    return {};
}

void ServizioAbitudini::sposta(Id id, int verso)
{
    std::vector<Abitudine> abitudini = inUso();
    const auto posizione = std::ranges::find(abitudini, id, &Abitudine::id);
    if (posizione == abitudini.end() || (verso < 0 && posizione == abitudini.begin())
        || (verso >= 0 && posizione + 1 == abitudini.end()))
        return;
    Abitudine &prima = *posizione;
    Abitudine &seconda = verso < 0 ? *(posizione - 1) : *(posizione + 1);
    std::swap(prima.ordine, seconda.ordine);
    m_archivio.inTransazione([&] {
        m_archivio.abitudini().aggiorna(prima);
        m_archivio.abitudini().aggiorna(seconda);
    });
}

void ServizioAbitudini::archivia(Id id)
{
    std::optional<Abitudine> abitudine = m_archivio.abitudini().perId(id);
    if (!abitudine || abitudine->archiviata())
        return;
    abitudine->archiviataIl = m_orologio.oggi();
    m_archivio.abitudini().aggiorna(*abitudine);
}

void ServizioAbitudini::ripristina(Id id)
{
    std::optional<Abitudine> abitudine = m_archivio.abitudini().perId(id);
    if (!abitudine || !abitudine->archiviata())
        return;
    abitudine->archiviataIl.reset();
    abitudine->ordine = ultimoOrdine() + 1;
    m_archivio.abitudini().aggiorna(*abitudine);
}

} // namespace bloom
