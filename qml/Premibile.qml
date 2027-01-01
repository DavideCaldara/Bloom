import QtQuick
import QtQuick.Controls

// Riga o pulsante che cede appena sotto il dito.
AbstractButton {
    id: premibile

    scale: down ? 0.97 : 1
    Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutQuad } }
}
