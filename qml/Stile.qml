pragma Singleton

import QtQuick

// Colori, caratteri e forme comuni (specifica, sezione 7). I colori seguono il tema del telefono.
QtObject {
    readonly property bool scuro: Application.styleHints.colorScheme === Qt.ColorScheme.Dark

    readonly property color sfondo: scuro ? "#141719" : "#E8F0EC"
    readonly property color riquadro: scuro ? "#1F2427" : "#F8FBF9"
    readonly property color testo: scuro ? "#E8ECEA" : "#22403A"
    readonly property color testoSecondario: scuro ? "#A3AAA8" : "#4F6A63"
    readonly property color accento: scuro ? "#5FD4B0" : "#35705A"
    // Sui pulsanti pieni, color accento.
    readonly property color testoSuAccento: scuro ? "#141719" : "#FFFFFF"
    readonly property color voceAttiva: scuro ? "#17382F" : "#CBDFD5"
    // Copre la pagina dietro una finestra aperta.
    readonly property color velo: scuro ? "#99000000" : "#99303030"

    // Indicizzati come PaginaDiarioViewModel.UmoreScelto: nessuno, pesante, così così, sereno.
    readonly property list<color> umori: scuro ? ["transparent", "#363D54", "#43463A", "#1F4F42"]
                                               : ["transparent", "#D9DEEA", "#E4E8DC", "#CFE6D6"]

    readonly property color mosaicoChiaro: scuro ? "#1D4A3E" : "#BFE0C8"
    readonly property color mosaicoMedio: scuro ? "#2A725E" : "#7DB496"
    readonly property color mosaicoIntenso: scuro ? "#5FD4B0" : "#478167"
    readonly property color testoSuIntenso: scuro ? "#141719" : "#FFFFFF"

    // Bloom: il viso sta sul corpo, che non cambia con il tema, quindi resta sempre scuro.
    readonly property color visoBloom: "#22403A"
    readonly property color gamboBloom: scuro ? "#4FA88C" : "#35705A"
    readonly property color ombraBloom: scuro ? "#14181A" : "#B5CFC2"
    readonly property color petalo: "#F2C3AE"
    readonly property color cuoreFiore: "#F3DC9A"

    readonly property string carattere: "Nunito"
    readonly property int testoTitolo: 28
    readonly property int testoGrande: 17
    readonly property int testoNormale: 15

    readonly property int raggioRiquadro: 24
    readonly property int raggioRiga: 18
    readonly property int margine: 20
    readonly property int altezzaTocco: 44

    // Nomi salvati con le abitudini: si possono aggiungere, non cambiare. Senza scelta vale l'accento.
    readonly property list<string> coloriAbitudine: ["", "azzurro", "lilla", "malva", "pesca", "miele"]

    function coloreAbitudine(nome: string): color {
        switch (nome) {
        case "azzurro": return scuro ? "#8CC4F0" : "#2F6F9F"
        case "lilla": return scuro ? "#C3A6EE" : "#7458A8"
        case "malva": return scuro ? "#E6A3CE" : "#96487F"
        case "pesca": return scuro ? "#F2B48E" : "#A65A2A"
        case "miele": return scuro ? "#E3C66A" : "#826400"
        default: return accento
        }
    }

    // Giorni del calendario di un'abitudine. Senza scelta valgono i verdi del mosaico.
    function giornoFatto(nome: string): color {
        return nome.length > 0 ? coloreAbitudine(nome) : mosaicoIntenso
    }

    // Lo stesso colore attenuato sul riquadro, quanto basta perché il numero si legga.
    function giornoMinimo(nome: string): color {
        if (nome.length === 0)
            return mosaicoMedio
        return Qt.tint(riquadro, Qt.alpha(coloreAbitudine(nome), scuro ? 0.4 : 0.5))
    }

    function coloreUmore(umore: int): color {
        return umori[umore]
    }
}
