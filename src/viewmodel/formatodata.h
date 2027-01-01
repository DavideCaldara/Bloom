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

// «Gennaio 2027».
inline QString meseEsteso(const Data &data)
{
    QString testo = QLocale().toString(QDate(data.anno(), data.mese(), 1), QStringLiteral("MMMM yyyy"));
    testo[0] = testo[0].toUpper();
    return testo;
}

} // namespace bloom
