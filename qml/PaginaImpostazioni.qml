pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Dialogs
import QtQuick.Layouts

// Impostazioni: backup, ripristino, novità e versione.
Page {
    id: pagina

    required property BackupViewModel backup
    required property PreferenzeViewModel preferenze
    signal indietro()
    signal novitaRichiesta()

    title: qsTr("Impostazioni")
    background: Rectangle { color: Stile.sfondo }

    header: IntestazionePagina {
        titolo: pagina.title
        onIndietro: pagina.indietro()
    }

    component Voce: Premibile {
        id: voce

        required property string descrizione

        Layout.fillWidth: true
        padding: 16
        leftPadding: 20
        Accessible.name: text
        Accessible.description: descrizione

        background: Rectangle {
            radius: Stile.raggioRiga
            color: voce.down || voce.visualFocus ? Stile.voceAttiva : Stile.riquadro
        }
        contentItem: RowLayout {
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2

                Label {
                    Layout.fillWidth: true
                    text: voce.text
                    color: Stile.testo
                    font.pixelSize: Stile.testoGrande
                    font.weight: Font.DemiBold
                    wrapMode: Text.Wrap
                }
                Label {
                    Layout.fillWidth: true
                    text: voce.descrizione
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

    component SceltaTema: Premibile {
        id: scelta

        required property int tema
        readonly property bool attuale: pagina.preferenze.tema === tema

        Layout.fillWidth: true
        Layout.minimumHeight: Stile.altezzaTocco
        leftPadding: 8
        rightPadding: 8
        Accessible.role: Accessible.RadioButton
        Accessible.name: text
        Accessible.checkable: true
        Accessible.checked: attuale
        onClicked: pagina.preferenze.tema = tema

        background: Rectangle {
            radius: height / 2
            color: scelta.attuale ? Stile.voceAttiva : Stile.sfondo

            Rectangle {
                anchors.fill: parent
                radius: parent.radius
                color: "transparent"
                border.width: 2
                border.color: Stile.accento
                opacity: scelta.attuale || scelta.visualFocus ? 1 : 0
                Behavior on opacity { NumberAnimation { duration: 180 } }
            }
        }
        contentItem: Label {
            text: scelta.text
            color: Stile.testo
            font.weight: scelta.attuale ? Font.Bold : Font.Medium
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    FileDialog {
        id: sceltaDestinazione
        title: qsTr("Esporta backup")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "db"
        onAccepted: pagina.backup.esporta(selectedFile)
    }

    // Senza filtri: Android potrebbe non riconoscere il tipo del file e non farlo scegliere.
    FileDialog {
        id: sceltaBackup
        title: qsTr("Ripristina backup")
        fileMode: FileDialog.OpenFile
        onAccepted: {
            if (pagina.backup.controlla(selectedFile))
                conferma.open()
        }
    }

    DialogoBase {
        id: avviso
        title: qsTr("Prima di esportare")

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                Layout.fillWidth: true
                text: qsTr("Il file contiene tutto, anche il diario, e non è cifrato: chi lo apre può leggerlo. Conservalo in un posto sicuro.")
                color: Stile.testo
                wrapMode: Text.Wrap
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 8

                Button {
                    flat: true
                    text: qsTr("Annulla")
                    Material.foreground: Stile.accento
                    onClicked: avviso.close()
                }
                PulsantePieno {
                    text: qsTr("Scegli dove")
                    onClicked: {
                        avviso.close()
                        sceltaDestinazione.selectedFile = pagina.backup.fileProposto()
                        sceltaDestinazione.open()
                    }
                }
            }
        }
    }

    DialogoBase {
        id: conferma
        title: qsTr("Ripristinare questo backup?")
        // Comunque si chiuda, la copia non confermata si toglie.
        onClosed: pagina.backup.annulla()

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                Layout.fillWidth: true
                text: pagina.backup.descrizione
                textFormat: Text.PlainText
                color: Stile.testo
                wrapMode: Text.Wrap
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 8

                Button {
                    flat: true
                    text: qsTr("Annulla")
                    Material.foreground: Stile.accento
                    onClicked: conferma.close()
                }
                PulsantePieno {
                    text: qsTr("Ripristina")
                    onClicked: {
                        pagina.backup.conferma()
                        conferma.close()
                    }
                }
            }
        }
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

            Riquadro {
                Layout.fillWidth: true
                padding: 16
                leftPadding: 20
                rightPadding: 20

                contentItem: ColumnLayout {
                    spacing: 2

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Tema")
                        color: Stile.testo
                        font.pixelSize: Stile.testoGrande
                        font.weight: Font.DemiBold
                    }
                    Label {
                        Layout.fillWidth: true
                        text: qsTr("In automatico segue quello del telefono.")
                        color: Stile.testoSecondario
                        wrapMode: Text.Wrap
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Layout.topMargin: 8
                        spacing: 8

                        SceltaTema { text: qsTr("Automatico"); tema: PreferenzeViewModel.ComeIlTelefono }
                        SceltaTema { text: qsTr("Chiaro"); tema: PreferenzeViewModel.Chiaro }
                        SceltaTema { text: qsTr("Scuro"); tema: PreferenzeViewModel.Scuro }
                    }
                }
            }
            Voce {
                text: qsTr("Esporta backup")
                descrizione: qsTr("Salva una copia dei tuoi dati in un file.")
                onClicked: {
                    if (pagina.backup.inizia())
                        avviso.open()
                }
            }
            Voce {
                text: qsTr("Ripristina backup")
                descrizione: qsTr("Riprendi i dati da un file salvato.")
                onClicked: {
                    if (pagina.backup.inizia())
                        sceltaBackup.open()
                }
            }
            Label {
                Layout.fillWidth: true
                Layout.leftMargin: 20
                Layout.rightMargin: 20
                visible: text.length > 0
                text: pagina.backup.messaggio
                textFormat: Text.PlainText
                color: Stile.testo
                wrapMode: Text.Wrap
                Accessible.role: Accessible.AlertMessage
            }
            Voce {
                Layout.topMargin: 10
                text: qsTr("Novità")
                descrizione: qsTr("Cosa c'è in questa versione.")
                onClicked: pagina.novitaRichiesta()
            }
            Label {
                Layout.fillWidth: true
                Layout.topMargin: 10
                text: qsTr("Bloom %1").arg(Application.version)
                color: Stile.testoSecondario
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }
}
