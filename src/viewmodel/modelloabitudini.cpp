#include "viewmodel/modelloabitudini.h"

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
    };
}

void ModelloAbitudini::imposta(std::vector<Riga> righe)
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
