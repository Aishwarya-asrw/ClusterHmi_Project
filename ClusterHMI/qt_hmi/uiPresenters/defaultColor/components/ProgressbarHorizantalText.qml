import QtQuick
Item {
    id: horizontalRoot

    width: 336
    height: 64

    // --------------------------------
    // 1. DATA PROPERTIES
    // --------------------------------

    property real value: 0
    property real minValue: 0
    property real maxValue: 100

    readonly property real currentFraction:
        maxValue > minValue
        ? Math.max(0, Math.min(
              (value - minValue) / (maxValue - minValue), 1))
        : 0

    // --------------------------------
    // 2. VALUE TEXT
    // --------------------------------

    property bool valueTextVisible: true
    property bool valueAsPercentage: true
    property string valueText: ""

    property string valuePrefix: ""
    property string valueSuffix: "%"
    property int valueDecimals: 0

    readonly property string formattedValueText:
        valueText !== ""
        ? valueText
        : valuePrefix +
          (valueAsPercentage
           ? (currentFraction * 100).toFixed(valueDecimals)
           : Number(value).toFixed(valueDecimals)) +
          valueSuffix

    property real valueTextX: 44
    property real valueTextY: -2
    property real valueTextWidth: 64
    property real valueTextHeight: 35

    property string valueFontFamily: "Barlow"
    property real valueFontSize: 32
    property int valueFontWeight: Font.Medium
    property real valueLineHeight: 1.1
    property real valueLetterSpacing: 1.28
    property color valueTextColor: "#F2F5F8"

    property int valueTextAlignment: Text.AlignLeft
    property int valueVerticalAlignment: Text.AlignVCenter

    // --------------------------------
    // 3. SECONDARY TEXT
    // --------------------------------

    property bool secondaryTextVisible: true
    property string secondaryText: "DTE 412 km"

    property real secondaryTextX: 168
    property real secondaryTextY: -2
    property real secondaryTextWidth: 168
    property real secondaryTextHeight: 35

    property string secondaryFontFamily: "Barlow"
    property real secondaryFontSize: 32
    property int secondaryFontWeight: Font.Medium
    property real secondaryLineHeight: 1.1
    property real secondaryLetterSpacing: 1.28
    property color secondaryTextColor: "#B8C4D0"

    property int secondaryTextAlignment: Text.AlignLeft
    property int secondaryVerticalAlignment: Text.AlignVCenter

    // --------------------------------
    // 4. ICON
    // --------------------------------

    property bool iconVisible: false
    property url iconSource: ""

    property real iconX: 0
    property real iconY: 0
    property real iconWidth: 32
    property real iconHeight: 32

    // --------------------------------
    // 5. BAR GEOMETRY
    // --------------------------------

    property real barHeight: 10
    property real barY: 48
    property real barRadius: barHeight / 2

    property real leftMargin: 0
    property real rightMargin: 0

    readonly property real availableWidth:
        Math.max(0, width - leftMargin - rightMargin)

    // --------------------------------
    // 6. COLORS
    // --------------------------------

    property color trackColor: "#22303F"
    property color progressColor: "#4FC3FF"
    property color reserveColor: "#FFB020"

    // --------------------------------
    // 7. RESERVE ZONE
    // --------------------------------

    property bool reserveVisible: false
    property real reserveThreshold: 12

    // false = low-value warning zone (Fuel)
    // true  = high-value warning zone (Temperature)
    property bool thresholdAtEnd: false

    // true  = fill from left to right
    // false = fill from right to left
    property bool fillFromLeft: true

    // Fixed threshold position in the complete value range
    readonly property real thresholdFraction:
        maxValue > minValue
        ? Math.max(0, Math.min(
              (reserveThreshold - minValue) /
              (maxValue - minValue), 1))
        : 0

    // Check whether the current value has crossed the threshold
    readonly property bool thresholdReached:
        currentFraction > thresholdFraction

    // Threshold position inside the visible progress
    readonly property real thresholdStop:
        currentFraction > 0
        ? Math.max(0, Math.min(
              thresholdFraction / currentFraction, 1))
        : 1

    // Physical position of the color transition
    readonly property real thresholdPosition:
        fillFromLeft
        ? thresholdStop
        : 1 - thresholdStop

    // --------------------------------
    // 8. GRADIENT COLORS
    // --------------------------------

    // Color on the physical left side
    readonly property color leftGradientColor:

        !thresholdReached
        ? (thresholdAtEnd ? progressColor : reserveColor)

        : (thresholdAtEnd
           ? (fillFromLeft ? progressColor : reserveColor)
           : (fillFromLeft ? reserveColor : progressColor))

    // Color on the physical right side
    readonly property color rightGradientColor:

        !thresholdReached
        ? (thresholdAtEnd ? progressColor : reserveColor)

        : (thresholdAtEnd
           ? (fillFromLeft ? reserveColor : progressColor)
           : (fillFromLeft ? progressColor : reserveColor))

    // --------------------------------
    // 9. VISIBILITY
    // --------------------------------

    property bool trackVisible: true
    property bool progressVisible: true

    // --------------------------------
    // 10. ICON IMAGE
    // --------------------------------

    Image {
        id: iconImage

        x: horizontalRoot.iconX
        y: horizontalRoot.iconY

        width: horizontalRoot.iconWidth
        height: horizontalRoot.iconHeight

        source: horizontalRoot.iconSource
        fillMode: Image.PreserveAspectFit

        visible: horizontalRoot.iconVisible &&
                 horizontalRoot.iconSource.toString() !== ""
    }

    // --------------------------------
    // 11. VALUE TEXT
    // --------------------------------

    Text {
        id: valueLabel

        x: horizontalRoot.valueTextX
        y: horizontalRoot.valueTextY

        width: horizontalRoot.valueTextWidth
        height: horizontalRoot.valueTextHeight

        text: horizontalRoot.formattedValueText

        font.family: horizontalRoot.valueFontFamily
        font.pixelSize: horizontalRoot.valueFontSize
        font.weight: horizontalRoot.valueFontWeight
        font.letterSpacing: horizontalRoot.valueLetterSpacing
        lineHeight: horizontalRoot.valueLineHeight
        lineHeightMode: Text.ProportionalHeight

        color: horizontalRoot.valueTextColor

        horizontalAlignment: horizontalRoot.valueTextAlignment
        verticalAlignment: horizontalRoot.valueVerticalAlignment

        visible: horizontalRoot.valueTextVisible
    }

    // --------------------------------
    // 12. SECONDARY TEXT
    // --------------------------------

    Text {
        id: secondaryLabel

        x: horizontalRoot.secondaryTextX
        y: horizontalRoot.secondaryTextY

        width: horizontalRoot.secondaryTextWidth
        height: horizontalRoot.secondaryTextHeight

        text: horizontalRoot.secondaryText

        font.family: horizontalRoot.secondaryFontFamily
        font.pixelSize: horizontalRoot.secondaryFontSize
        font.weight: horizontalRoot.secondaryFontWeight
        font.letterSpacing: horizontalRoot.secondaryLetterSpacing
        lineHeight: horizontalRoot.secondaryLineHeight
        lineHeightMode: Text.ProportionalHeight

        color: horizontalRoot.secondaryTextColor

        horizontalAlignment: horizontalRoot.secondaryTextAlignment
        verticalAlignment: horizontalRoot.secondaryVerticalAlignment

        visible: horizontalRoot.secondaryTextVisible
    }

    // --------------------------------
    // 13. PROGRESS BAR TRACK
    // --------------------------------

    Rectangle {
        id: track

        x: horizontalRoot.leftMargin
        y: horizontalRoot.barY

        width: horizontalRoot.availableWidth
        height: horizontalRoot.barHeight

        radius: horizontalRoot.barRadius
        color: horizontalRoot.trackColor

        visible: horizontalRoot.trackVisible
    }

    // --------------------------------
    // 14. PROGRESS BAR WITH RESERVE COLOR
    // --------------------------------

    Rectangle {
        id: progressBar

        // Control fill direction
        x: horizontalRoot.leftMargin +
           (horizontalRoot.fillFromLeft
            ? 0
            : horizontalRoot.availableWidth *
              (1 - horizontalRoot.currentFraction))

        y: horizontalRoot.barY

        width: horizontalRoot.availableWidth *
               horizontalRoot.currentFraction

        height: horizontalRoot.barHeight
        radius: horizontalRoot.barRadius

        visible: horizontalRoot.progressVisible &&
                 horizontalRoot.currentFraction > 0

        gradient: Gradient {
            orientation: Gradient.Horizontal

            GradientStop {
                position: 0.0
                color: horizontalRoot.reserveVisible
                       ? horizontalRoot.leftGradientColor
                       : horizontalRoot.progressColor
            }

            GradientStop {
                position: Math.max(
                    0,
                    horizontalRoot.thresholdPosition - 0.0001
                )
                color: horizontalRoot.reserveVisible
                       ? horizontalRoot.leftGradientColor
                       : horizontalRoot.progressColor
            }

            GradientStop {
                position: Math.min(
                    1,
                    horizontalRoot.thresholdPosition + 0.0001
                )
                color: horizontalRoot.reserveVisible
                       ? horizontalRoot.rightGradientColor
                       : horizontalRoot.progressColor
            }

            GradientStop {
                position: 1.0
                color: horizontalRoot.reserveVisible
                       ? horizontalRoot.rightGradientColor
                       : horizontalRoot.progressColor
            }
        }
    }
}

