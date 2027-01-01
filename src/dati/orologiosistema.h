#pragma once

#include "dominio/orologio.h"

namespace bloom {

// Orologio reale. Il dominio lo riceve come Orologio.
class OrologioDiSistema final : public Orologio
{
public:
    Data oggi() const override;
    int ora() const override;
};

} // namespace bloom
