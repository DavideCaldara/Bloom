import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Diario: la pagina di oggi e l'accesso a quelle passate.
Page {
    id: pagina

    required property DiarioViewModel diario
    signal passateRichieste()

    title: qsTr("Diario")
    background: null

    ColumnLayout {
        anchors {
            fill: parent
            margins: Stile.margine
            bottomMargin: 10 + editor.copertura(pagina)
        }
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            visible: !editor.tastieraAperta

            Label {
                Layout.fillWidth: true
                text: pagina.title
                color: Stile.testo
                font.pixelSize: Stile.testoTitolo
                font.weight: Font.Bold
                wrapMode: Text.Wrap
                Accessible.role: Accessible.Heading
            }
            Button {
                flat: true
                text: qsTr("Pagine passate")
                Material.foreground: Stile.accento
                onClicked: pagina.passateRichieste()
            }
        }
        Label {
            Layout.fillWidth: true
            text: pagina.diario.oggi.data
            color: Stile.testoSecondario
            font.pixelSize: Stile.testoGrande
            wrapMode: Text.Wrap
        }

        EditorPagina {
            id: editor
            Layout.fillWidth: true
            Layout.fillHeight: true
            paginaDiario: pagina.diario.oggi
            suggerimento: qsTr("Scrivi quello che vuoi, anche poco.")
        }
    }
}
