#include "dati/orologiosistema.h"

namespace bloom {

OrologioDiSistema::OrologioDiSistema(const QDateTime &partenza)
    : m_scartoSecondi(QDateTime::currentDateTime().secsTo(partenza))
{
}

Istante OrologioDiSistema::adesso() const
{
    // Una sola lettura: data e ora separate potrebbero stare a cavallo della mezzanotte.
    const QDateTime adesso = QDateTime::currentDateTime().addSecs(m_scartoSecondi);
    const QDate data = adesso.date();
    const QTime ora = adesso.time();
    return {Data::crea(data.year(), data.month(), data.day()).value_or(Data()), ora.hour(), ora.minute(), ora.second()};
}

} // namespace bloom
