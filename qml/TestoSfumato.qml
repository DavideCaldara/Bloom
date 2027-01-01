import QtQuick
import QtQuick.Controls

// Testo che, quando cambia, sfuma in quello nuovo.
Label {
    id: etichetta

    required property string frase

    Accessible.name: frase
    Component.onCompleted: text = frase
    onFraseChanged: {
        if (visible && text.length > 0) {
            cambio.restart()
        } else {
            cambio.stop()
            text = frase
            opacity = 1
        }
    }

    SequentialAnimation {
        id: cambio

        NumberAnimation { target: etichetta; property: "opacity"; to: 0; duration: 100 }
        ScriptAction { script: etichetta.text = etichetta.frase }
        NumberAnimation { target: etichetta; property: "opacity"; to: 1; duration: 180 }
    }
}
