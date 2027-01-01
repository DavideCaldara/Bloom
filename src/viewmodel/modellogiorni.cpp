#include "viewmodel/modellogiorni.h"

#include <algorithm>
#include <utility>

namespace bloom {

int ModelloGiorni::rowCount(const QModelIndex &genitore) const
{
    return genitore.isValid() ? 0 : static_cast<int>(m_righe.size());
}

QVariant ModelloGiorni::data(const QModelIndex &indice, int ruolo) const
{
    if (!checkIndex(indice, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid))
        return {};
    const Riga &riga = m_righe[static_cast<std::size_t>(indice.row())];
    switch (ruolo) {
    case RuoloGiorno: return riga.giorno;
    case RuoloNumero: return riga.numero;
    case RuoloColonna: return riga.colonna;
    case RuoloSettimana: return riga.settimana;
    case RuoloAspetto: return static_cast<int>(riga.aspetto);
    case RuoloModificabile: return riga.modificabile;
    case RuoloDescrizione: return riga.descrizione;
    default: return {};
    }
}

QHash<int, QByteArray> ModelloGiorni::roleNames() const
{
    return {
        {RuoloGiorno, "giorno"},
        {RuoloNumero, "numero"},
        {RuoloColonna, "colonna"},
        {RuoloSettimana, "settimana"},
        {RuoloAspetto, "aspetto"},
        {RuoloModificabile, "modificabile"},
        {RuoloDescrizione, "descrizione"},
    };
}

void ModelloGiorni::imposta(std::vector<Riga> righe)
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

ModelloGiorni::Aspetto ModelloGiorni::aspetto(const QString &giorno) const
{
    const auto riga = std::ranges::find(m_righe, giorno, &Riga::giorno);
    return riga == m_righe.end() ? FuoriStorico : riga->aspetto;
}

} // namespace bloom
