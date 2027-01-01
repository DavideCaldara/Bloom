#include "viewmodel/oggiviewmodel.h"

#include "dominio/orologio.h"
#include "servizi/serviziosegni.h"

#include <QDate>
#include <QLocale>

#include <chrono>
#include <exception>
#include <optional>
#include <utility>

namespace bloom {

OggiViewModel::OggiViewModel(ServizioSegni &servizio, const Orologio &orologio, QObject *parent)
    : QObject(parent)
    , m_servizio(servizio)
    , m_orologio(orologio)
{
    connect(&m_timer, &QTimer::timeout, this, &OggiViewModel::controllaOrologio);
    m_timer.start(std::chrono::seconds(30));
    aggiorna();
}

QString OggiViewModel::saluto() const
{
    switch (m_momento) {
    case MomentoGiorno::Mattina: return tr("Buongiorno");
    case MomentoGiorno::Pomeriggio: return tr("Buon pomeriggio");
    case MomentoGiorno::Sera: break;
    }
    return tr("Buonasera");
}

QString OggiViewModel::data() const
{
    return QLocale().toString(QDate(m_giorno.anno(), m_giorno.mese(), m_giorno.giorno()), QStringLiteral("dddd d MMMM"));
}

QString OggiViewModel::frase() const
{
    switch (m_giornata) {
    case Giornata::SenzaAbitudini: return tr("Ciao, sono Bloom. Cominciamo con calma.");
    case Giornata::NessunSegno: return tr("Sono qui, senza fretta.");
    case Giornata::QualcheSegno: return tr("Un po' di cura c'è già.");
    case Giornata::TuttoSegnato: break;
    }
    return tr("Che bella giornata di cura.");
}

// Il segno va al giorno mostrato, anche se nel frattempo è passata la mezzanotte.
void OggiViewModel::tocca(qint64 id)
{
    esegui([&] { m_servizio.tocca(id, m_giorno); });
}

void OggiViewModel::imposta(qint64 id, ModelloAbitudini::Stato stato)
{
    std::optional<StatoSegno> segno;
    if (stato == ModelloAbitudini::Fatto)
        segno = StatoSegno::Fatto;
    else if (stato == ModelloAbitudini::Minimo)
        segno = StatoSegno::Minimo;
    esegui([&] { m_servizio.imposta(id, m_giorno, segno); });
}

void OggiViewModel::aggiorna()
{
    esegui([] {});
}

void OggiViewModel::controllaOrologio()
{
    if (m_orologio.oggi() != m_giorno || momentoDelGiorno(m_orologio.ora()) != m_momento)
        aggiorna();
}

void OggiViewModel::esegui(const std::function<void()> &azione)
{
    m_errore.clear();
    try {
        azione();
        const Data oggi = m_orologio.oggi();
        std::vector<ModelloAbitudini::Riga> righe;
        int segnate = 0;
        for (const AbitudineDelGiorno &a : m_servizio.delGiorno(oggi)) {
            ModelloAbitudini::Riga riga;
            riga.id = a.abitudine.id;
            riga.nome = QString::fromStdString(a.abitudine.nome);
            riga.daEvitare = a.abitudine.tipo == TipoAbitudine::DaEvitare;
            riga.descrizioneMinimo = QString::fromStdString(a.abitudine.descrizioneMinimo.value_or(std::string()));
            if (a.stato == StatoSegno::Fatto) {
                riga.stato = ModelloAbitudini::Fatto;
                riga.dettaglio = riga.daEvitare ? tr("Riuscito") : tr("Fatto");
            } else if (a.stato == StatoSegno::Minimo) {
                riga.stato = ModelloAbitudini::Minimo;
                riga.dettaglio = tr("Fatto al minimo");
            } else if (riga.daEvitare) {
                riga.dettaglio = tr("Da evitare");
            } else if (!riga.descrizioneMinimo.isEmpty()) {
                riga.dettaglio = tr("Al minimo: %1").arg(riga.descrizioneMinimo);
            }
            segnate += a.stato ? 1 : 0;
            righe.push_back(std::move(riga));
        }
        m_giorno = oggi;
        m_momento = momentoDelGiorno(m_orologio.ora());
        m_giornata = giornata(static_cast<int>(righe.size()), segnate);
        m_abitudini.imposta(std::move(righe));
    } catch (const std::exception &errore) {
        m_errore = tr("Qualcosa non ha funzionato: %1").arg(QString::fromUtf8(errore.what()));
    }
    emit cambiato();
}

} // namespace bloom
