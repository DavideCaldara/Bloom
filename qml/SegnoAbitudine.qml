import QtQuick

// Icona di un'abitudine nel suo colore, oppure un punto se c'è solo il colore.
Item {
    id: segno

    required property string colore
    required property string icona

    implicitWidth: 24
    implicitHeight: 24
    visible: colore.length > 0 || icona.length > 0

    Icona {
        visible: segno.icona.length > 0
        nome: segno.icona
        colore: Stile.coloreAbitudine(segno.colore)
    }
    Rectangle {
        anchors.centerIn: parent
        visible: segno.icona.length === 0
        width: 14
        height: 14
        radius: 7
        color: Stile.coloreAbitudine(segno.colore)
    }
}
