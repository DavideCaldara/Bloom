pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Oggi: saluto, Bloom, abitudini del giorno e invito al diario.
Page {
    id: pagina

    required property OggiViewModel oggi
    required property AbitudiniViewModel abitudini
    required property PaginaDiarioViewModel paginaDiario
    required property BloomViewModel bloom
    // Il passaggio di stadio si mostra solo quando Oggi è sullo schermo.
    readonly property bool crescitaDaMostrare: visible && bloom.cresciuta
    signal gestioneRichiesta()
    signal diarioRichiesto()
    signal impostazioniRichieste()

    title: qsTr("Oggi")
    background: null

    // Rimandato di un giro, per non cambiare Bloom mentre si sta aggiornando.
    onCrescitaDaMostrareChanged: {
        if (crescitaDaMostrare)
            Qt.callLater(bloom.mostraCrescita)
    }
    onVisibleChanged: {
        if (!visible)
            bloom.togliFrase()
    }

    DialogoAbitudine {
        id: dialogoAbitudine
        abitudini: pagina.abitudini
    }

    DialogoStato {
        id: dialogoStato
        onScelto: (abitudineId, stato) => {
            pagina.bloom.togliFrase()
            pagina.oggi.imposta(abitudineId, stato)
        }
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
            x: Stile.margine
            y: Stile.margine
            width: parent.width - 2 * Stile.margine
            spacing: 10

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Label {
                    Layout.fillWidth: true
                    text: pagina.oggi.saluto
                    color: Stile.testo
                    font.pixelSize: Stile.testoTitolo
                    font.weight: Font.Bold
                    wrapMode: Text.Wrap
                    Accessible.role: Accessible.Heading
                }
                // I margini negativi allineano il disegno, non l'area da toccare, al bordo e al saluto.
                PulsanteIcona {
                    Layout.alignment: Qt.AlignTop
                    Layout.topMargin: -3
                    Layout.bottomMargin: -3
                    Layout.rightMargin: -10
                    nome: "impostazioni"
                    text: qsTr("Impostazioni")
                    onClicked: pagina.impostazioniRichieste()
                }
            }
            Label {
                Layout.fillWidth: true
                Layout.topMargin: -8
                text: pagina.oggi.data
                color: Stile.testoSecondario
                font.pixelSize: Stile.testoGrande
                wrapMode: Text.Wrap
            }

            Riquadro {
                Layout.fillWidth: true
                Layout.topMargin: 6

                contentItem: RowLayout {
                    spacing: 16

                    Piantina {
                        Layout.preferredWidth: 112
                        Layout.preferredHeight: 119
                        animata: true
                        stadio: pagina.bloom.stadioVisto
                        nomeStadio: pagina.bloom.nome
                    }
                    Label {
                        Layout.fillWidth: true
                        text: pagina.bloom.frase || pagina.oggi.frase
                        color: Stile.testo
                        font.pixelSize: Stile.testoGrande
                        wrapMode: Text.Wrap
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 6

                Label {
                    Layout.fillWidth: true
                    text: qsTr("Le tue abitudini")
                    color: Stile.testo
                    font.pixelSize: 20
                    font.weight: Font.Bold
                    wrapMode: Text.Wrap
                    Accessible.role: Accessible.Heading
                }
                Button {
                    flat: true
                    text: qsTr("Gestisci")
                    Material.foreground: Stile.accento
                    onClicked: pagina.gestioneRichiesta()
                }
            }

            Riquadro {
                Layout.fillWidth: true
                visible: pagina.oggi.senzaAbitudini

                contentItem: ColumnLayout {
                    spacing: 12

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Qui c'è spazio per le tue piccole cose. Quando vuoi, aggiungi la prima.")
                        color: Stile.testoSecondario
                        font.pixelSize: Stile.testoGrande
                        wrapMode: Text.Wrap
                    }
                    Button {
                        highlighted: true
                        text: qsTr("Aggiungi un'abitudine")
                        onClicked: dialogoAbitudine.apriNuova()
                    }
                }
            }

            Repeater {
                model: pagina.oggi.abitudini

                delegate: RigaAbitudine {
                    id: riga
                    Layout.fillWidth: true
                    onClicked: {
                        pagina.bloom.togliFrase()
                        pagina.oggi.tocca(abitudineId)
                    }
                    onPressAndHold: dialogoStato.apri(riga)
                }
            }

            Label {
                Layout.fillWidth: true
                visible: text.length > 0
                text: pagina.oggi.errore
                textFormat: Text.PlainText
                color: Stile.testo
                wrapMode: Text.Wrap
            }

            AbstractButton {
                id: invitoDiario
                Layout.fillWidth: true
                Layout.topMargin: 14
                padding: 16
                text: pagina.paginaDiario.salvata ? qsTr("Rileggi la tua pagina di oggi")
                                                  : qsTr("Vuoi scrivere due righe su oggi?")
                Accessible.name: text
                onClicked: pagina.diarioRichiesto()

                background: Rectangle {
                    radius: Stile.raggioRiga
                    color: invitoDiario.down || invitoDiario.visualFocus ? Stile.voceAttiva : Stile.riquadro
                }
                contentItem: RowLayout {
                    spacing: 16

                    Icona {
                        Layout.leftMargin: 3
                        Layout.rightMargin: 3
                        nome: "diario"
                        colore: Stile.accento
                    }
                    Label {
                        Layout.fillWidth: true
                        text: invitoDiario.text
                        color: Stile.testo
                        font.pixelSize: Stile.testoGrande
                        wrapMode: Text.Wrap
                    }
                }
            }
        }
    }
}
