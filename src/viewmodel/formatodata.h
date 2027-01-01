#pragma once

#include "dominio/data.h"

#include <QDate>
#include <QLocale>
#include <QString>

namespace bloom {

// «venerdì 1 gennaio», con l'anno se richiesto.
inline QString dataEstesa(const Data &data, bool conAnno = false)
{
    return QLocale().toString(QDate(data.anno(), data.mese(), data.giorno()),
                              conAnno ? QStringLiteral("dddd d MMMM yyyy") : QStringLiteral("dddd d MMMM"));
}

} // namespace bloom
