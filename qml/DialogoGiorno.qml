pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Le abitudini di un giorno aperto dal mosaico, da segnare con gli stessi tocchi di Oggi.
DialogoBase {
    id: dialogo

    required property AndamentoViewModel andamento

    function apriGiorno(giorno: string): void {
        andamento.apriGiorno(giorno)
        open()
    }

    title: andamento.titoloGiorno

    DialogoStato {
        id: dialogoStato
        onScelto: (abitudineId, stato) => dialogo.andamento.imposta(abitudineId, stato)
    }

    contentItem: ColumnLayout {
        spacing: 12

        Label {
            Layout.fillWidth: true
            visible: elenco.count === 0
            text: qsTr("Quel giorno non c'erano abitudini attive.")
            color: Stile.testoSecondario
            font.pixelSize: Stile.testoGrande
            wrapMode: Text.Wrap
        }

        Flickable {
            Layout.fillWidth: true
            Layout.preferredHeight: Math.min(contentHeight, dialogo.altezzaFinestra - 240)
            visible: elenco.count > 0
            contentWidth: width
            contentHeight: righe.implicitHeight
            boundsBehavior: Flickable.StopAtBounds
            clip: true
            ScrollBar.vertical: ScrollBar { }

            ColumnLayout {
                id: righe
                width: parent.width
                spacing: 8

                Repeater {
                    id: elenco
                    model: dialogo.andamento.delGiorno

                    delegate: RigaAbitudine {
                        id: riga
                        Layout.fillWidth: true
                        fondo: Stile.sfondo
                        onClicked: dialogo.andamento.tocca(abitudineId)
                        onPressAndHold: dialogoStato.apri(riga)
                    }
                }
            }
        }

        Label {
            Layout.fillWidth: true
            visible: text.length > 0
            text: dialogo.andamento.errore
            textFormat: Text.PlainText
            color: Stile.testo
            wrapMode: Text.Wrap
        }

        Button {
            Layout.alignment: Qt.AlignRight
            flat: true
            text: qsTr("Chiudi")
            Material.foreground: Stile.accento
            onClicked: dialogo.close()
        }
    }
}
