pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Andamento: costanza, stadio di Bloom, mosaico del mese e accesso al calendario di ogni abitudine.
Page {
    id: pagina

    required property AndamentoViewModel andamento
    required property BloomViewModel bloom
    signal calendarioRichiesto()

    title: qsTr("Andamento")
    background: null

    DialogoGiorno {
        id: dialogoGiorno
        andamento: pagina.andamento
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: colonna.implicitHeight + 2 * Stile.margine
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        ScrollBar.vertical: ScrollBar { }

        ColumnLayout {
            id: colonna
            y: Stile.margine
            width: parent.width
            spacing: 10

            Label {
                Layout.fillWidth: true
                Layout.leftMargin: Stile.margine
                Layout.rightMargin: Stile.margine
                text: pagina.title
                color: Stile.testo
                font.pixelSize: Stile.testoTitolo
                font.weight: Font.Bold
                wrapMode: Text.Wrap
                Accessible.role: Accessible.Heading
            }

            Riquadro {
                Layout.fillWidth: true
                Layout.leftMargin: Stile.margine
                Layout.rightMargin: Stile.margine

                contentItem: RowLayout {
                    spacing: 16

                    Piantina {
                        Layout.preferredWidth: 80
                        Layout.preferredHeight: 85
                        stadio: pagina.bloom.stadio
                        nomeStadio: pagina.bloom.nome
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Label {
                            Layout.fillWidth: true
                            text: pagina.andamento.frase
                            color: Stile.testo
                            font.pixelSize: Stile.testoGrande
                            wrapMode: Text.Wrap
                        }
                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Bloom: %1").arg(pagina.bloom.nome)
                            color: Stile.testoSecondario
                            wrapMode: Text.Wrap
                        }
                    }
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

            Mese {
                Layout.fillWidth: true
                andamento: pagina.andamento
                giorni: pagina.andamento.mosaico
                onGiornoToccato: giorno => dialogoGiorno.apriGiorno(giorno)
            }

            // Legenda dei colori.
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 6

                Label {
                    text: qsTr("Un po' di cura")
                    color: Stile.testoSecondario
                    font.pixelSize: 13
                }
                Repeater {
                    model: [Stile.mosaicoChiaro, Stile.mosaicoMedio, Stile.mosaicoIntenso]

                    delegate: Rectangle {
                        required property color modelData

                        implicitWidth: 16
                        implicitHeight: 16
                        radius: 5
                        color: modelData
                    }
                }
                Label {
                    text: qsTr("Tanta cura")
                    color: Stile.testoSecondario
                    font.pixelSize: 13
                }
            }

            Label {
                Layout.fillWidth: true
                Layout.leftMargin: Stile.margine
                Layout.rightMargin: Stile.margine
                Layout.topMargin: 14
                visible: elenco.count > 0
                text: qsTr("Calendario per abitudine")
                color: Stile.testo
                font.pixelSize: 20
                font.weight: Font.Bold
                wrapMode: Text.Wrap
                Accessible.role: Accessible.Heading
            }

            Repeater {
                id: elenco
                model: pagina.andamento.abitudini

                delegate: Premibile {
                    id: voce

                    required property int abitudineId
                    required property string nome
                    required property string dettaglio
                    required property string colore
                    required property string icona

                    Layout.fillWidth: true
                    Layout.leftMargin: Stile.margine
                    Layout.rightMargin: Stile.margine
                    padding: 16
                    text: nome
                    Accessible.name: nome
                    Accessible.description: dettaglio
                    onClicked: {
                        pagina.andamento.scegliAbitudine(abitudineId)
                        pagina.calendarioRichiesto()
                    }

                    background: Rectangle {
                        radius: Stile.raggioRiga
                        color: voce.down || voce.visualFocus ? Stile.voceAttiva : Stile.riquadro
                    }
                    contentItem: RowLayout {
                        spacing: 12

                        SegnoAbitudine {
                            colore: voce.colore
                            icona: voce.icona
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            Label {
                                Layout.fillWidth: true
                                text: voce.nome
                                textFormat: Text.PlainText
                                color: Stile.testo
                                font.pixelSize: Stile.testoGrande
                                font.weight: Font.DemiBold
                                wrapMode: Text.Wrap
                            }
                            Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                text: voce.dettaglio
                                color: Stile.testoSecondario
                                wrapMode: Text.Wrap
                            }
                        }
                        Icona {
                            nome: "avanti"
                            colore: Stile.accento
                        }
                    }
                }
            }
        }
    }
}
