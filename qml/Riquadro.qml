import QtQuick
import QtQuick.Controls

// Riquadro chiaro con gli angoli arrotondati.
Pane {
    padding: Stile.margine
    background: Rectangle {
        radius: Stile.raggioRiquadro
        color: Stile.riquadro
    }
}
