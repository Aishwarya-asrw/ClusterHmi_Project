
import QtQuick

Item {
    id: horizontalRoot

    width: 336
    height: 10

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
    // 2. RESERVE / THRESHOLD PROPERTIES
    // --------------------------------

    property bool reserveVisible: true
    property real reserveThreshold: 12.5
    property bool thresholdAtEnd: false

    property color reserveColor: "#FFB020"
    property color progressColor: "#4FC3FF"
    property color trackColor: "#22303F"

    // Threshold position inside visible progress
    readonly property real thresholdStop:
        currentFraction > 0 && maxValue > minValue
        ? Math.max(0, Math.min(
              (reserveThreshold - minValue) /
              (maxValue - minValue) / currentFraction, 1))
        : 1

    // --------------------------------
    // 3. VISIBILITY PROPERTIES
    // --------------------------------

    property bool trackVisible: true
    property bool progressVisible: true

    property real trackOpacity: 1.0
    property real progressOpacity: 1.0

    // --------------------------------
    // 4. FILL DIRECTION
    // --------------------------------

    property bool fillFromLeft: true

    readonly property real revealX:
        fillFromLeft
        ? 0
        : width * (1 - currentFraction)

    // Reverse threshold position when filling from right
    readonly property real thresholdPosition:
        fillFromLeft
        ? thresholdStop
        : 1 - thresholdStop

    // Determine colors on the physical left and right
    readonly property color leftGradientColor:
        thresholdAtEnd
        ? (fillFromLeft ? progressColor : reserveColor)
        : (fillFromLeft ? reserveColor : progressColor)

    readonly property color rightGradientColor:
        thresholdAtEnd
        ? (fillFromLeft ? reserveColor : progressColor)
        : (fillFromLeft ? progressColor : reserveColor)

    // --------------------------------
    // 5. BACKGROUND TRACK
    // --------------------------------

    Rectangle {
        id: track

        anchors.fill: parent

        radius: height / 2
        color: horizontalRoot.trackColor

        visible: horizontalRoot.trackVisible
        opacity: horizontalRoot.trackOpacity
    }

    // --------------------------------
    // 6. PROGRESS BAR WITH GRADIENT
    // --------------------------------

    Rectangle {
        id: progressBar

        x: horizontalRoot.revealX
        y: 0

        width: horizontalRoot.width *
               horizontalRoot.currentFraction

        height: horizontalRoot.height
        radius: height / 2

        visible: horizontalRoot.progressVisible
        opacity: horizontalRoot.progressOpacity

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
