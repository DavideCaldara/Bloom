pragma Singleton

import QtQuick

// Colori, caratteri e forme comuni (specifica, sezione 7).
QtObject {
    readonly property color sfondo: "#E8F0EC"
    readonly property color riquadro: "#F8FBF9"
    readonly property color testo: "#22403A"
    readonly property color testoSecondario: "#4F6A63"
    readonly property color accento: "#35705A"
    readonly property color voceAttiva: "#CBDFD5"

    // Indicizzati come PaginaDiarioViewModel.UmoreScelto: nessuno, pesante, così così, sereno.
    readonly property list<color> umori: ["transparent", "#D9DEEA", "#E4E8DC", "#CFE6D6"]

    readonly property color mosaicoChiaro: "#BFE0C8"
    readonly property color mosaicoMedio: "#7DB496"
    readonly property color mosaicoIntenso: "#478167"
    readonly property color testoSuIntenso: "#FFFFFF"

    // Fiori di Bloom.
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

    function coloreUmore(umore: int): color {
        return umori[umore]
    }
}
