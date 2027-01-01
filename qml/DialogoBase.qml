import QtQuick
import QtQuick.Controls

// Dialogo al centro della finestra; sale in alto quando c'è la tastiera a schermo.
Dialog {
    id: dialogo

    readonly property real larghezzaFinestra: parent ? parent.width : 420
    readonly property real altezzaFinestra: parent ? parent.height : 600

    parent: Overlay.overlay
    modal: true
    width: Math.min(420, larghezzaFinestra - 2 * Stile.margine)
    x: Math.round((larghezzaFinestra - width) / 2)
    y: InputMethod.visible ? parent.SafeArea.margins.top + 12 : Math.round((altezzaFinestra - height) / 2)
    padding: 24
    topPadding: 16

    Overlay.modal: Rectangle {
        color: Stile.velo
        Behavior on opacity { NumberAnimation { duration: 150 } }
    }
    background: Rectangle {
        radius: Stile.raggioRiquadro
        color: Stile.riquadro
    }
    header: Label {
        text: dialogo.title
        textFormat: Text.PlainText
        color: Stile.testo
        font.pixelSize: 20
        font.weight: Font.Bold
        wrapMode: Text.Wrap
        padding: 24
        bottomPadding: 0
        Accessible.role: Accessible.Heading
    }
}
