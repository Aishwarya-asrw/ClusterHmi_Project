import QtQuick
import QtQuick.Shapes

Item {
    id: arcRoot
    width: 300
    height: 300

    // --- Data Properties ---
    property real value: 0
    property real minValue: 0
    property real maxValue: 100

    // --- Geometry & Layout Properties ---
    property real startAngle: 135
    property real sweepAngleTotal: 270
    property real trackWidth: 26

    // Proportional width scaling (progress sits neatly inside the track)
    property real progressWidth: trackWidth * 0.85

    // Permanent solution: Tightly wrapped proportional glow width
    property real glowStrokeWidth: progressWidth + 8

    property real radiusOffset: 20
    property real margin: 0

    // --- Color & Styling Properties ---
    property color trackColor: "#222222"
    property color progressColor: "#3b82f6"
    property color glowColor: "#60a5fa"
    property real glowOpacity: 0.35

    // --- Visibility & Control Properties ---
    property bool trackVisible: true
    property bool glowEnabled: true
    property bool arcVisible: true
    property int capStyle: ShapePath.RoundCap         //ShapePath.RoundCap, ShapePath.FlatCap, ShapePath.SquareCap

    // Safe radius calculation to prevent outer edge clipping
    readonly property real maxStroke: Math.max(trackWidth, progressWidth, glowEnabled ? glowStrokeWidth : 0)
    readonly property real safeRadius: (Math.min(arcRoot.width, arcRoot.height) / 2) - arcRoot.margin - (maxStroke / 2)

    // 1.Grey/Base Background Track Ring
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        visible: arcRoot.trackVisible

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcRoot.trackColor
            strokeWidth: arcRoot.trackWidth
            capStyle: arcRoot.capStyle

            PathAngleArc {
                centerX: arcRoot.width / 2
                centerY: arcRoot.height / 2
                radiusX: arcRoot.safeRadius
                radiusY: arcRoot.safeRadius
                startAngle: arcRoot.startAngle
                sweepAngle: arcRoot.sweepAngleTotal
            }
        }
    }

    // 2. Ambient Glow / Aura Layer
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        opacity: arcRoot.glowOpacity
        visible: arcRoot.glowEnabled
        z: 1

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcRoot.glowColor
            strokeWidth: arcRoot.glowStrokeWidth
            capStyle: arcRoot.capStyle

            PathAngleArc {
                centerX: arcRoot.width / 2
                centerY: arcRoot.height / 2
                radiusX: arcRoot.safeRadius
                radiusY: arcRoot.safeRadius
                startAngle: arcRoot.startAngle
                sweepAngle: Math.min(Math.max((value - minValue) / (maxValue - minValue), 0), 1) * arcRoot.sweepAngleTotal
            }
        }
    }

    // 3. Primary Solid Progress Arc
    Shape {
        anchors.fill: parent
        antialiasing: true
        layer.enabled: true
        layer.samples: 8
        visible: arcRoot.arcVisible
        z: 2

        ShapePath {
            fillColor: "transparent"
            strokeColor: arcRoot.progressColor
            strokeWidth: arcRoot.progressWidth
            capStyle: arcRoot.capStyle

            PathAngleArc {
                centerX: arcRoot.width / 2
                centerY: arcRoot.height / 2
                radiusX: arcRoot.safeRadius
                radiusY: arcRoot.safeRadius
                startAngle: arcRoot.startAngle
                sweepAngle: Math.min(Math.max((value - minValue) / (maxValue - minValue), 0), 1) * arcRoot.sweepAngleTotal
            }
        }
    }
}