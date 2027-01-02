pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Novità: cosa c'è in ogni versione, dalla più recente.
Page {
    id: pagina

    signal indietro()

    readonly property var versioni: [
        {
            versione: "0.3.2",
            titolo: qsTr("Più spazio al contenuto"),
            novita: [
                { titolo: qsTr("Pagine più pulite"),
                  testo: qsTr("La barra di scorrimento non c'è più in nessuna pagina, nemmeno nel diario.") }
            ]
        },
        {
            versione: "0.3.1",
            titolo: qsTr("Più comoda da leggere"),
            novita: [
                { titolo: qsTr("Il diario in lettura"),
                  testo: qsTr("Le pagine già scritte si aprono da leggere. Per cambiarle tocca «Modifica».") },
                { titolo: qsTr("Calendari a colori"), testo: qsTr("Il calendario di un'abitudine usa il colore che le hai dato.") },
                { titolo: qsTr("Oggi più pulita"), testo: qsTr("Non c'è più la barra di scorrimento a lato.") }
            ]
        },
        {
            versione: "0.3.0",
            titolo: qsTr("Più a modo tuo"),
            novita: [
                { titolo: qsTr("Colori e icone"), testo: qsTr("Dai un colore e un'icona alle tue abitudini, se ti va.") },
                { titolo: qsTr("Scegli il tema"), testo: qsTr("Automatico, chiaro o scuro: lo trovi nelle impostazioni.") },
                { titolo: qsTr("Passaggi più morbidi"), testo: qsTr("Schede, mesi e abitudini ora scorrono e sfumano.") }
            ]
        },
        {
            versione: "0.2.0",
            titolo: qsTr("Più riposante la sera"),
            novita: [
                { titolo: qsTr("Il tema scuro"), testo: qsTr("Quando il telefono passa al tema scuro, Bloom lo segue.") }
            ]
        },
        {
            versione: "0.1.0",
            titolo: qsTr("La prima versione"),
            novita: [
                { titolo: qsTr("Le tue abitudini"),
                  testo: qsTr("Segna ogni giorno le piccole cose che fai per te, anche solo al minimo.") },
                { titolo: qsTr("Il diario"), testo: qsTr("Scrivi due righe e, se vuoi, come ti senti.") },
                { titolo: qsTr("L'andamento"), testo: qsTr("Guarda i tuoi giorni di cura, mese per mese.") },
                { titolo: qsTr("Bloom"), testo: qsTr("Una piantina che cresce con te e non torna mai indietro.") },
                { titolo: qsTr("Il backup"), testo: qsTr("Salva i tuoi dati in un file e riprendili quando serve.") }
            ]
        }
    ]

    title: qsTr("Novità")
    background: Rectangle { color: Stile.sfondo }

    header: IntestazionePagina {
        titolo: pagina.title
        onIndietro: pagina.indietro()
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: colonna.implicitHeight + 2 * Stile.margine + SafeArea.margins.bottom
        boundsBehavior: Flickable.StopAtBounds
        clip: true

        ColumnLayout {
            id: colonna
            x: Stile.margine
            y: Stile.margine
            width: parent.width - 2 * Stile.margine
            spacing: 16

            Repeater {
                model: pagina.versioni

                delegate: Riquadro {
                    id: riquadro

                    required property var modelData

                    Layout.fillWidth: true

                    contentItem: ColumnLayout {
                        spacing: 14

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 0

                            Label {
                                Layout.fillWidth: true
                                text: riquadro.modelData.titolo
                                color: Stile.testo
                                font.pixelSize: 20
                                font.weight: Font.Bold
                                wrapMode: Text.Wrap
                                Accessible.role: Accessible.Heading
                            }
                            Label {
                                text: riquadro.modelData.versione
                                color: Stile.testoSecondario
                            }
                        }

                        Repeater {
                            model: riquadro.modelData.novita

                            delegate: ColumnLayout {
                                id: voce

                                required property var modelData

                                Layout.fillWidth: true
                                spacing: 2

                                Label {
                                    Layout.fillWidth: true
                                    text: voce.modelData.titolo
                                    color: Stile.testo
                                    font.pixelSize: Stile.testoGrande
                                    font.weight: Font.DemiBold
                                    wrapMode: Text.Wrap
                                }
                                Label {
                                    Layout.fillWidth: true
                                    text: voce.modelData.testo
                                    color: Stile.testoSecondario
                                    wrapMode: Text.Wrap
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
