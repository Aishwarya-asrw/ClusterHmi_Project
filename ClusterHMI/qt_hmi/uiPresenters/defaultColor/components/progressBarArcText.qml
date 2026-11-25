import QtQuick
import QtQuick.Shapes

Item {
    id: arcTextRoot
    width: 332
    height: 332

    // --- Public Data & Value Properties ---
    property real value: 0
    property real minValue: 0
    property real maxValue: 100
    property string unitText: "km/h"
    property bool showUnit: true

    // --- Geometry & Layout Properties ---
    property real startAngle: 135
    property real sweepAngleTotal: 270
    property real trackWidth: 26

    // SMART DEFAULTS: Automatically scale relative to trackWidth unless explicitly overridden
    //property real progressWidth: trackWidth * 0.85
    property real progressWidth: trackWidth
    property real glowStrokeWidth:progressWidth + 8// trackWidth * 1.5

    property real radiusOffset: 20
    property real margin: 0

    // --- Color & Styling Properties ---
    property color trackColor: "#222222"
    property color progressColor: "#3b82f6"
    property color glowColor: "#60a5fa"
    property real glowOpacity: 0.35

    // --- Visibility & Feature Control ---
    property bool trackVisible: true
    property bool glowEnabled: true
    property bool arcVisible: true
    property int capStyle: ShapePath.RoundCap

    // --- Text Customization & Positioning Properties ---
    // --- Text Customization & Positioning Properties ---
    property bool textVisible: true
    property bool showValue: true


    // Value text styling
    property color textColor: "#F2F5F8"
    property string valueFontFamily: "Barlow"
    property real valueFontSize: 48
    property int valueFontWeight: Font.DemiBold
    property real valueLetterSpacing: 0

    // Unit text styling
    property color unitTextColor: "#B8C4D0"
    property string unitFontFamily: "Barlow"
    property real unitFontSize: 14
    property int unitFontWeight: Font.Medium
    property real unitLetterSpacing: 0.04

    // Independent value text position and size
    property real valueTextX: 0
    property real valueTextY: 0
    property real valueTextWidth: 136
    property real valueTextHeight: 106

    // Independent unit text position and size
    property real unitTextX: 0
    property real unitTextY: 0
    property real unitTextWidth: 153
    property real unitTextHeight: 35

    // Safe radius calculation to prevent outer edge clipping
    readonly property real maxStroke: Math.max(trackWidth, progressWidth, glowEnabled ? glowStrokeWidth : 0)
    readonly property real safeRadius: (Math.min(arcTextRoot.width, arcTextRoot.height) / 2) - arcTextRoot.margin - (maxStroke / 2)

    // 1. Natively Drawn Grey/Base Background Track Ring
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        visible: arcTextRoot.trackVisible

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcTextRoot.trackColor
            strokeWidth: arcTextRoot.trackWidth
            capStyle: arcTextRoot.capStyle

            PathAngleArc {
                centerX: arcTextRoot.width / 2
                centerY: arcTextRoot.height / 2
                radiusX: arcTextRoot.safeRadius
                radiusY: arcTextRoot.safeRadius
                startAngle: arcTextRoot.startAngle
                sweepAngle: arcTextRoot.sweepAngleTotal
            }
        }
    }

    // 2. Ambient Glow / Aura Layer
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        opacity: arcTextRoot.glowOpacity
        visible: arcTextRoot.glowEnabled
        z: 1

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcTextRoot.glowColor
            strokeWidth: arcTextRoot.glowStrokeWidth
            capStyle: arcTextRoot.capStyle

            PathAngleArc {
                centerX: arcTextRoot.width / 2
                centerY: arcTextRoot.height / 2
                radiusX: arcTextRoot.safeRadius
                radiusY: arcTextRoot.safeRadius
                startAngle: arcTextRoot.startAngle
                sweepAngle: Math.min(Math.max((arcTextRoot.value - arcTextRoot.minValue) / (arcTextRoot.maxValue - arcTextRoot.minValue), 0), 1) * arcTextRoot.sweepAngleTotal
            }
        }
    }

    // 3. Primary Solid Progress Arc
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        visible: arcTextRoot.arcVisible
        z: 2

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcTextRoot.progressColor
            strokeWidth: arcTextRoot.progressWidth
            capStyle: arcTextRoot.capStyle

            PathAngleArc {
                centerX: arcTextRoot.width / 2
                centerY: arcTextRoot.height / 2
                radiusX: arcTextRoot.safeRadius
                radiusY: arcTextRoot.safeRadius
                startAngle: arcTextRoot.startAngle
                sweepAngle: Math.min(Math.max((arcTextRoot.value - arcTextRoot.minValue) / (arcTextRoot.maxValue - arcTextRoot.minValue), 0), 1) * arcTextRoot.sweepAngleTotal
            }
        }
    }

    // 4. Fully Customizable Text Readout
    Item {
        id: textContainer
        anchors.fill: parent
        visible: arcTextRoot.textVisible
        z: 3

        // Value Text
        Text {
            id: valueText

            x: arcTextRoot.valueTextX
            y: arcTextRoot.valueTextY
            width: arcTextRoot.valueTextWidth
            height: arcTextRoot.valueTextHeight

            //text: Math.round(arcTextRoot.value)
            text: arcTextRoot.unitText === "x1000 rpm"
                  ? Number(arcTextRoot.value).toFixed(1)
                  : Math.round(arcTextRoot.value)
            color: arcTextRoot.textColor

            font.family: arcTextRoot.valueFontFamily
            font.pixelSize: arcTextRoot.valueFontSize
            font.weight: arcTextRoot.valueFontWeight
            font.letterSpacing: arcTextRoot.valueLetterSpacing
            font.hintingPreference: Font.PreferFullHinting

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter

            visible: arcTextRoot.showValue
        }

        // Unit Text
        Text {
            id: unitTextLabel

            x: arcTextRoot.unitTextX
            y: arcTextRoot.unitTextY
            width: arcTextRoot.unitTextWidth
            height: arcTextRoot.unitTextHeight

            text: arcTextRoot.unitText
            color: arcTextRoot.unitTextColor

            font.family: arcTextRoot.unitFontFamily
            font.pixelSize: arcTextRoot.unitFontSize
            font.weight: arcTextRoot.unitFontWeight
            font.letterSpacing: arcTextRoot.unitLetterSpacing
            font.hintingPreference: Font.PreferFullHinting

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter

            visible: arcTextRoot.showUnit && text.length > 0
        }
    }
}