import QtQuick
import QtQuick.Controls

// Pulsante con la sola icona; il testo serve a chi usa un lettore di schermo.
AbstractButton {
    id: pulsante

    required property string nome

    implicitWidth: Stile.altezzaTocco
    implicitHeight: Stile.altezzaTocco
    opacity: enabled ? 1 : 0.3
    Accessible.name: text

    background: Rectangle {
        radius: height / 2
        color: pulsante.down || pulsante.visualFocus ? Stile.voceAttiva : Qt.alpha(Stile.voceAttiva, 0)
    }
    contentItem: Item {
        Icona {
            anchors.centerIn: parent
            nome: pulsante.nome
            colore: Stile.accento
        }
    }
}
