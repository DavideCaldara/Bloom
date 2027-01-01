import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material

// Campo di testo su fondo tenue, con il bordo d'accento quando si scrive.
TextField {
    id: campo

    Material.containerStyle: Material.Filled
    font.pixelSize: Stile.testoGrande
    placeholderTextColor: activeFocus ? Stile.accento : Stile.testoSecondario

    background: Rectangle {
        implicitHeight: 56
        radius: 14
        color: Stile.sfondo
        border.width: campo.activeFocus ? 2 : 0
        border.color: Stile.accento
    }
}
