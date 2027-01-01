pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Gestione delle abitudini: aggiungere, modificare, riordinare, archiviare e ripristinare.
Page {
    id: pagina

    required property AbitudiniViewModel abitudini
    signal indietro()

    title: qsTr("Le tue abitudini")
    background: Rectangle { color: Stile.sfondo }

    header: RowLayout {
        spacing: 4

        PulsanteIcona {
            Layout.leftMargin: 8
            Layout.topMargin: 12
            nome: "indietro"
            text: qsTr("Indietro")
            onClicked: pagina.indietro()
        }
        Label {
            Layout.fillWidth: true
            Layout.topMargin: 12
            Layout.rightMargin: Stile.margine
            text: pagina.title
            color: Stile.testo
            font.pixelSize: Stile.testoTitolo
            font.weight: Font.Bold
            wrapMode: Text.Wrap
            Accessible.role: Accessible.Heading
        }
    }

    DialogoAbitudine {
        id: dialogo
        abitudini: pagina.abitudini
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
            x: Stile.margine
            y: Stile.margine
            width: parent.width - 2 * Stile.margine
            spacing: 10

            Label {
                Layout.fillWidth: true
                visible: elencoInUso.count > 0
                text: qsTr("Tocca un'abitudine per modificarla o archiviarla.")
                color: Stile.testoSecondario
                wrapMode: Text.Wrap
            }

            Repeater {
                id: elencoInUso
                model: pagina.abitudini.inUso

                delegate: AbstractButton {
                    id: riga

                    required property int index
                    required property int abitudineId
                    required property string nome
                    required property string dettaglio
                    required property bool daEvitare
                    required property string descrizioneMinimo

                    Layout.fillWidth: true
                    padding: 8
                    leftPadding: 20
                    text: nome
                    Accessible.name: nome
                    Accessible.description: dettaglio
                    onClicked: dialogo.apriModifica(abitudineId, nome, daEvitare, descrizioneMinimo)

                    background: Rectangle {
                        radius: Stile.raggioRiga
                        color: riga.down || riga.visualFocus ? Stile.voceAttiva : Stile.riquadro
                    }
                    contentItem: RowLayout {
                        spacing: 0

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            Label {
                                Layout.fillWidth: true
                                text: riga.nome
                                textFormat: Text.PlainText
                                color: Stile.testo
                                font.pixelSize: Stile.testoGrande
                                font.weight: Font.DemiBold
                                wrapMode: Text.Wrap
                            }
                            Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                text: riga.dettaglio
                                textFormat: Text.PlainText
                                color: Stile.testoSecondario
                                wrapMode: Text.Wrap
                            }
                        }
                        PulsanteIcona {
                            nome: "su"
                            text: qsTr("Sposta su %1").arg(riga.nome)
                            enabled: riga.index > 0
                            onClicked: pagina.abitudini.sposta(riga.abitudineId, -1)
                        }
                        PulsanteIcona {
                            nome: "giu"
                            text: qsTr("Sposta giù %1").arg(riga.nome)
                            enabled: riga.index < elencoInUso.count - 1
                            onClicked: pagina.abitudini.sposta(riga.abitudineId, 1)
                        }
                    }
                }
            }

            Button {
                Layout.topMargin: 6
                highlighted: true
                text: qsTr("Aggiungi un'abitudine")
                onClicked: dialogo.apriNuova()
            }

            Label {
                Layout.fillWidth: true
                visible: text.length > 0 && !dialogo.visible
                text: pagina.abitudini.errore
                textFormat: Text.PlainText
                color: Stile.testo
                wrapMode: Text.Wrap
            }

            Label {
                Layout.fillWidth: true
                Layout.topMargin: 20
                visible: elencoArchiviate.count > 0
                text: qsTr("In archivio")
                color: Stile.testo
                font.pixelSize: 20
                font.weight: Font.Bold
                Accessible.role: Accessible.Heading
            }

            Repeater {
                id: elencoArchiviate
                model: pagina.abitudini.archiviate

                delegate: Riquadro {
                    id: archiviata

                    required property int abitudineId
                    required property string nome

                    Layout.fillWidth: true
                    padding: 8
                    leftPadding: 20

                    contentItem: RowLayout {
                        Label {
                            Layout.fillWidth: true
                            text: archiviata.nome
                            textFormat: Text.PlainText
                            color: Stile.testoSecondario
                            font.pixelSize: Stile.testoGrande
                            wrapMode: Text.Wrap
                        }
                        Button {
                            flat: true
                            text: qsTr("Ripristina")
                            Accessible.name: qsTr("Ripristina %1").arg(archiviata.nome)
                            Material.foreground: Stile.accento
                            onClicked: pagina.abitudini.ripristina(archiviata.abitudineId)
                        }
                    }
                }
            }
        }
    }
}
