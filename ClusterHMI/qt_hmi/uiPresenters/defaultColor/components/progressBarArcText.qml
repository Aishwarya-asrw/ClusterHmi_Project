import QtQuick
import "../../commonComponents"

Item {
    id: arcTextRoot
    width: 332
    height: 332

    // ------------------------------------------------------------
    // Arc properties: forwarded to ProgressbarArc (aliases, so the
    // defaults still come from ProgressbarArc and nothing is copied)
    // ------------------------------------------------------------
    property alias value:           arc.value
    property alias minValue:        arc.minValue
    property alias maxValue:        arc.maxValue

    property alias startAngle:      arc.startAngle
    property alias sweepAngleTotal: arc.sweepAngleTotal
    property alias trackWidth:      arc.trackWidth
    property alias progressWidth:   arc.progressWidth
    property alias glowStrokeWidth: arc.glowStrokeWidth
    property alias radiusOffset:    arc.radiusOffset
    property alias margin:          arc.margin

    property alias trackColor:      arc.trackColor
    property alias progressColor:   arc.progressColor
    property alias glowColor:       arc.glowColor
    property alias glowOpacity:     arc.glowOpacity

    property alias trackVisible:    arc.trackVisible
    property alias glowEnabled:     arc.glowEnabled
    property alias arcVisible:      arc.arcVisible
    property alias capStyle:        arc.capStyle

    // ------------------------------------------------------------
    // Text properties (the only things added on top of the arc)
    // ------------------------------------------------------------
    property string unitText: "km/h"
    property bool showUnit: true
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

    // ------------------------------------------------------------
    // 1. The arc: the existing ProgressbarArc, used as it is
    // ------------------------------------------------------------
    ProgressbarArc {
        id: arc
        anchors.fill: parent

        // Previous ProgressbarArcText drew the progress at full track width,
        // ProgressbarArc defaults to 85 percent. Keep the old look as the default.
        // A caller can still set progressWidth to override this.
        progressWidth: trackWidth
    }

    // ------------------------------------------------------------
    // 2. The text readout
    // ------------------------------------------------------------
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

