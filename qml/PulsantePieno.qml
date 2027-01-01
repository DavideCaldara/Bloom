import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material

// Pulsante principale, color accento. Il testo non è quello di Material, che nel tema
// scuro resta bianco e sull'accento chiaro non si legge.
Button {
    id: pulsante

    highlighted: true
    contentItem: Label {
        text: pulsante.text
        font: pulsante.font
        color: Stile.testoSuAccento
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
