import QtQuick
import QtQuick.Effects

Item {
    id: horizontalRoot
    // 1. COMPONENT SIZE
    width: 336
    height: 10
    // 2. VALUE PROPERTIES
    property real value: 0
    property real minValue: 0
    property real maxValue: 100
    readonly property real currentFraction:
        maxValue > minValue
        ? Math.max(0, Math.min(1,
            (value - minValue) / (maxValue - minValue)))
        : 0
    // 3. IMAGE SOURCES
    property url trackTexture:"qrc:/defaultColor/images/Bar_Gray_Track.png"
    property url colorTexture:"qrc:/defaultColor/images/Bar_Color_Track.png"
    property url maskTexture:"qrc:/defaultColor/images/Bar_Mask.png"

    // 4. IMAGE SETTINGS-This controls how the images fit inside the component.
    property int imageFillMode: Image.Stretch

    // 5. VISIBILITY
    property bool trackVisible: true
    property bool progressVisible: true

    // 6. OPACITY
    property real trackOpacity: 1.0
    property real progressOpacity: 1.0

    // 7. FILL DIRECTION
    property bool fillFromLeft: true
    readonly property real revealX:
        fillFromLeft
        ? 0
        : width * (1 - currentFraction)

    // 8. TRACK IMAGE
    Image {
        id: trackImage
        anchors.fill: parent
        source: horizontalRoot.trackTexture
        fillMode: horizontalRoot.imageFillMode
        visible: horizontalRoot.trackVisible
        opacity: horizontalRoot.trackOpacity
        smooth: true
    }

    // 9. MASK IMAGE
    Image {
        id: maskImage
        anchors.fill: parent
        source: horizontalRoot.maskTexture
        fillMode: horizontalRoot.imageFillMode
        visible: false
        smooth: true
    }
    // 10. COLOR IMAGE
    Image {
        id: colorImage
        anchors.fill: parent
        source: horizontalRoot.colorTexture
        fillMode: horizontalRoot.imageFillMode
        visible: false
        smooth: true
    }
    // 11. MASKED PROGRESS
    Item {
        id: revealArea
        x: horizontalRoot.revealX
        y: 0
        width: horizontalRoot.width *
               horizontalRoot.currentFraction

        height: horizontalRoot.height
        clip: true
        visible: horizontalRoot.progressVisible
        opacity: horizontalRoot.progressOpacity
        MultiEffect {
            anchors.fill: parent
            source: colorImage
            maskEnabled: true
            maskSource: maskImage
        }
    }
}








































