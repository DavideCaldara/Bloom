import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Riga di un'abitudine in un giorno: un tocco la segna, una pressione lunga apre gli stati.
AbstractButton {
    id: riga

    required property int abitudineId
    required property string nome
    required property string dettaglio
    required property int stato
    required property bool daEvitare
    required property string descrizioneMinimo
    property color fondo: Stile.riquadro

    padding: 16
    text: nome
    Accessible.name: nome
    Accessible.description: dettaglio

    background: Rectangle {
        radius: Stile.raggioRiga
        color: riga.down || riga.visualFocus ? Stile.voceAttiva : riga.fondo
        Behavior on color { ColorAnimation { duration: 120 } }
    }

    contentItem: RowLayout {
        spacing: 16

        Cerchio { stato: riga.stato }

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
    }
}
