import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Intestazione delle pagine che si aprono sopra le sezioni: freccia indietro e titolo.
RowLayout {
    id: intestazione

    required property string titolo
    signal indietro()

    spacing: 4

    PulsanteIcona {
        Layout.leftMargin: 8
        Layout.topMargin: 12
        nome: "indietro"
        text: qsTr("Indietro")
        onClicked: intestazione.indietro()
    }
    Label {
        Layout.fillWidth: true
        Layout.topMargin: 12
        Layout.rightMargin: Stile.margine
        text: intestazione.titolo
        textFormat: Text.PlainText
        color: Stile.testo
        font.pixelSize: Stile.testoTitolo
        font.weight: Font.Bold
        wrapMode: Text.Wrap
        Accessible.role: Accessible.Heading
    }
}
