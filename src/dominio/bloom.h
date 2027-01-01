#pragma once

namespace bloom {

// Stadi di Bloom, dal più piccolo. L'ordine conta: i disegni in QML usano lo stesso indice.
enum class Stadio { Seme, Germoglio, PrimeFoglie, FoglieNuove, Piantina, InFiore, PienaFioritura };

// Lo stadio raggiunto con quei passi.
Stadio stadioPerPassi(int passi);

} // namespace bloom
