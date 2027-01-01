#pragma once

#include "servizi/serviziosegni.h"

#include <QAbstractListModel>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include <optional>
#include <vector>

namespace bloom {

// Elenco di abitudini per le liste in QML. Ogni riga segue la sua abitudine: si
// toglie, si aggiunge o si sposta solo ciò che cambia, così le animazioni continuano.
class ModelloAbitudini : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

public:
    enum Stato { NonSegnato, Minimo, Fatto };
    Q_ENUM(Stato)

    struct Riga
    {
        qint64 id = 0;
        QString nome;
        QString dettaglio;
        Stato stato = NonSegnato;
        bool daEvitare = false;
        // Vuota se l'abitudine non ha il minimo.
        QString descrizioneMinimo;
        // Nomi del catalogo in Stile.qml e Icona.qml, vuoti se non scelti.
        QString colore;
        QString icona;

        bool operator==(const Riga &) const = default;
    };

    using QAbstractListModel::QAbstractListModel;

    int rowCount(const QModelIndex &genitore = {}) const override;
    QVariant data(const QModelIndex &indice, int ruolo) const override;
    QHash<int, QByteArray> roleNames() const override;

    void imposta(std::vector<Riga> righe);

    // Parte comune a tutti gli elenchi: id, nome, colore e icona.
    static Riga rigaBase(const Abitudine &abitudine);
    // La riga di un'abitudine con il suo segno in un giorno.
    static Riga rigaDelGiorno(const AbitudineDelGiorno &abitudine);
    static Stato stato(std::optional<StatoSegno> segno);
    static std::optional<StatoSegno> segno(Stato stato);

private:
    enum Ruolo { RuoloId = Qt::UserRole + 1, RuoloNome, RuoloDettaglio, RuoloStato, RuoloDaEvitare, RuoloDescrizioneMinimo,
                 RuoloColore, RuoloIcona };

    std::vector<Riga> m_righe;
};

} // namespace bloom
