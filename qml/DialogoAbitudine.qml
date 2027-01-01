import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Crea una nuova abitudine, oppure ne modifica o archivia una esistente.
DialogoBase {
    id: dialogo

    required property AbitudiniViewModel abitudini
    // 0 per una nuova abitudine.
    property int abitudineId: 0
    readonly property bool nuova: abitudineId === 0

    function apriNuova(): void {
        prepara(0, "", false, "", "", "")
    }

    function apriModifica(id: int, nome: string, evitare: bool, minimo: string, colore: string, icona: string): void {
        prepara(id, nome, evitare, minimo, colore, icona)
    }

    function prepara(id: int, nome: string, evitare: bool, minimo: string, colore: string, icona: string): void {
        abitudini.azzeraErrore()
        abitudineId = id
        campoNome.text = nome
        campoMinimo.text = minimo
        sceltaDaFare.checked = !evitare
        sceltaDaEvitare.checked = evitare
        aspetto.colore = colore
        aspetto.icona = icona
        open()
    }

    function salva(): void {
        // Con la tastiera a schermo l'ultima parola può essere ancora in composizione.
        InputMethod.commit()
        const riuscito = nuova
            ? abitudini.aggiungi(campoNome.text, sceltaDaEvitare.checked, campoMinimo.text, aspetto.colore, aspetto.icona)
            : abitudini.modifica(abitudineId, campoNome.text, campoMinimo.text, aspetto.colore, aspetto.icona)
        if (riuscito)
            close()
    }

    title: nuova ? qsTr("Nuova abitudine") : qsTr("Modifica abitudine")
    onOpened: {
        if (nuova)
            campoNome.forceActiveFocus()
    }

    DialogoAspetto {
        id: aspetto
    }

    contentItem: ColumnLayout {
        spacing: 12

        CampoTesto {
            id: campoNome
            Layout.fillWidth: true
            placeholderText: qsTr("Nome")
            onAccepted: dialogo.salva()
        }

        ColumnLayout {
            Layout.fillWidth: true
            visible: dialogo.nuova
            spacing: 0

            RadioButton {
                id: sceltaDaFare
                Layout.fillWidth: true
                text: qsTr("Da fare")
            }
            RadioButton {
                id: sceltaDaEvitare
                Layout.fillWidth: true
                text: qsTr("Da evitare")
            }
        }

        CampoTesto {
            id: campoMinimo
            Layout.fillWidth: true
            visible: sceltaDaFare.checked
            placeholderText: qsTr("Minimo (facoltativo)")
            onAccepted: dialogo.salva()
        }
        Label {
            Layout.fillWidth: true
            visible: sceltaDaFare.checked
            text: qsTr("La versione più piccola che per te conta comunque, nei giorni pieni.")
            color: Stile.testoSecondario
            wrapMode: Text.Wrap
        }

        Premibile {
            id: vociAspetto
            Layout.fillWidth: true
            Layout.minimumHeight: Stile.altezzaTocco
            leftPadding: 16
            rightPadding: 12
            text: qsTr("Colore e icona")
            Accessible.name: text
            onClicked: {
                // La tastiera coprirebbe le icone.
                InputMethod.commit()
                InputMethod.hide()
                aspetto.open()
            }

            background: Rectangle {
                radius: 14
                color: vociAspetto.down || vociAspetto.visualFocus ? Stile.voceAttiva : Stile.sfondo
            }
            contentItem: RowLayout {
                spacing: 12

                SegnoAbitudine {
                    colore: aspetto.colore
                    icona: aspetto.icona
                }
                Label {
                    Layout.fillWidth: true
                    text: vociAspetto.text
                    color: Stile.testo
                }
                Icona {
                    nome: "avanti"
                    colore: Stile.accento
                }
            }
        }

        Label {
            Layout.fillWidth: true
            visible: text.length > 0
            text: dialogo.abitudini.errore
            textFormat: Text.PlainText
            color: Stile.testo
            font.weight: Font.Bold
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                visible: !dialogo.nuova
                flat: true
                text: qsTr("Archivia")
                Material.foreground: Stile.accento
                onClicked: {
                    if (dialogo.abitudini.archivia(dialogo.abitudineId))
                        dialogo.close()
                }
            }
            Item { Layout.fillWidth: true }
            Button {
                flat: true
                text: qsTr("Annulla")
                Material.foreground: Stile.accento
                onClicked: dialogo.close()
            }
            PulsantePieno {
                text: qsTr("Salva")
                onClicked: dialogo.salva()
            }
        }
    }
}
