import QtQuick
import QtQuick.Shapes

// Un solo stadio di Bloom, su una tela 160×170. Le forme sono quelle di
// documentazione/bloom.svg, 30 punti più in basso per lasciare posto ai fiori.
Item {
    id: disegno

    // Da 0 (seme) a 6 (piena fioritura).
    property int stadio: 0

    readonly property real grandezza: {
        switch (stadio) {
        case 0: return 0.5
        case 1: return 0.6
        case 2: return 0.72
        case 3: return 0.86
        default: return 1
        }
    }

    component Forma: Shape {
        width: 160
        height: 140
        preferredRendererType: Shape.CurveRenderer
    }

    component Fiore: Item {
        id: fiore

        Repeater {
            model: 5

            Rectangle {
                required property int index
                readonly property real angolo: (index * 72 - 90) * Math.PI / 180

                x: 10 * Math.cos(angolo) - 8
                y: 10 * Math.sin(angolo) - 8
                width: 16
                height: 16
                radius: 8
                color: Stile.petalo
            }
        }
        Rectangle {
            x: -6
            y: -6
            width: 12
            height: 12
            radius: 6
            color: Stile.cuoreFiore
        }
    }

    implicitWidth: 160
    implicitHeight: 170

    Item {
        width: 160
        height: 170
        anchors.centerIn: parent
        scale: Math.min(disegno.width / width, disegno.height / height)

        Item {
            y: 30
            width: 160
            height: 140

            // Ombra
            Forma {
                transform: Scale {
                    origin.x: 80
                    origin.y: 128
                    xScale: disegno.grandezza
                    yScale: disegno.grandezza
                }
                ShapePath {
                    strokeColor: "transparent"
                    fillColor: Stile.ombraBloom
                    PathSvg { path: "M24 128a56 8 0 1 0 112 0a56 8 0 1 0 -112 0z" }
                }
            }

            Item {
                width: 160
                height: 140
                transform: Scale {
                    origin.x: 80
                    origin.y: 129
                    xScale: disegno.grandezza
                    yScale: disegno.grandezza
                }

                // Gambo
                Forma {
                    visible: disegno.stadio >= 1
                    ShapePath {
                        strokeColor: Stile.gamboBloom
                        strokeWidth: 5
                        fillColor: "transparent"
                        capStyle: ShapePath.RoundCap
                        PathSvg { path: disegno.stadio >= 5 ? "M80 52V0" : "M80 52V30" }
                    }
                }
                // Gambi dei fiori ai lati
                Forma {
                    visible: disegno.stadio >= 6
                    ShapePath {
                        strokeColor: Stile.gamboBloom
                        strokeWidth: 5
                        fillColor: "transparent"
                        capStyle: ShapePath.RoundCap
                        PathSvg { path: "M80 48Q44 44 34 4M80 48Q116 44 126 4" }
                    }
                }
                // Foglie: una sola nel germoglio, piccole nello stadio dopo
                Item {
                    width: 160
                    height: 140
                    transform: Scale {
                        origin.x: 80
                        origin.y: 34
                        xScale: disegno.stadio === 2 ? 0.75 : 1
                        yScale: disegno.stadio === 2 ? 0.75 : 1
                    }

                    Forma {
                        visible: disegno.stadio >= 2
                        ShapePath {
                            strokeColor: "transparent"
                            fillColor: "#5E9C7E"
                            PathSvg { path: "M79 34C60 38 47 25 46 12C65 9 78 19 79 34Z" }
                        }
                    }
                    Forma {
                        visible: disegno.stadio >= 1
                        ShapePath {
                            strokeColor: "transparent"
                            fillColor: "#7DB496"
                            PathSvg { path: "M81 31C83 16 97 7 114 10C112 25 99 35 81 31Z" }
                        }
                    }
                }
                Forma {
                    // Corpo
                    ShapePath {
                        strokeColor: "transparent"
                        fillColor: "#BFE0C8"
                        PathSvg { path: "M80 48C112 48 128 78 128 100C128 121 106 129 80 129S32 121 32 100C32 78 48 48 80 48Z" }
                    }
                    // Occhi e sorriso
                    ShapePath {
                        strokeColor: Stile.visoBloom
                        strokeWidth: 3.5
                        fillColor: "transparent"
                        capStyle: ShapePath.RoundCap
                        PathSvg { path: "M57 91q7 7 14 0M89 91q7 7 14 0M73 106q7 6 14 0" }
                    }
                    // Guance
                    ShapePath {
                        strokeColor: "transparent"
                        fillColor: "#F2C3AE"
                        PathSvg { path: "M45 104a7 7 0 1 0 14 0a7 7 0 1 0 -14 0zM101 104a7 7 0 1 0 14 0a7 7 0 1 0 -14 0z" }
                    }
                }
                Fiore {
                    visible: disegno.stadio >= 5
                    x: 80
                    y: disegno.stadio >= 6 ? -7 : -5
                }
                Fiore {
                    visible: disegno.stadio >= 6
                    x: 34
                    y: 2
                    scale: 0.8
                }
                Fiore {
                    visible: disegno.stadio >= 6
                    x: 126
                    y: 2
                    scale: 0.8
                }
            }
        }
    }
}
