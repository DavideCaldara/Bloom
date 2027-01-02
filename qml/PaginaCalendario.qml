import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Calendario di un'abitudine: giorni fatti, al minimo e non segnati, con il totale del mese.
Page {
    id: pagina

    required property AndamentoViewModel andamento
    signal indietro()

    title: andamento.nomeAbitudine
    background: Rectangle { color: Stile.sfondo }

    header: IntestazionePagina {
        titolo: pagina.title
        onIndietro: pagina.indietro()
    }

    DialogoStato {
        id: dialogoStato

        property string giorno

        colore: pagina.andamento.coloreAbitudine
        onScelto: (abitudineId, stato) => pagina.andamento.impostaScelta(giorno, stato)
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: colonna.implicitHeight + 2 * Stile.margine + SafeArea.margins.bottom
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        ScrollBar.vertical: ScrollBar { }

        ColumnLayout {
            id: colonna
            y: Stile.margine
            width: parent.width
            spacing: 16

            Mese {
                Layout.fillWidth: true
                andamento: pagina.andamento
                giorni: pagina.andamento.calendario
                colore: pagina.andamento.coloreAbitudine
                onGiornoToccato: giorno => {
                    dialogoStato.giorno = giorno
                    dialogoStato.apriCon(pagina.andamento.titoloDi(giorno), pagina.andamento.statoDi(giorno),
                                         pagina.andamento.daEvitare, pagina.andamento.descrizioneMinimo)
                }
            }

            Riquadro {
                Layout.fillWidth: true
                Layout.leftMargin: Stile.margine
                Layout.rightMargin: Stile.margine

                contentItem: Label {
                    text: pagina.andamento.totale
                    color: Stile.testo
                    font.pixelSize: Stile.testoGrande
                    wrapMode: Text.Wrap
                }
            }

            Label {
                Layout.fillWidth: true
                Layout.leftMargin: Stile.margine
                Layout.rightMargin: Stile.margine
                visible: text.length > 0
                text: pagina.andamento.errore
                textFormat: Text.PlainText
                color: Stile.testo
                wrapMode: Text.Wrap
            }
        }
    }
}
