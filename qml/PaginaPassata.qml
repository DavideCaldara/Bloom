import QtQuick
import QtQuick.Controls

// Una pagina di diario di un giorno passato, da rileggere o modificare.
Page {
    id: pagina

    required property DiarioViewModel diario
    signal indietro()

    title: diario.passata.data
    background: Rectangle { color: Stile.sfondo }

    header: IntestazionePagina {
        titolo: pagina.title
        onIndietro: pagina.indietro()
    }

    EditorPagina {
        id: editor
        anchors {
            fill: parent
            margins: Stile.margine
            bottomMargin: 10 + Math.max(pagina.SafeArea.margins.bottom, editor.copertura(pagina))
        }
        paginaDiario: pagina.diario.passata
        suggerimento: qsTr("Scrivi quello che vuoi ricordare.")
    }
}
