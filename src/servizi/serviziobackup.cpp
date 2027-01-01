#include "servizi/serviziobackup.h"

namespace bloom {

std::string ServizioBackup::nomeFile() const
{
    return "bloom-" + m_orologio.oggi().iso() + ".db";
}

} // namespace bloom
