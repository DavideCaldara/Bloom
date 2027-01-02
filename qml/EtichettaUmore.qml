import QtQuick
import QtQuick.Controls

// L'umore di una pagina di diario, solo da leggere.
Label {
    id: etichetta

    required property int umore

    color: Stile.testo
    font.pixelSize: 13
    leftPadding: 10
    rightPadding: 10
    topPadding: 4
    bottomPadding: 4
    background: Rectangle {
        radius: height / 2
        color: Stile.coloreUmore(etichetta.umore)
    }
}
