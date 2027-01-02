pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QtQuick.Window

// Umore, testo e salvataggio di una pagina di diario, di oggi o passata.
ColumnLayout {
    id: editor

    required property PaginaDiarioViewModel paginaDiario
    required property string suggerimento
    // Con la tastiera a schermo resta solo il necessario, per lasciare spazio al testo.
    readonly property bool tastieraAperta: InputMethod.visible
    // Una pagina già scritta si apre in lettura: un tocco sul testo non la modifica.
    property bool inModifica: false

    // Quanto la tastiera copre un elemento, se la finestra non si è già ristretta da sola.
    function copertura(elemento: Item): real {
        const tastiera = InputMethod.keyboardRectangle
        if (!InputMethod.visible || tastiera.height <= 0)
            return 0
        // Su Android il rettangolo può essere in pixel fisici: la tastiera è larga quanto la finestra.
        const scala = tastiera.width > elemento.Window.width * 1.2 ? elemento.Screen.devicePixelRatio : 1
        return Math.max(0, elemento.mapToItem(null, 0, elemento.height).y - tastiera.y / scala)
    }

    spacing: 10

    // Riempie il campo senza che questo sembri una modifica di chi scrive.
    function carica(): void {
        campo.caricamento = true
        InputMethod.commit()
        campo.text = paginaDiario.testo
        campo.caricamento = false
        scegliModo()
    }

    // In lettura se c'è qualcosa da rileggere ed è salvato, altrimenti in modifica.
    function scegliModo(): void {
        inModifica = !paginaDiario.salvata
    }

    function modifica(): void {
        inModifica = true
        campo.cursorPosition = campo.length
        campo.forceActiveFocus()
    }

    // Torna in lettura solo se il salvataggio riesce.
    function salva(): void {
        InputMethod.commit()
        if (!paginaDiario.salva())
            return
        // Lascia il campo, così la tastiera si chiude.
        campo.focus = false
        scegliModo()
    }

    Component.onCompleted: carica()
    // Rientrando nella sezione si ricomincia dalla lettura.
    onVisibleChanged: {
        if (visible) {
            paginaDiario.salva()
            scegliModo()
        }
    }

    Connections {
        target: editor.paginaDiario
        function onCaricata(): void { editor.carica() }
    }

    Label {
        Layout.fillWidth: true
        visible: editor.inModifica && !editor.tastieraAperta
        text: qsTr("Come ti senti?")
        color: Stile.testoSecondario
        wrapMode: Text.Wrap
    }
    SceltaUmore {
        Layout.fillWidth: true
        visible: editor.inModifica && !editor.tastieraAperta
        pagina: editor.paginaDiario
    }
    EtichettaUmore {
        visible: !editor.inModifica && text.length > 0
        umore: editor.paginaDiario.umore
        text: editor.paginaDiario.nomeUmore(editor.paginaDiario.umore)
    }

    Riquadro {
        Layout.fillWidth: true
        Layout.fillHeight: true
        padding: 4

        contentItem: Flickable {
            id: scorrimento

            // Quando lo spazio si restringe, per esempio con la tastiera, il cursore resta in vista.
            function mostraCursore(): void {
                if (!campo.activeFocus || campo.readOnly)
                    return
                const cursore = campo.cursorRectangle
                const fondo = cursore.y + cursore.height + campo.bottomPadding
                if (fondo > contentY + height)
                    contentY = fondo - height
                else if (cursore.y - campo.topPadding < contentY)
                    contentY = Math.max(0, cursore.y - campo.topPadding)
            }

            clip: true
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { }
            onHeightChanged: Qt.callLater(mostraCursore)

            TextArea.flickable: TextArea {
                id: campo

                property bool caricamento: false

                // Comprende la parola ancora in composizione sulla tastiera di Android,
                // che non è nel testo del campo ma andrebbe persa se l'app venisse chiusa.
                function comunica(): void {
                    if (caricamento)
                        return
                    editor.paginaDiario.scrivi(preeditText.length === 0 ? text
                        : text.slice(0, cursorPosition) + preeditText + text.slice(cursorPosition))
                }

                padding: 16
                topPadding: 16
                bottomPadding: 16
                background: null
                textFormat: TextEdit.PlainText
                wrapMode: TextEdit.Wrap
                readOnly: !editor.inModifica || !editor.paginaDiario.leggibile
                color: Stile.testo
                font.pixelSize: Stile.testoGrande
                Accessible.name: editor.suggerimento
                onTextChanged: comunica()
                onPreeditTextChanged: comunica()

                Label {
                    x: campo.leftPadding
                    y: campo.topPadding
                    width: campo.width - campo.leftPadding - campo.rightPadding
                    visible: campo.length === 0 && campo.preeditText.length === 0
                    text: editor.inModifica ? editor.suggerimento : qsTr("Solo l'umore")
                    color: Stile.testoSecondario
                    font.pixelSize: Stile.testoGrande
                    wrapMode: Text.Wrap
                    Accessible.ignored: true
                }
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        Icona {
            visible: editor.paginaDiario.errore.length === 0
            opacity: esito.opacity
            nome: "spunta"
            colore: Stile.accento
        }
        Label {
            id: esito

            readonly property bool mostrato: editor.paginaDiario.errore.length > 0 || editor.paginaDiario.salvata

            Layout.fillWidth: true
            text: editor.paginaDiario.errore.length > 0 ? editor.paginaDiario.errore : qsTr("Salvata")
            opacity: mostrato ? 1 : 0
            Accessible.ignored: !mostrato
            Behavior on opacity { NumberAnimation { duration: 180 } }
            textFormat: Text.PlainText
            color: editor.paginaDiario.errore.length > 0 ? Stile.testo : Stile.testoSecondario
            wrapMode: Text.Wrap
        }
        PulsantePieno {
            text: editor.inModifica ? qsTr("Salva pagina") : qsTr("Modifica")
            onClicked: {
                if (editor.inModifica)
                    editor.salva()
                else
                    editor.modifica()
            }
        }
    }
}
