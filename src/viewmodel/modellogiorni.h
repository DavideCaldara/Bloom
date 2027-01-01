#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include <vector>

namespace bloom {

// I giorni di un mese, per il mosaico e per il calendario di un'abitudine.
class ModelloGiorni : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

public:
    // Come si disegna un giorno. Neutro, Chiaro, Medio e Intenso sono del mosaico,
    // gli ultimi tre del calendario di un'abitudine.
    enum Aspetto { FuoriStorico, Futuro, Neutro, Chiaro, Medio, Intenso, NonSegnato, Minimo, Fatto };
    Q_ENUM(Aspetto)

    struct Riga
    {
        // «AAAA-MM-GG»: identifica il giorno.
        QString giorno;
        int numero = 0;
        // Posizione nella griglia, da zero; la prima colonna è il lunedì.
        int colonna = 0;
        int settimana = 0;
        Aspetto aspetto = Neutro;
        bool modificabile = false;
        // Data e stato a parole, per i lettori di schermo.
        QString descrizione;

        bool operator==(const Riga &) const = default;
    };

    using QAbstractListModel::QAbstractListModel;

    int rowCount(const QModelIndex &genitore = {}) const override;
    QVariant data(const QModelIndex &indice, int ruolo) const override;
    QHash<int, QByteArray> roleNames() const override;

    void imposta(std::vector<Riga> righe);
    // Righe della griglia occupate dal mese.
    int settimane() const { return m_righe.empty() ? 0 : m_righe.back().settimana + 1; }
    // L'aspetto di un giorno; fuori storico se non c'è.
    Aspetto aspetto(const QString &giorno) const;

private:
    enum Ruolo { RuoloGiorno = Qt::UserRole + 1, RuoloNumero, RuoloColonna, RuoloSettimana, RuoloAspetto,
                 RuoloModificabile, RuoloDescrizione };

    std::vector<Riga> m_righe;
};

} // namespace bloom
