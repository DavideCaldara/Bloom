pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// I tre umori, facoltativi: un tocco sceglie, un secondo tocco toglie.
RowLayout {
    id: scelta

    required property PaginaDiarioViewModel pagina

    spacing: 8

    Repeater {
        model: [PaginaDiarioViewModel.Pesante, PaginaDiarioViewModel.CosiCosi, PaginaDiarioViewModel.Serena]

        delegate: AbstractButton {
            id: voce

            required property int modelData
            readonly property bool scelto: scelta.pagina.umore === modelData

            Layout.fillWidth: true
            Layout.preferredWidth: 1
            Layout.minimumHeight: Stile.altezzaTocco
            enabled: scelta.pagina.leggibile
            text: scelta.pagina.nomeUmore(modelData)
            Accessible.role: Accessible.CheckBox
            Accessible.name: text
            Accessible.checkable: true
            Accessible.checked: scelto
            onClicked: scelta.pagina.toccaUmore(modelData)

            background: Rectangle {
                radius: height / 2
                color: Stile.coloreUmore(voce.modelData)
                border.width: voce.scelto || voce.visualFocus ? 2 : 0
                border.color: Stile.accento
            }
            contentItem: Label {
                text: voce.text
                color: Stile.testo
                font.weight: voce.scelto ? Font.Bold : Font.Medium
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
        }
    }
}
