import QtQuick

// Bloom, la piantina. Se è animata, a ogni cambio di stadio il disegno nuovo
// sfuma sul vecchio con una lieve crescita.
Item {
    id: piantina

    // Indice dello stadio, come in BloomViewModel.
    required property int stadio
    required property string nomeStadio
    property bool animata: false

    property int ultimoStadio: -1

    function segui(): void {
        if (animata && ultimoStadio >= 0 && ultimoStadio !== stadio) {
            precedente.stadio = ultimoStadio
            precedente.opacity = 1
            attuale.opacity = 0
            passaggio.restart()
        }
        attuale.stadio = stadio
        ultimoStadio = stadio
    }

    implicitWidth: 160
    implicitHeight: 170
    Accessible.role: Accessible.Graphic
    Accessible.name: qsTr("Bloom sorride. Stadio: %1").arg(nomeStadio)

    onStadioChanged: segui()
    Component.onCompleted: segui()

    // I livelli fanno sfumare ogni disegno come un'immagine sola.
    DisegnoBloom {
        id: precedente
        anchors.fill: parent
        visible: passaggio.running
        layer.enabled: passaggio.running
        layer.smooth: true
    }
    DisegnoBloom {
        id: attuale
        anchors.fill: parent
        transformOrigin: Item.Bottom
        layer.enabled: passaggio.running
        layer.smooth: true
    }

    SequentialAnimation {
        id: passaggio

        PauseAnimation { duration: 200 }
        ParallelAnimation {
            NumberAnimation {
                target: precedente
                property: "opacity"
                to: 0
                duration: 700
                easing.type: Easing.InQuad
            }
            NumberAnimation {
                target: attuale
                property: "opacity"
                to: 1
                duration: 500
                easing.type: Easing.OutQuad
            }
            NumberAnimation {
                target: attuale
                property: "scale"
                from: 0.88
                to: 1
                duration: 800
                easing.type: Easing.OutBack
            }
        }
    }
}
