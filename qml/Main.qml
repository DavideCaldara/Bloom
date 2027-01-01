import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Finestra dell'app: tre sezioni con la navigazione in basso.
ApplicationWindow {
    id: finestra

    property int sezione: 0

    width: 412
    height: 860
    minimumWidth: 320
    minimumHeight: 480
    visible: true
    title: qsTr("Bloom")

    color: Stile.sfondo
    font.family: Stile.carattere
    font.pixelSize: Stile.testoNormale
    Material.theme: Material.Light
    Material.primary: Stile.accento
    Material.accent: Stile.accento
    Material.background: Stile.sfondo
    Material.foreground: Stile.testo

    StackLayout {
        anchors.fill: parent
        currentIndex: finestra.sezione

        PaginaOggi { }
        PaginaDiario { }
        PaginaAndamento { }
    }

    footer: BarraNavigazione {
        sezione: finestra.sezione
        onSezioneScelta: indice => finestra.sezione = indice
    }

    // Tasto «indietro» di Android: torna a Oggi; da Oggi lascia che Android
    // mandi l'app in secondo piano.
    Shortcut {
        sequences: ["Back"]
        enabled: Qt.platform.os === "android" && finestra.sezione !== 0
        onActivated: finestra.sezione = 0
    }
}
