pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Finestra dell'app: tre sezioni con la navigazione in basso, più le pagine
// che si aprono sopra.
ApplicationWindow {
    id: finestra

    required property OggiViewModel oggi
    required property AbitudiniViewModel abitudini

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

    StackView {
        id: pila
        anchors.fill: parent

        initialItem: StackLayout {
            currentIndex: finestra.sezione

            PaginaOggi {
                oggi: finestra.oggi
                abitudini: finestra.abitudini
                onGestioneRichiesta: pila.push(gestioneAbitudini)
                onDiarioRichiesto: finestra.sezione = 1
            }
            PaginaDiario { }
            PaginaAndamento { }
        }
    }

    Component {
        id: gestioneAbitudini

        PaginaAbitudini {
            abitudini: finestra.abitudini
            onIndietro: pila.pop()
        }
    }

    footer: BarraNavigazione {
        visible: pila.depth === 1
        sezione: finestra.sezione
        onSezioneScelta: indice => finestra.sezione = indice
    }

    // Tasto «indietro» di Android, o Esc sul PC: chiude la pagina aperta sopra,
    // poi torna a Oggi; da Oggi lascia che Android mandi l'app in secondo piano.
    Shortcut {
        sequences: ["Back", "Esc"]
        enabled: pila.depth > 1 || finestra.sezione !== 0
        onActivated: {
            if (pila.depth > 1)
                pila.pop()
            else
                finestra.sezione = 0
        }
    }
}
