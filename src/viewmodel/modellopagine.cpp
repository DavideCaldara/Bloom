#include "viewmodel/modellopagine.h"

#include <utility>

namespace bloom {

int ModelloPagine::rowCount(const QModelIndex &genitore) const
{
    return genitore.isValid() ? 0 : static_cast<int>(m_righe.size());
}

QVariant ModelloPagine::data(const QModelIndex &indice, int ruolo) const
{
    if (!checkIndex(indice, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid))
        return {};
    const Riga &riga = m_righe[static_cast<std::size_t>(indice.row())];
    switch (ruolo) {
    case RuoloGiorno: return riga.giorno;
    case RuoloTitolo: return riga.titolo;
    case RuoloUmore: return static_cast<int>(riga.umore);
    case RuoloNomeUmore: return riga.nomeUmore;
    case RuoloInizio: return riga.inizio;
    default: return {};
    }
}

QHash<int, QByteArray> ModelloPagine::roleNames() const
{
    return {
        {RuoloGiorno, "giorno"},
        {RuoloTitolo, "titolo"},
        {RuoloUmore, "umore"},
        {RuoloNomeUmore, "nomeUmore"},
        {RuoloInizio, "inizio"},
    };
}

void ModelloPagine::imposta(std::vector<Riga> righe)
{
    if (righe.size() != m_righe.size()) {
        beginResetModel();
        m_righe = std::move(righe);
        endResetModel();
        return;
    }
    for (std::size_t i = 0; i < righe.size(); ++i) {
        if (righe[i] == m_righe[i])
            continue;
        m_righe[i] = std::move(righe[i]);
        const QModelIndex indice = index(static_cast<int>(i));
        emit dataChanged(indice, indice);
    }
}

} // namespace bloom
