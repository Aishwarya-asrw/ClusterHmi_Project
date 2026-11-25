
import QtQuick
import QtQuick.Effects

Item {
    id: horizontalRoot

    // --------------------------------
    // 1. COMPONENT SIZE
    // --------------------------------

    width: 336
    height: 64

    // --------------------------------
    // 2. VALUE PROPERTIES
    // --------------------------------

    property real value: 0
    property real minValue: 0
    property real maxValue: 100

    readonly property real currentFraction:
        maxValue > minValue
        ? Math.max(0, Math.min(1,
            (value - minValue) / (maxValue - minValue)))
        : 0

    // --------------------------------
    // 3. VALUE TEXT PROPERTIES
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

    // Value text position
    property real valueTextX: 44
    property real valueTextY: -2
    property real valueTextWidth: 64
    property real valueTextHeight: 35

    // Value typography
    property string valueFontFamily: "Barlow"
    property real valueFontSize: 32
    property int valueFontWeight: Font.Medium
    property color valueTextColor: "#F2F5F8"
    property real valueLetterSpacing: 1.28
    property real valueLineHeight: 35

    property int valueTextAlignment: Text.AlignLeft
    property int valueVerticalAlignment: Text.AlignVCenter

    // --------------------------------
    // 4. SECONDARY TEXT PROPERTIES
    // --------------------------------

    property bool secondaryTextVisible: true
    property string secondaryText: "DTE 412 km"

    // Secondary text position
    property real secondaryTextX: 168
    property real secondaryTextY: -2
    property real secondaryTextWidth: 168
    property real secondaryTextHeight: 35

    // Secondary typography
    property string secondaryFontFamily: "Barlow"
    property real secondaryFontSize: 32
    property int secondaryFontWeight: Font.Medium
    property color secondaryTextColor: "#B8C4D0"
    property real secondaryLetterSpacing: 1.28
    property real secondaryLineHeight: 35

    property int secondaryTextAlignment: Text.AlignLeft
    property int secondaryVerticalAlignment: Text.AlignVCenter

    // --------------------------------
    // 5. ICON PROPERTIES
    // --------------------------------

    property bool iconVisible: false
    property url iconSource: ""

    property real iconX: 0
    property real iconY: 0
    property real iconWidth: 32
    property real iconHeight: 32

    // --------------------------------
    // 6. IMAGE SOURCES
    // --------------------------------

    property url trackTexture:
        "qrc:/defaultColor/images/Bar_Gray_Track.png"

    property url colorTexture:
        "qrc:/defaultColor/images/Bar_Color_Track.png"

    property url maskTexture:
        "qrc:/defaultColor/images/Bar_Mask.png"

    // --------------------------------
    // 7. IMAGE SETTINGS
    // --------------------------------

    property int imageFillMode: Image.Stretch

    // --------------------------------
    // 8. BAR GEOMETRY
    // --------------------------------

    property real barHeight: 10
    property real barY: 48
    property real barRadius: barHeight / 2

    property real leftMargin: 0
    property real rightMargin: 0

    readonly property real availableWidth:
        Math.max(0, width - leftMargin - rightMargin)

    // --------------------------------
    // 9. VISIBILITY
    // --------------------------------

    property bool trackVisible: true
    property bool progressVisible: true

    // --------------------------------
    // 10. OPACITY
    // --------------------------------

    property real trackOpacity: 1.0
    property real progressOpacity: 1.0

    // --------------------------------
    // 11. FILL DIRECTION
    // --------------------------------

    property bool fillFromLeft: true

    // --------------------------------
    // 12. ICON IMAGE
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
    // 13. VALUE TEXT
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
        lineHeightMode: Text.FixedHeight

        color: horizontalRoot.valueTextColor

        horizontalAlignment: horizontalRoot.valueTextAlignment
        verticalAlignment: horizontalRoot.valueVerticalAlignment

        visible: horizontalRoot.valueTextVisible
    }

    // --------------------------------
    // 14. SECONDARY TEXT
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
        lineHeightMode: Text.FixedHeight

        color: horizontalRoot.secondaryTextColor

        horizontalAlignment: horizontalRoot.secondaryTextAlignment
        verticalAlignment: horizontalRoot.secondaryVerticalAlignment

        visible: horizontalRoot.secondaryTextVisible
    }

    // --------------------------------
    // 15. BAR LAYER
    // --------------------------------

    Item {
        id: barLayer

        x: horizontalRoot.leftMargin
        y: horizontalRoot.barY

        width: horizontalRoot.availableWidth
        height: horizontalRoot.barHeight

        // Track image
        Image {
            id: trackImage

            anchors.fill: parent

            source: horizontalRoot.trackTexture
            fillMode: horizontalRoot.imageFillMode

            visible: horizontalRoot.trackVisible
            opacity: horizontalRoot.trackOpacity

            smooth: true
        }

        // Mask image
        Image {
            id: maskImage

            anchors.fill: parent

            source: horizontalRoot.maskTexture
            fillMode: horizontalRoot.imageFillMode

            visible: false
            smooth: true
        }

        // Color image
        Image {
            id: colorImage

            anchors.fill: parent

            source: horizontalRoot.colorTexture
            fillMode: horizontalRoot.imageFillMode

            visible: false
            smooth: true
        }
    }

    // --------------------------------
    // 16. MASKED PROGRESS
    // --------------------------------

    Item {
        id: revealArea

        x: barLayer.x +
           (horizontalRoot.fillFromLeft
            ? 0
            : barLayer.width * (1 - horizontalRoot.currentFraction))

        y: barLayer.y

        width: barLayer.width * horizontalRoot.currentFraction
        height: barLayer.height

        clip: true

        visible: horizontalRoot.progressVisible
        opacity: horizontalRoot.progressOpacity

        // Keep the complete masked image aligned
        Item {
            id: maskedLayer

            width: barLayer.width
            height: barLayer.height

            x: horizontalRoot.fillFromLeft
               ? 0
               : -barLayer.width *
                 (1 - horizontalRoot.currentFraction)

            MultiEffect {
                anchors.fill: parent

                source: colorImage

                maskEnabled: true
                maskSource: maskImage
            }
        }
    }
}
