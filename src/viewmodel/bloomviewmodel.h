#pragma once

#include "dominio/bloom.h"

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace bloom {

class ServizioBloom;

// Bloom, la piantina: stadio raggiunto e passaggio a quello nuovo, che si vede in Oggi.
class BloomViewModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Creato dal C++")

    // Gli stadi sono numeri da 0 (seme) a 6 (piena fioritura), come in Piantina.qml.
    Q_PROPERTY(int stadio READ stadio NOTIFY cambiato)
    Q_PROPERTY(QString nome READ nome NOTIFY cambiato)
    // Lo stadio visto in Oggi: resta indietro finché il passaggio non è stato mostrato.
    Q_PROPERTY(int stadioVisto READ stadioVisto NOTIFY cambiato)
    Q_PROPERTY(bool cresciuta READ cresciuta NOTIFY cambiato)
    // Frase del passaggio appena mostrato, altrimenti vuota.
    Q_PROPERTY(QString frase READ frase NOTIFY cambiato)

public:
    explicit BloomViewModel(ServizioBloom &servizio, QObject *parent = nullptr);

    int stadio() const { return static_cast<int>(m_stadio); }
    int stadioVisto() const { return static_cast<int>(m_visto); }
    bool cresciuta() const { return m_visto != m_stadio; }
    QString nome() const;
    QString frase() const;

    // Oggi è sullo schermo: il passaggio si può mostrare.
    Q_INVOKABLE void mostraCrescita();
    // Torna la frase del giorno.
    Q_INVOKABLE void togliFrase();

public slots:
    void aggiorna();

signals:
    void cambiato();

private:
    ServizioBloom &m_servizio;
    Stadio m_stadio = Stadio::Seme;
    Stadio m_visto = Stadio::Seme;
    // Falso finché i passi non sono stati letti: il primo stadio non è una crescita.
    bool m_letto = false;
    bool m_conFrase = false;
};

} // namespace bloom
