import QtQuick
import "../../commonComponents"

Item {
    id: root
    width: 332
    height: 332

    // ------------------------------------------------------------
    // Arc properties: forwarded to ProgressbarImage (aliases, so the
    // defaults still come from ProgressbarImage and nothing is copied)
    // ------------------------------------------------------------

    // 1. Value
    property alias value:    arc.value
    property alias minValue: arc.minValue
    property alias maxValue: arc.maxValue

    // 2. Arc geometry
    property alias startAngle:      arc.startAngle
    property alias sweepAngleTotal: arc.sweepAngleTotal
    property alias arcRadius:       arc.arcRadius
    property alias radiusOffset:    arc.radiusOffset
    property alias progressWidth:   arc.progressWidth
    property alias innerGlowWidth:  arc.innerGlowWidth
    property alias outerGlowWidth:  arc.outerGlowWidth

    // 3. Image sources
    property alias trackTexture:         arc.trackTexture
    property alias progressTexture:      arc.progressTexture
    property alias innerGlowMaskTexture: arc.innerGlowMaskTexture
    property alias outerGlowMaskTexture: arc.outerGlowMaskTexture
    property alias needleTexture:        arc.needleTexture

    // 4. Visibility and opacity
    property alias trackVisible:      arc.trackVisible
    property alias arcVisible:        arc.arcVisible
    property alias innerGlowEnabled:  arc.innerGlowEnabled
    property alias outerGlowEnabled:  arc.outerGlowEnabled
    property alias needleVisible:     arc.needleVisible
    property alias innerGlowOpacity:  arc.innerGlowOpacity
    property alias outerGlowOpacity:  arc.outerGlowOpacity
    property alias capStyle:          arc.capStyle

    // Read-only values, kept available exactly as before
    readonly property real currentFraction: arc.currentFraction
    readonly property real currentSweep:    arc.currentSweep
    readonly property real currentAngle:    arc.currentAngle
    readonly property real needleRotation:  arc.needleRotation
    readonly property real actualRadius:    arc.actualRadius
    readonly property real centerX:         arc.centerX
    readonly property real centerY:         arc.centerY

    // ------------------------------------------------------------
    // Text customization (your existing properties, unchanged)
    // ------------------------------------------------------------
    property bool textVisible: true
    property bool showValue: true
    property bool showUnit: true

    property string unitText: "km/h"

    property color textColor: "white"
    property int valueFontSize: 28
    property int unitFontSize: 16

    // Text positioning
    property string textLayoutMode: "center"
    property real textOffsetX: 0
    property real textOffsetY: 0

    // Separate value text positioning
    property real valueTextX: 114.5
    property real valueTextY: 127
    property real valueTextWidth: 107
    property real valueTextHeight: 106

    // Value font customization
    property string valueFontFamily: "Barlow"
    property int valueFontWeight: Font.DemiBold
    property real valueLetterSpacing: 0

    // Separate unit text positioning
    property real unitTextX: 129
    property real unitTextY: 229.5
    property real unitTextWidth: 78
    property real unitTextHeight: 35

    // Unit font customization
    property string unitFontFamily: "Barlow"
    property int unitFontWeight: Font.Medium
    property real unitLetterSpacing: 1.28
    property int valueDecimalPlaces: 0

    // Custom content: anything placed inside ProgressbarImageText { } lands here
    default property alias content: contentContainer.data

    // ------------------------------------------------------------
    // 1. The arc: the existing ProgressbarImage, used as it is
    // ------------------------------------------------------------
    ProgressbarImage {
        id: arc
        anchors.fill: parent
    }

    // ------------------------------------------------------------
    // 2. Value and unit text
    // ------------------------------------------------------------
    Item {
        id: textContainer
        anchors.fill: parent
        z: 5
        visible: root.textVisible

        // Value text
        Text {
            x: root.textLayoutMode === "center"
               ? (parent.width - width) / 2
               : root.valueTextX

            y: root.textLayoutMode === "center"
               ? root.textOffsetY
               : root.valueTextY

            width: root.textLayoutMode === "center"
                   ? implicitWidth
                   : root.valueTextWidth

            height: root.textLayoutMode === "center"
                    ? implicitHeight
                    : root.valueTextHeight

            visible: root.showValue
            text: Number(root.value).toFixed(root.valueDecimalPlaces)
            color: root.textColor

            font.family: root.valueFontFamily
            font.pixelSize: root.valueFontSize
            font.weight: root.valueFontWeight
            font.letterSpacing: root.valueLetterSpacing

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        // Unit text
        Text {
            x: root.textLayoutMode === "center"
               ? (parent.width - width) / 2
               : root.unitTextX

            y: root.textLayoutMode === "center"
               ? root.textOffsetY + root.valueFontSize + 4
               : root.unitTextY

            width: root.textLayoutMode === "center"
                   ? implicitWidth
                   : root.unitTextWidth

            height: root.textLayoutMode === "center"
                    ? implicitHeight
                    : root.unitTextHeight

            visible: root.showUnit && root.unitText.length > 0
            text: root.unitText
            color: root.textColor

            font.family: root.unitFontFamily
            font.pixelSize: root.unitFontSize
            font.weight: root.unitFontWeight
            font.letterSpacing: root.unitLetterSpacing

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    // ------------------------------------------------------------
    // 3. Additional custom content
    // ------------------------------------------------------------
    Item {
        id: contentContainer
        anchors.fill: parent
        z: 6
    }
}
// import QtQuick
// import QtQuick.Shapes
// import QtQuick.Effects
// Item {
//     id: root
//     width: 332
//     height: 332
//     // 1. VALUE PROPERTIES
//     property real value: 0
//     property real minValue: 0
//     property real maxValue: 100
//     readonly property real currentFraction: {
//         if (maxValue <= minValue)
//             return 0

//         return Math.max(0, Math.min(1,
//                     (value - minValue) / (maxValue - minValue)))
//     }

//     // 2. ARC GEOMETRY
//     property real startAngle: 135
//     property real sweepAngleTotal: 270
//     property real arcRadius: -1
//     property real radiusOffset: 21

//     property real progressWidth: 19.6
//     property real innerGlowWidth: 30.8
//     property real outerGlowWidth: 44.8

//     readonly property real centerX: width / 2
//     readonly property real centerY: height / 2

//     readonly property real actualRadius: arcRadius >= 0
//         ? arcRadius
//         : Math.min(width, height) / 2 - radiusOffset

//     readonly property real currentSweep:
//         currentFraction * sweepAngleTotal

//     readonly property real currentAngle:
//         startAngle + currentSweep

//     // 3. IMAGE SOURCES
//     property url trackTexture: "../../images/track.png"
//     property url progressTexture: "../../images/Color_track1.png"
//     property url innerGlowMaskTexture: "../../images/Inner_glow_mask.png"
//     property url outerGlowMaskTexture: "../../images/Glow_track2.png"
//     property url needleTexture: "../../images/needle.png"

//     // 4. VISIBILITY AND OPACITY CONTROLS
//     property bool trackVisible: true
//     property bool arcVisible: true
//     property bool innerGlowEnabled: true
//     property bool outerGlowEnabled: true
//     property bool needleVisible: true

//     property real innerGlowOpacity: 0.22
//     property real outerGlowOpacity: 0.10

//     property int capStyle: ShapePath.RoundCap

//     // 5. NEEDLE ROTATION
//     //1.if I dont use offset and all it works correctly only needle looks slightly backward
//     // readonly property real needleRotation:
//     //      currentFraction * 270
//     // if used offset without using extra property
//         // readonly property real needleRotation: Math.min(
//         //     Math.max((currentFraction * sweepAngleTotal) + 5, 0),
//         //     sweepAngleTotal
//         // )
//     //If I used offset
//     readonly property real needleOffset: 5
//     readonly property real needleRotation:
//         Math.min(currentSweep + needleOffset, sweepAngleTotal)


//     // 6. TEXT CUSTOMIZATION
//     property bool textVisible: true
//     property bool showValue: true
//     property bool showUnit: true

//     property string unitText: "km/h"

//     property color textColor: "white"
//     property int valueFontSize: 28
//     property int unitFontSize: 16

//     // Text positioning
//     property string textLayoutMode: "center"
//     property real textOffsetX: 0
//     property real textOffsetY: 0

//     // Separate value text positioning
//     property real valueTextX: 114.5
//     property real valueTextY: 127
//     property real valueTextWidth: 107
//     property real valueTextHeight: 106

//     // Value font customization
//     property string valueFontFamily: "Barlow"
//     property int valueFontWeight: Font.DemiBold
//     property real valueLetterSpacing: 0

//     // Separate unit text positioning
//     property real unitTextX: 129
//     property real unitTextY: 229.5
//     property real unitTextWidth: 78
//     property real unitTextHeight: 35

//     // Unit font customization
//     property string unitFontFamily: "Barlow"
//     property int unitFontWeight: Font.Medium
//     property real unitLetterSpacing: 1.28
//     property int valueDecimalPlaces: 0

//     // 7. CUSTOM CONTENT PROPERTY
//     default property alias content: contentContainer.data

//     // 8. BACKGROUND TRACK
//     Image {
//         id: trackImage
//         anchors.fill: parent
//         source: root.trackTexture
//         fillMode: Image.PreserveAspectFit
//         smooth: true
//         antialiasing: true
//         visible: root.trackVisible
//     }

//     // 9. OUTER GLOW LAYER
//     Item {
//         id: outerGlowLayer
//         anchors.fill: parent
//         z: 1
//         visible: root.outerGlowEnabled

//         layer.enabled: true
//         layer.samples: 16

//         layer.effect: MultiEffect {
//             maskEnabled: true
//             maskSource: outerDynamicMask
//             opacity: root.outerGlowOpacity
//         }

//         Image {
//             id: outerGlowImage
//             anchors.fill: parent
//             source: root.progressTexture
//             fillMode: Image.PreserveAspectFit
//             smooth: true
//             antialiasing: true

//             layer.enabled: true

//             layer.effect: MultiEffect {
//                 maskEnabled: true
//                 maskSource: outerStaticMask
//             }
//         }

//         Image {
//             id: outerStaticMask
//             anchors.fill: parent
//             source: root.outerGlowMaskTexture
//             fillMode: Image.PreserveAspectFit
//             visible: false
//         }

//         Shape {
//             id: outerDynamicMask
//             anchors.fill: parent
//             visible: false
//             antialiasing: true
//             layer.enabled: true
//             layer.samples: 16
//             preferredRendererType: Shape.CurveRenderer

//             ShapePath {
//                 fillColor: "transparent"
//                 strokeColor: "white"
//                 strokeWidth: root.outerGlowWidth
//                 capStyle: root.capStyle
//                 joinStyle: ShapePath.RoundJoin

//                 PathAngleArc {
//                     centerX: root.centerX
//                     centerY: root.centerY
//                     radiusX: root.actualRadius
//                     radiusY: root.actualRadius
//                     startAngle: root.startAngle
//                     sweepAngle: root.currentSweep
//                 }
//             }
//         }
//     }

//     // 10. INNER GLOW LAYER
//     Item {
//         id: innerGlowLayer
//         anchors.fill: parent
//         z: 2
//         visible: root.innerGlowEnabled

//         layer.enabled: true
//         layer.samples: 16

//         layer.effect: MultiEffect {
//             maskEnabled: true
//             maskSource: innerDynamicMask
//             opacity: root.innerGlowOpacity
//         }

//         Image {
//             id: innerGlowImage
//             anchors.fill: parent
//             source: root.progressTexture
//             fillMode: Image.PreserveAspectFit
//             smooth: true
//             antialiasing: true

//             layer.enabled: true

//             layer.effect: MultiEffect {
//                 maskEnabled: true
//                 maskSource: innerStaticMask
//             }
//         }

//         Image {
//             id: innerStaticMask
//             anchors.fill: parent
//             source: root.innerGlowMaskTexture
//             fillMode: Image.PreserveAspectFit
//             visible: false
//         }

//         Shape {
//             id: innerDynamicMask
//             anchors.fill: parent
//             visible: false
//             antialiasing: true
//             layer.enabled: true
//             layer.samples: 16
//             preferredRendererType: Shape.CurveRenderer

//             ShapePath {
//                 fillColor: "transparent"
//                 strokeColor: "white"
//                 strokeWidth: root.innerGlowWidth
//                 capStyle: root.capStyle
//                 joinStyle: ShapePath.RoundJoin

//                 PathAngleArc {
//                     centerX: root.centerX
//                     centerY: root.centerY
//                     radiusX: root.actualRadius
//                     radiusY: root.actualRadius
//                     startAngle: root.startAngle
//                     sweepAngle: root.currentSweep
//                 }
//             }
//         }
//     }

//     // 11. CORE COLOURED PROGRESS
//     Item {
//         id: colorLayer
//         anchors.fill: parent
//         z: 3
//         visible: root.arcVisible

//         Image {
//             id: colorImage
//             anchors.fill: parent
//             source: root.progressTexture
//             fillMode: Image.PreserveAspectFit
//             smooth: true
//             antialiasing: true

//             layer.enabled: true

//             layer.effect: MultiEffect {
//                 maskEnabled: true
//                 maskSource: colorMask
//             }
//         }

//         Shape {
//             id: colorMask
//             anchors.fill: parent
//             visible: false
//             antialiasing: true
//             layer.enabled: true
//             layer.samples: 16
//             preferredRendererType: Shape.CurveRenderer

//             ShapePath {
//                 fillColor: "transparent"
//                 strokeColor: "white"
//                 strokeWidth: root.progressWidth
//                 capStyle: root.capStyle
//                 joinStyle: ShapePath.RoundJoin

//                 PathAngleArc {
//                     centerX: root.centerX
//                     centerY: root.centerY
//                     radiusX: root.actualRadius
//                     radiusY: root.actualRadius
//                     startAngle: root.startAngle
//                     sweepAngle: root.currentSweep
//                 }
//             }
//         }
//     }

//     // 12. ROTATING NEEDLE
//     Item {
//         id: needleContainer
//         anchors.fill: parent
//         z: 4
//         visible: root.needleVisible
//         rotation: root.needleRotation

//         Image {
//             anchors.fill: parent
//             source: root.needleTexture
//             fillMode: Image.PreserveAspectFit
//             smooth: true
//             antialiasing: true
//         }
//     }

//     // 13. VALUE AND UNIT TEXT
//     Item {
//         id: textContainer
//         anchors.fill: parent
//         z: 5
//         visible: root.textVisible

//         // Value text
//         Text {
//             x: root.textLayoutMode === "center"
//                ? (parent.width - width) / 2
//                : root.valueTextX

//             y: root.textLayoutMode === "center"
//                ? root.textOffsetY
//                : root.valueTextY

//             width: root.textLayoutMode === "center"
//                    ? implicitWidth
//                    : root.valueTextWidth

//             height: root.textLayoutMode === "center"
//                     ? implicitHeight
//                     : root.valueTextHeight

//             visible: root.showValue
//             text: Number(root.value).toFixed(root.valueDecimalPlaces)
//             color: root.textColor

//             font.family: root.valueFontFamily
//             font.pixelSize: root.valueFontSize
//             font.weight: root.valueFontWeight
//             font.letterSpacing: root.valueLetterSpacing

//             horizontalAlignment: Text.AlignHCenter
//             verticalAlignment: Text.AlignVCenter
//         }

//         // Unit text
//         Text {
//             x: root.textLayoutMode === "center"
//                ? (parent.width - width) / 2
//                : root.unitTextX

//             y: root.textLayoutMode === "center"
//                ? root.textOffsetY + root.valueFontSize + 4
//                : root.unitTextY

//             width: root.textLayoutMode === "center"
//                    ? implicitWidth
//                    : root.unitTextWidth

//             height: root.textLayoutMode === "center"
//                     ? implicitHeight
//                     : root.unitTextHeight

//             visible: root.showUnit && root.unitText.length > 0
//             text: root.unitText
//             color: root.textColor

//             font.family: root.unitFontFamily
//             font.pixelSize: root.unitFontSize
//             font.weight: root.unitFontWeight
//             font.letterSpacing: root.unitLetterSpacing

//             horizontalAlignment: Text.AlignHCenter
//             verticalAlignment: Text.AlignVCenter
//         }
//     }

//     // 14. ADDITIONAL CUSTOM CONTENT
//     Item {
//         id: contentContainer
//         anchors.fill: parent
//         z: 6
//     }
// }









































