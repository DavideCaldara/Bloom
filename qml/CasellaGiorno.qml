import QtQuick
import QtQuick.Controls

// Un giorno del mese. Il colore occupa quasi tutta la casella, ma si tocca anche il bordo.
AbstractButton {
    id: casella

    required property string giorno
    required property int numero
    required property int colonna
    required property int settimana
    required property int aspetto
    required property bool modificabile
    required property string descrizione
    // Nel calendario, colore dell'abitudine; vuoto per i verdi del mosaico.
    property string colore
    // Se vero, il colore nuovo sfuma sul vecchio.
    property bool sfumata: true

    readonly property bool intenso: aspetto === ModelloGiorni.Intenso || aspetto === ModelloGiorni.Fatto
    readonly property bool senzaCasella: aspetto === ModelloGiorni.FuoriStorico
    readonly property bool futuro: aspetto === ModelloGiorni.Futuro
    readonly property color tinta: {
        switch (aspetto) {
        case ModelloGiorni.Chiaro: return Stile.mosaicoChiaro
        case ModelloGiorni.Medio: return Stile.mosaicoMedio
        case ModelloGiorni.Intenso: return Stile.mosaicoIntenso
        case ModelloGiorni.Fatto: return Stile.giornoFatto(colore)
        default: return Stile.riquadro
        }
    }
    // Il minimo riempie solo la metà sinistra.
    property color tintaSinistra: aspetto === ModelloGiorni.Minimo ? Stile.giornoMinimo(colore) : tinta
    property color tintaDestra: tinta

    Behavior on tintaSinistra { enabled: casella.sfumata; ColorAnimation { duration: 200 } }
    Behavior on tintaDestra { enabled: casella.sfumata; ColorAnimation { duration: 200 } }

    enabled: modificabile
    text: numero
    Accessible.name: descrizione

    background: Item {
        Rectangle {
            anchors.fill: parent
            anchors.margins: 2
            radius: 12
            visible: !casella.senzaCasella
            opacity: casella.futuro ? 0.4 : casella.down ? 0.7 : 1
            border.width: casella.visualFocus ? 2 : 0
            border.color: Stile.accento
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0; color: casella.tintaSinistra }
                GradientStop { position: 0.499; color: casella.tintaSinistra }
                GradientStop { position: 0.501; color: casella.tintaDestra }
                GradientStop { position: 1; color: casella.tintaDestra }
            }
        }
    }
    contentItem: Label {
        text: casella.text
        color: casella.intenso ? Stile.testoSuIntenso
                               : casella.futuro || casella.senzaCasella ? Stile.testoSecondario : Stile.testo
        opacity: casella.futuro ? 0.5 : casella.senzaCasella ? 0.7 : 1
        Behavior on color { enabled: casella.sfumata; ColorAnimation { duration: 200 } }
        font.pixelSize: Stile.testoNormale
        font.weight: Font.DemiBold
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}
