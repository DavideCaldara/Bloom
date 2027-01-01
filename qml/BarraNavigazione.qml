pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Navigazione in basso: icona e nome, con una capsula dietro la voce attiva.
Pane {
    id: barra

    required property int sezione
    signal sezioneScelta(int indice)

    // Voci nello stesso ordine delle pagine in Main.qml.
    readonly property var voci: [
        { nome: qsTr("Oggi"), icona: "oggi" },
        { nome: qsTr("Diario"), icona: "diario" },
        { nome: qsTr("Andamento"), icona: "andamento" }
    ]

    topPadding: 8
    bottomPadding: 8 + SafeArea.margins.bottom
    leftPadding: 8 + SafeArea.margins.left
    rightPadding: 8 + SafeArea.margins.right
    background: Rectangle { color: Stile.riquadro }

    contentItem: RowLayout {
        spacing: 0

        Repeater {
            model: barra.voci

            delegate: AbstractButton {
                id: voce

                required property int index
                required property var modelData
                readonly property bool attiva: barra.sezione === index
                readonly property color tinta: attiva ? Stile.accento : Stile.testoSecondario

                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.minimumHeight: Stile.altezzaTocco
                text: modelData.nome
                Accessible.role: Accessible.PageTab
                Accessible.name: text
                Accessible.selected: attiva
                onClicked: barra.sezioneScelta(index)

                contentItem: ColumnLayout {
                    spacing: 4

                    Rectangle {
                        Layout.alignment: Qt.AlignHCenter
                        implicitWidth: 60
                        implicitHeight: 32
                        radius: height / 2
                        color: voce.attiva || voce.visualFocus ? Stile.voceAttiva : Qt.alpha(Stile.voceAttiva, 0)
                        Behavior on color { ColorAnimation { duration: 160 } }

                        Icona {
                            anchors.centerIn: parent
                            nome: voce.modelData.icona
                            colore: voce.tinta
                        }
                    }

                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: voce.text
                        color: voce.tinta
                        font.pixelSize: 13
                        font.weight: voce.attiva ? Font.Bold : Font.Medium
                    }
                }
            }
        }
    }
}
