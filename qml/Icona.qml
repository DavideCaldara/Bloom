pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Shapes

// Icona a tratto disegnata da un tracciato SVG su una griglia 24×24.
Item {
    id: icona

    // Nome di una delle icone qui sotto.
    required property string nome
    property color colore: Stile.testoSecondario

    // Icone delle abitudini. I nomi si salvano nel database: si possono aggiungere, non cambiare.
    readonly property list<string> perAbitudini: ["foglia", "goccia", "mela", "tazza", "movimento", "cuore", "luna", "sole",
                                                  "libro", "matita", "musica", "telefono", "casa"]

    readonly property var tracciati: ({
        oggi: "M12 21v-10 M12 14c-5 0-8-3-8-8c5 0 8 3 8 8z M12 11c0-4 3-7 8-7c0 4-3 7-8 7z",
        diario: "M12 6.5c-2-1.7-5-2-8.5-2v13.5c3.5 0 6.5.3 8.5 2c2-1.7 5-2 8.5-2v-13.5c-3.5 0-6.5.3-8.5 2z M12 6.5v13.5",
        andamento: "M6 5h12a2 2 0 0 1 2 2v11a2 2 0 0 1-2 2h-12a2 2 0 0 1-2-2v-11a2 2 0 0 1 2-2z M4 10h16 M8 3v4 M16 3v4 M8 15l2.5 2 5-4",
        foglia: "M5 19c0-9 5-14 14-14c0 9-5 14-14 14z M5 19l8-8",
        goccia: "M12 3.5c3.5 4 6 7 6 10.5a6 6 0 0 1-12 0c0-3.5 2.5-6.5 6-10.5z",
        mela: "M12 8c-2-1.5-7-1-7 4.5c0 4 2.5 7.5 4.5 7.5c1 0 1.5-.5 2.5-.5s1.5.5 2.5.5c2 0 4.5-3.5 4.5-7.5c0-5.5-5-6-7-4.5z M12 8c0-2 1-3.5 3-4",
        tazza: "M5 8h11v7a4 4 0 0 1-4 4h-3a4 4 0 0 1-4-4z M16 10h1.5a2.5 2.5 0 0 1 0 5h-1.5 M9 3v2 M12 3v2",
        movimento: "M4 9v6 M7 7v10 M17 7v10 M20 9v6 M7 12h10",
        cuore: "M12 20c-5-3.6-8-6.6-8-10.2a4.3 4.3 0 0 1 8-2.3a4.3 4.3 0 0 1 8 2.3c0 3.6-3 6.6-8 10.2z",
        luna: "M19.5 14.5a8 8 0 1 1-10-10a6.5 6.5 0 0 0 10 10z",
        sole: "M16 12a4 4 0 1 1-8 0a4 4 0 1 1 8 0z M12 3v2 M12 19v2 M3 12h2 M19 12h2 M5.6 5.6l1.4 1.4 M17 17l1.4 1.4 M18.4 5.6l-1.4 1.4 M7 17l-1.4 1.4",
        libro: "M12 6.5c-2-1.7-5-2-8.5-2v13.5c3.5 0 6.5.3 8.5 2c2-1.7 5-2 8.5-2v-13.5c-3.5 0-6.5.3-8.5 2z M12 6.5v13.5",
        matita: "M4 20l1-4.5l10.5-10.5a2 2 0 0 1 3 0l.5.5a2 2 0 0 1 0 3l-10.5 10.5z M13.5 7l3.5 3.5",
        musica: "M9 18v-12l10-2v12 M9 18a2.5 2.5 0 1 1-5 0a2.5 2.5 0 1 1 5 0z M19 16a2.5 2.5 0 1 1-5 0a2.5 2.5 0 1 1 5 0z",
        telefono: "M8 3h8a1.5 1.5 0 0 1 1.5 1.5v15a1.5 1.5 0 0 1-1.5 1.5h-8a1.5 1.5 0 0 1-1.5-1.5v-15a1.5 1.5 0 0 1 1.5-1.5z M11 18h2",
        casa: "M4 11l8-7l8 7 M6 9.5v10h12v-10 M10 19.5v-5h4v5",
        nessuna: "M8 12h8",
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
            PathSvg { path: icona.tracciati[icona.nome] ?? "" }
        }
    }
}
