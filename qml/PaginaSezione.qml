import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Base di una sezione: titolo e, finché la sezione è vuota, un riquadro con una frase.
Page {
    id: pagina

    required property string messaggio

    background: null

    ColumnLayout {
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            margins: Stile.margine
        }
        spacing: Stile.margine

        Label {
            Layout.fillWidth: true
            text: pagina.title
            color: Stile.testo
            font.pixelSize: Stile.testoTitolo
            font.weight: Font.Bold
            wrapMode: Text.Wrap
            Accessible.role: Accessible.Heading
        }

        Pane {
            Layout.fillWidth: true
            padding: 24
            background: Rectangle {
                radius: Stile.raggioRiquadro
                color: Stile.riquadro
            }

            contentItem: Label {
                text: pagina.messaggio
                color: Stile.testoSecondario
                font.pixelSize: Stile.testoGrande
                wrapMode: Text.Wrap
            }
        }
    }
}
