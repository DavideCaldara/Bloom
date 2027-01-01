#pragma once

#include "viewmodel/paginadiarioviewmodel.h"

#include <QAbstractListModel>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include <vector>

namespace bloom {

// Elenco delle pagine passate per la lista in QML.
class ModelloPagine : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

public:
    struct Riga
    {
        // «AAAA-MM-GG»: identifica la pagina.
        QString giorno;
        QString titolo;
        PaginaDiarioViewModel::UmoreScelto umore = PaginaDiarioViewModel::Nessuno;
        QString nomeUmore;
        // Prime parole del testo, vuoto se c'è solo l'umore.
        QString inizio;

        bool operator==(const Riga &) const = default;
    };

    using QAbstractListModel::QAbstractListModel;

    int rowCount(const QModelIndex &genitore = {}) const override;
    QVariant data(const QModelIndex &indice, int ruolo) const override;
    QHash<int, QByteArray> roleNames() const override;

    // A parità di righe aggiorna solo quelle diverse, così la lista non perde la posizione.
    void imposta(std::vector<Riga> righe);

private:
    enum Ruolo { RuoloGiorno = Qt::UserRole + 1, RuoloTitolo, RuoloUmore, RuoloNomeUmore, RuoloInizio };

    std::vector<Riga> m_righe;
};

} // namespace bloom
