#include <QFontDatabase>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QStyleHints>
#include <QtDebug>

#ifdef Q_OS_ANDROID
#include <QtCore/qnativeinterface.h>
#endif

namespace {

// Toglie la schermata di avvio dopo il primo fotogramma, per non mostrare uno schermo vuoto.
void nascondiSplashAndroid(const QQmlApplicationEngine &motore)
{
#ifdef Q_OS_ANDROID
    if (const QList<QObject *> oggetti = motore.rootObjects(); !oggetti.isEmpty()) {
        if (auto *finestra = qobject_cast<QQuickWindow *>(oggetti.constFirst())) {
            QObject::connect(
                finestra, &QQuickWindow::frameSwapped, finestra,
                [] { QNativeInterface::QAndroidApplication::hideSplashScreen(250); },
                static_cast<Qt::ConnectionType>(Qt::QueuedConnection | Qt::SingleShotConnection));
            return;
        }
    }
    QNativeInterface::QAndroidApplication::hideSplashScreen(250);
#else
    Q_UNUSED(motore)
#endif
}

} // namespace

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Bloom"));
    QGuiApplication::setApplicationVersion(QStringLiteral(BLOOM_VERSIONE));
    QLocale::setDefault(QLocale(QLocale::Italian, QLocale::Italy));
    QQuickStyle::setStyle(QStringLiteral("Material"));
    // Solo tema chiaro: quello scuro si definisce nella tappa 7.
    QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Light);

    if (QFontDatabase::addApplicationFont(QStringLiteral(":/qt/qml/Bloom/font/Nunito.ttf")) < 0)
        qWarning() << "Font Nunito non caricato: si usa quello di sistema.";

    QQmlApplicationEngine motore;
    QObject::connect(
        &motore, &QQmlApplicationEngine::objectCreationFailed,
        &app, [] { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    motore.loadFromModule("Bloom", "Main");
    nascondiSplashAndroid(motore);

    return QGuiApplication::exec();
}
