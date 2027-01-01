#pragma once

#include "dominio/orologio.h"

#include <QDateTime>

namespace bloom {

// Orologio reale. Il dominio lo riceve come Orologio.
class OrologioDiSistema final : public Orologio
{
public:
    OrologioDiSistema() = default;
    // Parte dall'istante indicato e da lì scorre normalmente («--adesso», solo per lo sviluppo).
    explicit OrologioDiSistema(const QDateTime &partenza);

    Istante adesso() const override;

private:
    qint64 m_scartoSecondi = 0;
};

} // namespace bloom
