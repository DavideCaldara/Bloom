pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Elenco delle pagine di diario dei giorni passati, dalla più recente.
Page {
    id: pagina

    required property DiarioViewModel diario
    signal indietro()
    signal paginaAperta()

    title: qsTr("Pagine passate")
    background: Rectangle { color: Stile.sfondo }

    header: IntestazionePagina {
        titolo: pagina.title
        onIndietro: pagina.indietro()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Label {
            Layout.fillWidth: true
            Layout.margins: Stile.margine
            visible: text.length > 0
            text: pagina.diario.errore || pagina.diario.passata.errore
            textFormat: Text.PlainText
            color: Stile.testo
            wrapMode: Text.Wrap
        }

        Riquadro {
            Layout.fillWidth: true
            Layout.margins: Stile.margine
            visible: elenco.count === 0 && pagina.diario.errore.length === 0
            padding: 24

            contentItem: Label {
                text: qsTr("Qui ritroverai le pagine dei giorni passati.")
                color: Stile.testoSecondario
                font.pixelSize: Stile.testoGrande
                wrapMode: Text.Wrap
            }
        }

        ListView {
            id: elenco
            Layout.fillWidth: true
            Layout.fillHeight: true
            topMargin: Stile.margine
            bottomMargin: Stile.margine + pagina.SafeArea.margins.bottom
            leftMargin: Stile.margine
            rightMargin: Stile.margine
            spacing: 10
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { }
            model: pagina.diario.passate

            delegate: AbstractButton {
                id: voce

                required property string giorno
                required property string titolo
                required property int umore
                required property string nomeUmore
                required property string inizio

                width: ListView.view.width - 2 * Stile.margine
                padding: 16
                text: titolo
                Accessible.name: titolo
                Accessible.description: [nomeUmore, inizio].filter(parte => parte.length > 0).join(". ")
                onClicked: {
                    if (pagina.diario.apriPassata(giorno))
                        pagina.paginaAperta()
                }

                background: Rectangle {
                    radius: Stile.raggioRiga
                    color: voce.down || voce.visualFocus ? Stile.voceAttiva : Stile.riquadro
                }
                contentItem: ColumnLayout {
                    spacing: 6

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Label {
                            Layout.fillWidth: true
                            text: voce.titolo
                            color: Stile.testo
                            font.pixelSize: Stile.testoGrande
                            font.weight: Font.DemiBold
                            wrapMode: Text.Wrap
                        }
                        Label {
                            visible: text.length > 0
                            text: voce.nomeUmore
                            color: Stile.testo
                            font.pixelSize: 13
                            leftPadding: 10
                            rightPadding: 10
                            topPadding: 4
                            bottomPadding: 4
                            background: Rectangle {
                                radius: height / 2
                                color: Stile.coloreUmore(voce.umore)
                            }
                        }
                    }
                    Label {
                        Layout.fillWidth: true
                        text: voce.inizio || qsTr("Solo l'umore")
                        textFormat: Text.PlainText
                        color: Stile.testoSecondario
                        wrapMode: Text.Wrap
                        maximumLineCount: 2
                        elide: Text.ElideRight
                    }
                }
            }
        }
    }
}
