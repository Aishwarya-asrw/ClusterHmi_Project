import QtQuick
import QtQuick.Shapes
import QtQuick.Effects

Item {
    id: root
    width: 280
    height: 280

    // 1. VALUE PROPERTIES
    property real value: 0
    property real minValue: 0
    property real maxValue: 100
    //calculate percentage of progress in decimal
    readonly property real currentFraction: {
        if (maxValue <= minValue)
            return 0

        return Math.max(0, Math.min(1,
                    (value - minValue) / (maxValue - minValue)))
    }

    // 2. ARC GEOMETRY
    property real startAngle: 135
    property real sweepAngleTotal: 270
    property real arcRadius: -1
    property real radiusOffset: 21
    property real progressWidth: 19.6
    property real innerGlowWidth: 30.8
    property real outerGlowWidth: 44.8
    readonly property real centerX: width / 2
    readonly property real centerY: height / 2
    readonly property real actualRadius: arcRadius >= 0
        ? arcRadius
        : Math.min(width, height) / 2 - radiusOffset
    readonly property real currentSweep:
        currentFraction * sweepAngleTotal
    readonly property real currentAngle: 135 + (currentFraction * 270)

    // 3. IMAGE SOURCES
    property url trackTexture: "../../images/track.png"
    property url progressTexture: "../../images/Color_track1.png"
    property url innerGlowMaskTexture:"../../images/Inner_glow_mask.png"
    property url outerGlowMaskTexture: "../../images/Glow_track2.png"
    property url needleTexture: "../../images/needle.png"


    // 4. VISIBILITY AND OPACITY CONTROLS
    property bool trackVisible: true
    property bool arcVisible: true
    property bool innerGlowEnabled: true
    property bool outerGlowEnabled: true
    property bool needleVisible: true
    property real innerGlowOpacity: 0.22
    property real outerGlowOpacity: 0.10
    property int capStyle: ShapePath.RoundCap


    // 5. NEEDLE ROTATION
    //1.if I dont use offset and all it works correctly only needle looks slightly backward
    // readonly property real needleRotation:
    //      currentFraction * 270
    // if used offset without using extra property
        // readonly property real needleRotation: Math.min(
        //     Math.max((currentFraction * sweepAngleTotal) + 5, 0),
        //     sweepAngleTotal
        // )
    //If I used offset
    readonly property real needleOffset: 5
    readonly property real needleRotation:
        Math.min(currentSweep + needleOffset, sweepAngleTotal)


    // 6. PERMANENT BACKGROUND TRACK
    Image {
        id: trackImage
        anchors.fill: parent
        source: root.trackTexture
        fillMode: Image.PreserveAspectFit//Maintains the image's aspect ratio.
        smooth: true
        antialiasing: true
        visible: root.trackVisible
    }


    // 7. OUTER GLOW LAYER
    // Color_track + Glow_track2 + dynamic reveal

    Item {
        id: outerGlowLayer
        anchors.fill: parent
        z: 1
        visible: root.outerGlowEnabled
        layer.enabled: true
        layer.samples: 16
        layer.effect: MultiEffect {
            maskEnabled: true
            maskSource: outerDynamicMask//means the dynamic mask controls which parts of the outer glow layer are visible.
            opacity: root.outerGlowOpacity
        }


        Image {
            id: outerGlowImage
            anchors.fill: parent
            source: root.progressTexture//Color_track1
            fillMode: Image.PreserveAspectFit
            smooth: true
            antialiasing: true
            layer.enabled: true
            layer.effect: MultiEffect {
                maskEnabled: true
                maskSource: outerStaticMask
            }
        }

        // Static outer glow PNG mask
        Image {
            id: outerStaticMask
            anchors.fill: parent
            source: root.outerGlowMaskTexture//white glow mask image with extra width
            fillMode: Image.PreserveAspectFit
            visible: false
        }

        // Dynamic outer progress mask-Shape dynamically draws the progress arc.
        Shape {
            id: outerDynamicMask
            anchors.fill: parent
            visible: false
            antialiasing: true
            layer.enabled: true
            layer.samples: 16
            preferredRendererType: Shape.CurveRenderer
            ShapePath {
                fillColor: "transparent"
                strokeColor: "white"
                strokeWidth: root.outerGlowWidth
                capStyle: root.capStyle
                joinStyle: ShapePath.RoundJoin
                PathAngleArc {
                    centerX: root.centerX
                    centerY: root.centerY
                    radiusX: root.actualRadius
                    radiusY: root.actualRadius
                    startAngle: root.startAngle
                    //sweepAngle: root.currentSweep
                    sweepAngle: root.currentFraction * 270
                }
            }
        }
    }


    // 8. INNER GLOW LAYER
    // Color_track + Inner_glow_mask + dynamic reveal
    // ==================================================
    Item {
        id: innerGlowLayer
        anchors.fill: parent
        z: 2
        visible: root.innerGlowEnabled
        layer.enabled: true
        layer.samples: 16
        layer.effect: MultiEffect {
            maskEnabled: true
            maskSource: innerDynamicMask
            opacity: root.innerGlowOpacity
        }

        // Color image with its static inner mask
        Image {
            id: innerGlowImage
            anchors.fill: parent
            source: root.progressTexture
            fillMode: Image.PreserveAspectFit
            smooth: true
            antialiasing: true
            layer.enabled: true
            layer.effect: MultiEffect {
                maskEnabled: true
                maskSource: innerStaticMask
            }
        }

        // Static inner glow PNG mask
        Image {
            id: innerStaticMask
            anchors.fill: parent
            source: root.innerGlowMaskTexture
            fillMode: Image.PreserveAspectFit
            visible: false
        }

        // Dynamic inner progress mask
        Shape {
            id: innerDynamicMask
            anchors.fill: parent
            visible: false
            antialiasing: true
            layer.enabled: true
            layer.samples: 16
            preferredRendererType: Shape.CurveRenderer
            ShapePath {
                fillColor: "transparent"
                strokeColor: "white"
                strokeWidth: root.innerGlowWidth
                capStyle: root.capStyle
                joinStyle: ShapePath.RoundJoin
                PathAngleArc {
                    centerX: root.centerX
                    centerY: root.centerY
                    radiusX: root.actualRadius
                    radiusY: root.actualRadius
                    startAngle: root.startAngle
                    //sweepAngle: root.currentSweep
                    sweepAngle: root.currentFraction * 270
                }
            }
        }
    }
    // 9. CORE COLOURED PROGRESS
    // Color_track + dynamic core mask

    Item {
        id: colorLayer
        anchors.fill: parent
        z: 3
        visible: root.arcVisible
        Image {
            id: colorImage
            anchors.fill: parent
            source: root.progressTexture
            fillMode: Image.PreserveAspectFit
            smooth: true
            antialiasing: true
            layer.enabled: true
            layer.effect: MultiEffect {
                maskEnabled: true
                maskSource: colorMask
            }
        }

        // Dynamic core mask
        Shape {
            id: colorMask
            anchors.fill: parent
            visible: false
            antialiasing: true
            layer.enabled: true
            layer.samples: 16
            preferredRendererType: Shape.CurveRenderer
            ShapePath {
                fillColor: "transparent"
                strokeColor: "white"
                strokeWidth: root.progressWidth
                capStyle: root.capStyle
                joinStyle: ShapePath.RoundJoin
                PathAngleArc {
                    centerX: root.centerX
                    centerY: root.centerY
                    radiusX: root.actualRadius
                    radiusY: root.actualRadius
                    startAngle: root.startAngle
                    //sweepAngle: root.currentSweep
                    sweepAngle: root.currentFraction * 270
                }
            }
        }
    }

    // 10. ROTATING NEEDLE

    Item {
        id: needleContainer
        anchors.fill: parent
        z: 4
        visible: root.needleVisible
        rotation: root.needleRotation
        Image {
            anchors.fill: parent
            source: root.needleTexture
            fillMode: Image.PreserveAspectFit
            smooth: true
            antialiasing: true
        }
    }

    // 11.just for testing
    Component.onCompleted: {
        console.log("Current sweep:", currentSweep)
        console.log("Needle rotation:", needleRotation)
        console.log("Current fraction:", currentFraction)
         console.log("Database speed:", VehicleData.velspeed)
    }
    onValueChanged: {
        console.log("VALUE:", value,
                    "FRACTION:", currentFraction,
                    "ARC:", currentSweep,
                    "NEEDLE:", needleRotation)
    }
}
