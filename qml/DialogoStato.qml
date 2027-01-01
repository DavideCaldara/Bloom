pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Tutti gli stati disponibili per un'abitudine, per cambiare il suo segno.
DialogoBase {
    id: dialogo

    property int abitudineId: 0
    property int stato: ModelloAbitudini.NonSegnato
    property bool daEvitare: false
    property string descrizioneMinimo
    property string colore

    signal scelto(int abitudineId, int stato)

    // Apre gli stati di una riga, dopo una pressione lunga.
    function apri(riga: RigaAbitudine): void {
        abitudineId = riga.abitudineId
        colore = riga.colore
        apriCon(riga.nome, riga.stato, riga.daEvitare, riga.descrizioneMinimo)
    }

    function apriCon(titolo: string, statoAttuale: int, evitare: bool, minimo: string): void {
        title = titolo
        stato = statoAttuale
        daEvitare = evitare
        descrizioneMinimo = minimo
        open()
    }

    contentItem: ColumnLayout {
        spacing: 4

        Repeater {
            model: [
                { stato: ModelloAbitudini.Fatto, nome: dialogo.daEvitare ? qsTr("Riuscito") : qsTr("Fatto"), visibile: true },
                { stato: ModelloAbitudini.Minimo, nome: qsTr("Al minimo: %1").arg(dialogo.descrizioneMinimo),
                  visibile: dialogo.descrizioneMinimo.length > 0 },
                { stato: ModelloAbitudini.NonSegnato, nome: qsTr("Non segnato"), visibile: true }
            ]

            delegate: AbstractButton {
                id: voce

                required property var modelData
                readonly property bool attuale: dialogo.stato === modelData.stato

                Layout.fillWidth: true
                visible: modelData.visibile
                padding: 12
                text: modelData.nome
                Accessible.role: Accessible.RadioButton
                Accessible.name: text
                Accessible.checked: attuale
                onClicked: {
                    dialogo.scelto(dialogo.abitudineId, modelData.stato)
                    dialogo.close()
                }

                background: Rectangle {
                    radius: 14
                    color: voce.attuale || voce.down || voce.visualFocus ? Stile.voceAttiva : Qt.alpha(Stile.voceAttiva, 0)
                }
                contentItem: RowLayout {
                    spacing: 14

                    Cerchio {
                        stato: voce.modelData.stato
                        tinta: Stile.coloreAbitudine(dialogo.colore)
                    }
                    Label {
                        Layout.fillWidth: true
                        text: voce.text
                        textFormat: Text.PlainText
                        color: Stile.testo
                        font.pixelSize: Stile.testoGrande
                        wrapMode: Text.Wrap
                    }
                }
            }
        }
    }
}
