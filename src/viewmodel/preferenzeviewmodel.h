#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace bloom {

// Preferenze dell'interfaccia, ricordate in un file accanto al database: così
// restano fuori dal backup e dallo schema.
class PreferenzeViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    Q_PROPERTY(Tema tema READ tema WRITE setTema NOTIFY temaCambiato)

public:
    enum Tema { ComeIlTelefono, Chiaro, Scuro };
    Q_ENUM(Tema)

    // Legge la scelta salvata e la applica subito.
    explicit PreferenzeViewModel(const QString &percorsoDatabase, QObject *parent = nullptr);

    Tema tema() const { return m_tema; }
    void setTema(Tema tema);

    // Applica un tema senza salvarlo («--tema», per lo sviluppo).
    void applicaPerProva(Tema tema);

signals:
    void temaCambiato();

private:
    void applica(Tema tema);

    QString m_percorso;
    Tema m_tema = ComeIlTelefono;
};

} // namespace bloom
