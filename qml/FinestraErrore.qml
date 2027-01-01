import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Mostrata quando il database non si apre: senza dati l'app non può partire.
ApplicationWindow {
    id: finestra

    required property string messaggio

    width: 412
    height: 480
    visible: true
    title: qsTr("Bloom")
    color: Stile.sfondo
    font.family: Stile.carattere
    font.pixelSize: Stile.testoNormale
    Material.theme: Stile.scuro ? Material.Dark : Material.Light

    Riquadro {
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            margins: Stile.margine
        }

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                Layout.fillWidth: true
                text: qsTr("Non riesco ad aprire i tuoi dati")
                color: Stile.testo
                font.pixelSize: 20
                font.weight: Font.Bold
                wrapMode: Text.Wrap
            }
            Label {
                Layout.fillWidth: true
                text: qsTr("Il file non è stato toccato. Chiudi Bloom e riprova.")
                color: Stile.testo
                wrapMode: Text.Wrap
            }
            Label {
                Layout.fillWidth: true
                text: finestra.messaggio
                textFormat: Text.PlainText
                color: Stile.testoSecondario
                wrapMode: Text.Wrap
            }
        }
    }
}
