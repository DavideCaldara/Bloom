pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Shapes

// Icona a tratto disegnata da un tracciato SVG su una griglia 24×24.
Item {
    id: icona

    // Nome di una delle icone qui sotto.
    required property string nome
    property color colore: Stile.testoSecondario

    readonly property var tracciati: ({
        oggi: "M12 21v-10 M12 14c-5 0-8-3-8-8c5 0 8 3 8 8z M12 11c0-4 3-7 8-7c0 4-3 7-8 7z",
        diario: "M12 6.5c-2-1.7-5-2-8.5-2v13.5c3.5 0 6.5.3 8.5 2c2-1.7 5-2 8.5-2v-13.5c-3.5 0-6.5.3-8.5 2z M12 6.5v13.5",
        andamento: "M6 5h12a2 2 0 0 1 2 2v11a2 2 0 0 1-2 2h-12a2 2 0 0 1-2-2v-11a2 2 0 0 1 2-2z M4 10h16 M8 3v4 M16 3v4 M8 15l2.5 2 5-4",
        spunta: "M5 12.5l4.5 4.5 9.5-10",
        indietro: "M15 5l-7 7 7 7",
        su: "M6 15l6-6 6 6",
        giu: "M6 9l6 6 6-6",
        avanti: "M9 5l7 7-7 7",
        impostazioni: "M10.2 5.2L10.5 2.6L13.5 2.6L13.8 5.2L15.5 5.9L17.6 4.3L19.7 6.4L18.1 8.5L18.8 10.2L21.4 10.5L21.4 13.5L18.8 13.8L18.1 15.5L19.7 17.6L17.6 19.7L15.5 18.1L13.8 18.8L13.5 21.4L10.5 21.4L10.2 18.8L8.5 18.1L6.4 19.7L4.3 17.6L5.9 15.5L5.2 13.8L2.6 13.5L2.6 10.5L5.2 10.2L5.9 8.5L4.3 6.4L6.4 4.3L8.5 5.9z M15 12a3 3 0 1 1-6 0a3 3 0 1 1 6 0z"
    })

    implicitWidth: 24
    implicitHeight: 24

    Shape {
        width: 24
        height: 24
        anchors.centerIn: parent
        preferredRendererType: Shape.CurveRenderer

        ShapePath {
            strokeColor: icona.colore
            strokeWidth: 2
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            PathSvg { path: icona.tracciati[icona.nome] }
        }
    }
}
