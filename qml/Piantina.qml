import QtQuick
import QtQuick.Shapes

// Bloom, la piantina: stesso disegno di documentazione/bloom.svg, su una tela 160×140.
// Gli altri stadi arrivano nella tappa 5.
Item {
    id: piantina

    implicitWidth: 160
    implicitHeight: 140
    Accessible.role: Accessible.Graphic
    Accessible.name: qsTr("Bloom sorride")

    Shape {
        width: 160
        height: 140
        anchors.centerIn: parent
        scale: Math.min(piantina.width / width, piantina.height / height)
        preferredRendererType: Shape.CurveRenderer

        // Ombra
        ShapePath {
            strokeColor: "transparent"
            fillColor: "#B5CFC2"
            PathSvg { path: "M24 128a56 8 0 1 0 112 0a56 8 0 1 0 -112 0z" }
        }
        // Gambo
        ShapePath {
            strokeColor: "#35705A"
            strokeWidth: 5
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            PathSvg { path: "M80 52V30" }
        }
        // Foglie
        ShapePath {
            strokeColor: "transparent"
            fillColor: "#5E9C7E"
            PathSvg { path: "M79 34C60 38 47 25 46 12C65 9 78 19 79 34Z" }
        }
        ShapePath {
            strokeColor: "transparent"
            fillColor: "#7DB496"
            PathSvg { path: "M81 31C83 16 97 7 114 10C112 25 99 35 81 31Z" }
        }
        // Corpo
        ShapePath {
            strokeColor: "transparent"
            fillColor: "#BFE0C8"
            PathSvg { path: "M80 48C112 48 128 78 128 100C128 121 106 129 80 129S32 121 32 100C32 78 48 48 80 48Z" }
        }
        // Occhi e sorriso
        ShapePath {
            strokeColor: "#22403A"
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
}
