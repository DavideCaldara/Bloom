#include "viewmodel/modelloabitudini.h"

#include <algorithm>
#include <utility>

namespace bloom {

int ModelloAbitudini::rowCount(const QModelIndex &genitore) const
{
    return genitore.isValid() ? 0 : static_cast<int>(m_righe.size());
}

QVariant ModelloAbitudini::data(const QModelIndex &indice, int ruolo) const
{
    if (!checkIndex(indice, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid))
        return {};
    const Riga &riga = m_righe[static_cast<std::size_t>(indice.row())];
    switch (ruolo) {
    case RuoloId: return riga.id;
    case RuoloNome: return riga.nome;
    case RuoloDettaglio: return riga.dettaglio;
    case RuoloStato: return static_cast<int>(riga.stato);
    case RuoloDaEvitare: return riga.daEvitare;
    case RuoloDescrizioneMinimo: return riga.descrizioneMinimo;
    case RuoloColore: return riga.colore;
    case RuoloIcona: return riga.icona;
    default: return {};
    }
}

QHash<int, QByteArray> ModelloAbitudini::roleNames() const
{
    return {
        {RuoloId, "abitudineId"},
        {RuoloNome, "nome"},
        {RuoloDettaglio, "dettaglio"},
        {RuoloStato, "stato"},
        {RuoloDaEvitare, "daEvitare"},
        {RuoloDescrizioneMinimo, "descrizioneMinimo"},
        {RuoloColore, "colore"},
        {RuoloIcona, "icona"},
    };
}

void ModelloAbitudini::imposta(std::vector<Riga> righe)
{
    for (std::size_t i = m_righe.size(); i-- > 0;) {
        if (std::ranges::find(righe, m_righe[i].id, &Riga::id) != righe.end())
            continue;
        beginRemoveRows({}, static_cast<int>(i), static_cast<int>(i));
        m_righe.erase(m_righe.begin() + static_cast<std::ptrdiff_t>(i));
        endRemoveRows();
    }
    // Da qui le righe rimaste ci sono tutte nel nuovo elenco: si sistema una posizione per volta.
    for (std::size_t i = 0; i < righe.size(); ++i) {
        const int posizione = static_cast<int>(i);
        const auto qui = m_righe.begin() + static_cast<std::ptrdiff_t>(i);
        const auto trovata = std::ranges::find(qui, m_righe.end(), righe[i].id, &Riga::id);
        if (trovata == m_righe.end()) {
            beginInsertRows({}, posizione, posizione);
            m_righe.insert(qui, std::move(righe[i]));
            endInsertRows();
            continue;
        }
        if (trovata != qui) {
            const int origine = static_cast<int>(trovata - m_righe.begin());
            beginMoveRows({}, origine, origine, {}, posizione);
            std::rotate(qui, trovata, trovata + 1);
            endMoveRows();
        }
        if (righe[i] == m_righe[i])
            continue;
        m_righe[i] = std::move(righe[i]);
        emit dataChanged(index(posizione), index(posizione));
    }
}

ModelloAbitudini::Riga ModelloAbitudini::rigaBase(const Abitudine &abitudine)
{
    Riga riga;
    riga.id = abitudine.id;
    riga.nome = QString::fromStdString(abitudine.nome);
    riga.colore = QString::fromStdString(abitudine.aspetto.colore);
    riga.icona = QString::fromStdString(abitudine.aspetto.icona);
    return riga;
}

ModelloAbitudini::Riga ModelloAbitudini::rigaDelGiorno(const AbitudineDelGiorno &a)
{
    Riga riga = rigaBase(a.abitudine);
    riga.daEvitare = a.abitudine.tipo == TipoAbitudine::DaEvitare;
    riga.descrizioneMinimo = QString::fromStdString(a.abitudine.descrizioneMinimo.value_or(std::string()));
    riga.stato = stato(a.stato);
    if (riga.stato == Fatto)
        riga.dettaglio = riga.daEvitare ? tr("Riuscito") : tr("Fatto");
    else if (riga.stato == Minimo)
        riga.dettaglio = tr("Fatto al minimo");
    else if (riga.daEvitare)
        riga.dettaglio = tr("Da evitare");
    else if (!riga.descrizioneMinimo.isEmpty())
        riga.dettaglio = tr("Al minimo: %1").arg(riga.descrizioneMinimo);
    return riga;
}

ModelloAbitudini::Stato ModelloAbitudini::stato(std::optional<StatoSegno> segno)
{
    if (!segno)
        return NonSegnato;
    return *segno == StatoSegno::Fatto ? Fatto : Minimo;
}

std::optional<StatoSegno> ModelloAbitudini::segno(Stato stato)
{
    switch (stato) {
    case Fatto: return StatoSegno::Fatto;
    case Minimo: return StatoSegno::Minimo;
    case NonSegnato: break;
    }
    return std::nullopt;
}

} // namespace bloom
