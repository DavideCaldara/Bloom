#include "viewmodel/preferenzeviewmodel.h"

#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QSettings>
#include <QStyleHints>
#include <QtDebug>

namespace bloom {

namespace {

const QString chiaveTema = QStringLiteral("aspetto/tema");

QString inTesto(PreferenzeViewModel::Tema tema)
{
    switch (tema) {
    case PreferenzeViewModel::Chiaro: return QStringLiteral("chiaro");
    case PreferenzeViewModel::Scuro: return QStringLiteral("scuro");
    case PreferenzeViewModel::ComeIlTelefono: break;
    }
    return QStringLiteral("telefono");
}

// Un valore sconosciuto vale come nessuna scelta.
PreferenzeViewModel::Tema daTesto(const QString &testo)
{
    if (testo == QStringLiteral("chiaro"))
        return PreferenzeViewModel::Chiaro;
    if (testo == QStringLiteral("scuro"))
        return PreferenzeViewModel::Scuro;
    return PreferenzeViewModel::ComeIlTelefono;
}

} // namespace

PreferenzeViewModel::PreferenzeViewModel(const QString &percorsoDatabase, QObject *parent)
    : QObject(parent)
{
    const QFileInfo database(percorsoDatabase);
    m_percorso = database.dir().filePath(database.completeBaseName() + QStringLiteral("-preferenze.ini"));
    applica(daTesto(QSettings(m_percorso, QSettings::IniFormat).value(chiaveTema).toString()));
}

void PreferenzeViewModel::setTema(Tema tema)
{
    if (tema == m_tema)
        return;
    applica(tema);
    QSettings file(m_percorso, QSettings::IniFormat);
    file.setValue(chiaveTema, inTesto(tema));
    file.sync();
    if (file.status() != QSettings::NoError)
        qWarning() << "Tema non salvato: vale solo fino alla chiusura.";
}

void PreferenzeViewModel::applicaPerProva(Tema tema)
{
    applica(tema);
}

void PreferenzeViewModel::applica(Tema tema)
{
    // Unknown: si segue il tema del telefono.
    QGuiApplication::styleHints()->setColorScheme(tema == Chiaro  ? Qt::ColorScheme::Light
                                                  : tema == Scuro ? Qt::ColorScheme::Dark
                                                                  : Qt::ColorScheme::Unknown);
    if (tema == m_tema)
        return;
    m_tema = tema;
    emit temaCambiato();
}

} // namespace bloom
