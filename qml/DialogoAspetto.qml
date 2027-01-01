pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Colore e icona di un'abitudine, facoltativi. Si salvano insieme al resto dell'abitudine.
DialogoBase {
    id: dialogo

    property string colore
    property string icona

    readonly property var nomiColori: ({
        "": qsTr("Verde"),
        azzurro: qsTr("Azzurro"),
        lilla: qsTr("Lilla"),
        malva: qsTr("Malva"),
        pesca: qsTr("Pesca"),
        miele: qsTr("Miele")
    })
    readonly property var nomiIcone: ({
        "": qsTr("Nessuna icona"),
        foglia: qsTr("Foglia"),
        goccia: qsTr("Goccia"),
        mela: qsTr("Mela"),
        tazza: qsTr("Tazza"),
        movimento: qsTr("Movimento"),
        cuore: qsTr("Cuore"),
        luna: qsTr("Luna"),
        sole: qsTr("Sole"),
        libro: qsTr("Libro"),
        matita: qsTr("Matita"),
        musica: qsTr("Musica"),
        telefono: qsTr("Telefono"),
        casa: qsTr("Casa")
    })

    title: qsTr("Colore e icona")

    // Una scelta da toccare, con un anello quando è quella attuale.
    component Scelta: Premibile {
        id: scelta

        required property bool attuale

        implicitWidth: Stile.altezzaTocco
        implicitHeight: Stile.altezzaTocco
        Accessible.role: Accessible.RadioButton
        Accessible.name: text
        Accessible.checkable: true
        Accessible.checked: attuale

        background: Rectangle {
            anchors.fill: parent
            anchors.margins: 1
            radius: width / 2
            color: "transparent"
            border.width: 2
            border.color: Stile.testo
            opacity: scelta.attuale || scelta.visualFocus ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: 180 } }
        }
    }

    contentItem: ColumnLayout {
        spacing: 12

        Flow {
            Layout.fillWidth: true

            Repeater {
                model: Stile.coloriAbitudine

                delegate: Scelta {
                    id: sceltaColore

                    required property string modelData

                    attuale: dialogo.colore === modelData
                    text: dialogo.nomiColori[modelData]
                    onClicked: dialogo.colore = modelData
                    contentItem: Item {
                        Rectangle {
                            anchors.centerIn: parent
                            width: 30
                            height: 30
                            radius: 15
                            color: Stile.coloreAbitudine(sceltaColore.modelData)
                        }
                    }
                }
            }
        }
        Flow {
            Layout.fillWidth: true

            Repeater {
                model: [""].concat(campione.perAbitudini)

                delegate: Scelta {
                    id: sceltaIcona

                    required property string modelData

                    attuale: dialogo.icona === modelData
                    text: dialogo.nomiIcone[modelData]
                    onClicked: dialogo.icona = modelData
                    contentItem: Item {
                        Icona {
                            anchors.centerIn: parent
                            nome: sceltaIcona.modelData || "nessuna"
                            colore: Stile.coloreAbitudine(dialogo.colore)
                        }
                    }
                }
            }
        }
        // Dà solo l'elenco delle icone.
        Icona {
            id: campione
            visible: false
            nome: "nessuna"
        }
        PulsantePieno {
            Layout.alignment: Qt.AlignRight
            text: qsTr("Fatto")
            onClicked: dialogo.close()
        }
    }
}
