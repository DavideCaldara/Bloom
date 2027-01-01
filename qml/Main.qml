pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

// Finestra dell'app: tre sezioni con la navigazione in basso, più le pagine
// che si aprono sopra.
ApplicationWindow {
    id: finestra

    required property OggiViewModel oggi
    required property AbitudiniViewModel abitudini
    required property DiarioViewModel diario
    required property AndamentoViewModel andamento
    required property BloomViewModel bloom
    required property BackupViewModel backup
    required property PreferenzeViewModel preferenze

    property int sezione: 0
    property int sezionePrecedente: 0
    property bool chiusuraRifiutata: false

    // La pagina di diario resta aperta finché il suo testo non è salvato.
    function chiudiPagina(): void {
        if (diario.passata.salva())
            pila.pop()
    }

    onSezioneChanged: {
        diario.aggiornaGiorno()
        entrataSezione.parti(sezione > sezionePrecedente ? 1 : -1)
        sezionePrecedente = sezione
    }

    // Se il diario non si salva, la prima volta la finestra resta aperta e lo mostra.
    onClosing: chiusura => {
        if (backup.pronto || diario.salvaTutto() || chiusuraRifiutata)
            return
        chiusuraRifiutata = true
        chiusura.accepted = false
        if (pila.depth === 1)
            sezione = 1
    }

    // Fuori dal diario nessuno sta scrivendo: la sua pagina segue la giornata mostrata in Oggi.
    Connections {
        target: finestra.oggi
        function onCambiato(): void {
            if (finestra.sezione !== 1)
                finestra.diario.aggiornaGiorno()
        }
    }

    width: 412
    height: 860
    minimumWidth: 320
    minimumHeight: 480
    visible: true
    title: qsTr("Bloom")

    color: Stile.sfondo
    font.family: Stile.carattere
    font.pixelSize: Stile.testoNormale
    Material.theme: Stile.scuro ? Material.Dark : Material.Light
    Material.primary: Stile.accento
    Material.accent: Stile.accento
    Material.background: Stile.sfondo
    Material.foreground: Stile.testo

    StackView {
        id: pila
        anchors.fill: parent

        // Le schede stanno in un contenitore: la pila anima lui, EntrataLaterale il loro contenuto.
        initialItem: Item {
            StackLayout {
                id: sezioni
                anchors.fill: parent
                currentIndex: finestra.sezione
                transform: Translate { id: spostamentoSezione }

                PaginaOggi {
                    oggi: finestra.oggi
                    abitudini: finestra.abitudini
                    paginaDiario: finestra.diario.oggi
                    bloom: finestra.bloom
                    onGestioneRichiesta: pila.push(gestioneAbitudini)
                    onDiarioRichiesto: finestra.sezione = 1
                    onImpostazioniRichieste: {
                        finestra.backup.togliMessaggio()
                        pila.push(impostazioni)
                    }
                }
                PaginaDiario {
                    diario: finestra.diario
                    onPassateRichieste: {
                        finestra.diario.aggiornaGiorno()
                        pila.push(paginePassate)
                    }
                }
                PaginaAndamento {
                    andamento: finestra.andamento
                    bloom: finestra.bloom
                    onCalendarioRichiesto: pila.push(calendarioAbitudine)
                }
            }
            EntrataLaterale {
                id: entrataSezione
                contenuto: sezioni
                spostamento: spostamentoSezione
            }
        }
    }

    Component {
        id: gestioneAbitudini

        PaginaAbitudini {
            abitudini: finestra.abitudini
            onIndietro: finestra.chiudiPagina()
        }
    }

    Component {
        id: paginePassate

        PaginePassate {
            diario: finestra.diario
            onIndietro: finestra.chiudiPagina()
            onPaginaAperta: pila.push(paginaPassata)
        }
    }

    Component {
        id: paginaPassata

        PaginaPassata {
            diario: finestra.diario
            onIndietro: finestra.chiudiPagina()
        }
    }

    Component {
        id: calendarioAbitudine

        PaginaCalendario {
            andamento: finestra.andamento
            onIndietro: finestra.chiudiPagina()
        }
    }

    Component {
        id: impostazioni

        PaginaImpostazioni {
            backup: finestra.backup
            preferenze: finestra.preferenze
            onIndietro: finestra.chiudiPagina()
            onNovitaRichiesta: pila.push(novita)
        }
    }

    Component {
        id: novita

        PaginaNovita {
            onIndietro: finestra.chiudiPagina()
        }
    }

    // Dopo la conferma si può solo chiudere: quello che si scrive ora andrebbe perso.
    DialogoBase {
        visible: finestra.backup.pronto
        closePolicy: Popup.NoAutoClose
        title: qsTr("Il backup è pronto")

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                Layout.fillWidth: true
                text: qsTr("Chiudi Bloom e riaprila: troverai i dati del backup.")
                color: Stile.testo
                wrapMode: Text.Wrap
            }
            PulsantePieno {
                Layout.alignment: Qt.AlignRight
                text: qsTr("Chiudi Bloom")
                onClicked: Qt.quit()
            }
        }
    }

    DialogoBase {
        id: esitoRipristino
        title: finestra.backup.titoloEsito
        Component.onCompleted: {
            if (title.length > 0)
                open()
        }

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                Layout.fillWidth: true
                visible: text.length > 0
                text: finestra.backup.testoEsito
                color: Stile.testo
                wrapMode: Text.Wrap
            }
            Button {
                Layout.alignment: Qt.AlignRight
                flat: true
                text: qsTr("Chiudi")
                Material.foreground: Stile.accento
                onClicked: esitoRipristino.close()
            }
        }
    }

    footer: BarraNavigazione {
        visible: pila.depth === 1
        sezione: finestra.sezione
        onSezioneScelta: indice => finestra.sezione = indice
    }

    // Tasto «indietro» di Android, o Esc sul PC: chiude la pagina aperta sopra,
    // poi torna a Oggi; da Oggi lascia che Android mandi l'app in secondo piano.
    Shortcut {
        sequences: ["Back", "Esc"]
        enabled: !finestra.backup.pronto && (pila.depth > 1 || finestra.sezione !== 0)
        onActivated: {
            if (pila.depth > 1)
                finestra.chiudiPagina()
            else
                finestra.sezione = 0
        }
    }
}
