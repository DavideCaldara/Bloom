#include "dominio/bloom.h"

#include <algorithm>
#include <iterator>

namespace bloom {

namespace {

// Passi a cui comincia ogni stadio dopo il seme.
constexpr int soglie[] = {1, 3, 7, 14, 30, 60};

} // namespace

Stadio stadioPerPassi(int passi)
{
    const auto raggiunte = std::ranges::upper_bound(soglie, passi) - std::begin(soglie);
    return static_cast<Stadio>(raggiunte);
}

} // namespace bloom
