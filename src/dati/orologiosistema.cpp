#include "dati/orologiosistema.h"

#include <QDate>
#include <QTime>

namespace bloom {

Data OrologioDiSistema::oggi() const
{
    const QDate oggi = QDate::currentDate();
    return Data::crea(oggi.year(), oggi.month(), oggi.day()).value_or(Data());
}

int OrologioDiSistema::ora() const
{
    return QTime::currentTime().hour();
}

} // namespace bloom
