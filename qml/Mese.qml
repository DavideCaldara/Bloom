pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Il mese mostrato, settimana da lunedì, con le frecce per cambiarlo. Sugli schermi
// stretti i margini si riducono, perché ogni giorno resti comodo da toccare.
ColumnLayout {
    id: mese

    required property AndamentoViewModel andamento
    required property ModelloGiorni giorni
    // Nel calendario, colore dell'abitudine; vuoto per i verdi del mosaico.
    property string colore
    signal giornoToccato(string giorno)

    // Mentre si cambia mese le caselle prendono subito i colori nuovi.
    property bool cambioMese: false

    function cambia(verso: int): void {
        cambioMese = true
        if (verso > 0)
            andamento.vaiAlSuccessivo()
        else
            andamento.vaiAlPrecedente()
        cambioMese = false
        entrata.parti(verso)
    }

    readonly property real lato: Math.max(Stile.altezzaTocco, Math.min(64, Math.floor((width - 2 * Stile.margine) / 7)))

    spacing: 4

    RowLayout {
        Layout.alignment: Qt.AlignHCenter
        Layout.preferredWidth: 7 * mese.lato
        spacing: 4

        PulsanteIcona {
            nome: "indietro"
            text: qsTr("Mese precedente")
            enabled: mese.andamento.haPrecedente
            onClicked: mese.cambia(-1)
        }
        Label {
            Layout.fillWidth: true
            text: mese.andamento.mese
            opacity: griglia.opacity
            color: Stile.testo
            font.pixelSize: 20
            font.weight: Font.Bold
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            Accessible.role: Accessible.Heading
        }
        PulsanteIcona {
            nome: "avanti"
            text: qsTr("Mese successivo")
            enabled: mese.andamento.haSuccessivo
            onClicked: mese.cambia(1)
        }
    }

    Row {
        Layout.alignment: Qt.AlignHCenter

        Repeater {
            model: [qsTr("lun"), qsTr("mar"), qsTr("mer"), qsTr("gio"), qsTr("ven"), qsTr("sab"), qsTr("dom")]

            delegate: Label {
                required property string modelData

                width: mese.lato
                text: modelData
                color: Stile.testoSecondario
                font.pixelSize: 13
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

    EntrataLaterale {
        id: entrata
        contenuto: griglia
        spostamento: spostamentoGriglia
    }

    Item {
        id: griglia
        Layout.alignment: Qt.AlignHCenter
        implicitWidth: 7 * mese.lato
        implicitHeight: mese.andamento.settimane * mese.lato
        transform: Translate { id: spostamentoGriglia }

        Repeater {
            model: mese.giorni

            delegate: CasellaGiorno {
                x: colonna * mese.lato
                y: settimana * mese.lato
                width: mese.lato
                height: mese.lato
                colore: mese.colore
                sfumata: !mese.cambioMese
                onClicked: mese.giornoToccato(giorno)
            }
        }
    }
}
