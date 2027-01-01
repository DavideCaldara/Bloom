import QtQuick

// Segno di un'abitudine: cerchio vuoto, mezzo o pieno. Quando si segna si
// riempie e fa un piccolo respiro.
Item {
    id: cerchio

    required property int stato
    property color tinta: Stile.accento
    property bool pronto: false

    implicitWidth: 30
    implicitHeight: 30

    onStatoChanged: {
        if (pronto && stato !== ModelloAbitudini.NonSegnato)
            respiro.restart()
    }
    Component.onCompleted: pronto = true

    SequentialAnimation {
        id: respiro
        NumberAnimation { target: cerchio; property: "scale"; to: 1.25; duration: 140; easing.type: Easing.OutQuad }
        NumberAnimation { target: cerchio; property: "scale"; to: 1; duration: 260; easing.type: Easing.OutBack }
    }

    // Metà sinistra, per il minimo.
    Item {
        width: parent.width / 2
        height: parent.height
        clip: true
        opacity: cerchio.stato === ModelloAbitudini.Minimo ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 180 } }

        Rectangle {
            width: cerchio.width
            height: cerchio.height
            radius: width / 2
            color: cerchio.tinta
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        color: cerchio.tinta
        scale: cerchio.stato === ModelloAbitudini.Fatto ? 1 : 0
        Behavior on scale { NumberAnimation { duration: 180; easing.type: Easing.OutQuad } }

        Icona {
            anchors.centerIn: parent
            scale: 0.8
            nome: "spunta"
            colore: Stile.riquadro
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        color: "transparent"
        border.width: 2
        border.color: cerchio.tinta
    }
}
