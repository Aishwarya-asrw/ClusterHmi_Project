import QtQuick
import QtQuick.Shapes
import "qrc:/uiPresenters/commonComponents"
import "components"

Item {
    id: twoDial
    width: 1920
    height: 720

    // Background Image
    Image {
        id: bgImage
        source: "qrc:/defaultColor/images/Background.png"
        x: 0
        y: 0
        width: 1920
        height: 720
        z: 0
    }
    Image {
        id: contentBg
        x: 440
        y: 140
        width: 1040
        height: 436
        source: "qrc:/defaultColor/images/contentbg.png"
        fillMode: Image.Stretch
        opacity: 1
        z: 0
    }
    // LEFT SLAB
    Image {
        id: slabLeft
        source: "qrc:/defaultColor/images/SlabL.png"
        x: 0
        y: 0
        width: 1920
        height: 720
        fillMode: Image.PreserveAspectFit
        z: 1
    }
    // RIGHT SLAB
    Image {
        id: slabRight
        source: "qrc:/defaultColor/images/SlabR.png"
        x: 0
        y: 0
        width: 1920
        height: 720
        fillMode: Image.PreserveAspectFit
        z: 1
    }
    // Left RPM gauge
    Image {
        id: rpmFace
        x: 38
        y: 198
        width: 328
        height: 328
        source: "qrc:/defaultColor/images/face.png"
        fillMode: Image.PreserveAspectFit
        opacity: 1
        z: 2
    }
    ProgressbarArcText {
        id: rpmArcText
        x: 36
        y: 196
        width: 332
        height: 332
        z: 3
        minValue: 0
        maxValue: 5.6
        //value: vehicleDataReader ? vehicleDataReader.rpm : 0
        value: vehicleDataReader ? vehicleDataReader.rpm / 1000 : 0
        trackWidth: 14//26
        //progressWidth: 14//22
        glowStrokeWidth: 18//30
        trackColor: "#22303F"
        progressColor: "#4FC3FF"
        glowColor: "#448AFF"
        glowOpacity: 0.35
        trackVisible: true
        glowEnabled: false
        arcVisible: true
        capStyle: ShapePath.SquareCap
        margin: 0
        unitText: "x1000 rpm"
        valueTextX: 100
        valueTextY: 91
        valueTextWidth: 136
        valueTextHeight: 106
        unitTextX: 91.5
        unitTextY: 193.5
        unitTextWidth: 153
        unitTextHeight: 35
        valueFontFamily: "Barlow"
        valueFontSize: 96 //76
        valueFontWeight: Font.DemiBold
        valueLetterSpacing: 0
        unitFontFamily: "Barlow"
        unitFontSize: 32
        unitFontWeight: Font.Medium
        unitLetterSpacing: 1.28
    }

    // RIGHT SPEED GAUGE
    Image {
        id: speedFace
        x: 1554
        y: 198
        width: 328
        height: 328
        source: "qrc:/defaultColor/images/face.png"
        fillMode: Image.PreserveAspectFit
        opacity: 1
        z: 2
    }
    ProgressbarArcText {
        id: speedArcText
        x: 1552
        y: 196
        width: 332
        height: 332
        z: 3
        minValue: 0
        maxValue: 240
        value: vehicleDataReader ? vehicleDataReader.velspeed : 0
        trackWidth: 14
        //progressWidth: 14//4less
        glowStrokeWidth: 18//4extra
        trackColor: "#22303F"
        progressColor: "#4FC3FF"
        glowColor: "#FF3333"
        glowOpacity: 0.35
        trackVisible: true
        glowEnabled: false
        arcVisible: true
        capStyle: ShapePath.SquareCap
        margin: 0
        unitText: "km/h"
        valueTextX: 114.5
        valueTextY: 127
        valueTextWidth: 107
        valueTextHeight: 106
        unitTextX: 129
        unitTextY: 229.5
        unitTextWidth: 78
        unitTextHeight: 35
        valueFontSize: 96 //76
        valueFontWeight: Font.DemiBold
        unitFontSize: 32
        unitFontWeight: Font.Medium
        unitLetterSpacing: 1.28
    }
    // Image {
    //     id: fuelIcon
    //     x: 32
    //     y: 624
    //     width: 32
    //     height: 32
    //     source: "qrc:/defaultColor/images/fuel.png"
    //     fillMode: Image.PreserveAspectFit
    //     opacity: 1
    //     z: 3
    // }
    // FUEL GAUGE
    // ProgressbarHorizontal {
    //     id: fuelBar
    //     x: 32
    //     y: 672
    //     width: 336
    //     height: 10
    //     minValue: 0
    //     maxValue: 240
    //     value:vehicleDataReader ? vehicleDataReader.velspeed : 0
    //     trackColor: "#22303F"
    //     progressColor: "#4FC3FF"
    //     reserveColor: "#FFB020"
    //     reserveVisible: true
    //     trackVisible: true
    //     progressVisible: true
    //     reserveThreshold: 30
    // }
    // Image {
    //     id: leftTempIcon
    //     x: 1552
    //     y: 624
    //     width: 32
    //     height: 32
    //     source: "qrc:/defaultColor/images/temp.png"
    //     fillMode: Image.PreserveAspectFit
    //     opacity: 1
    //     z: 3
    // }
    // ProgressbarHorizontal {
    //     id: rightTempGauge
    //     x: 1552
    //     y: 672
    //     width: 336
    //     height: 10
    //     minValue: 0
    //     maxValue: 240
    //     value: vehicleDataReader ? vehicleDataReader.velspeed : 0
    //     trackColor: "#22303F"
    //     progressColor: "#4FC3FF"
    //     reserveColor: "#FF3030"
    //     reserveVisible: true
    //     trackVisible: true
    //     progressVisible: true
    //     reserveThreshold: 200
    //     thresholdAtEnd: true
    // }

    ProgressbarHorizantalText {
        id: fuelGauge
        x: 32
        y: 624
        width: 336
        height: 64
        minValue: 0
        maxValue: 240
        value: vehicleDataReader ? vehicleDataReader.velspeed : 0
        valueTextVisible: true
        valueAsPercentage: false
        valueSuffix: "%"
        valueDecimals: 0
        iconVisible: true
        iconSource: "qrc:/defaultColor/images/fuel.png"
        secondaryTextVisible: false
        barY: 48
        barHeight: 10
        barRadius: 5
        trackColor: "#22303F"
        progressColor: "#4FC3FF"
        reserveColor: "#FFB020"
        reserveVisible: true
        reserveThreshold: 30
        thresholdAtEnd: false
        fillFromLeft: true
    }
    ProgressbarHorizantalText {
        id: rightTempGauge2
        x: 1552
        y: 624
        width: 336
        height: 64
        minValue: 0
        maxValue: 240
        value: vehicleDataReader ? vehicleDataReader.velspeed : 0
        valueTextVisible: true
        valueAsPercentage: false
        valueSuffix: "°C"
        valueDecimals: 0
        iconVisible: true
        iconSource: "qrc:/defaultColor/images/temp.png"
        secondaryTextVisible: false
        barY: 48
        barHeight: 10
        barRadius: 5
        trackColor: "#22303F"
        progressColor: "#4FC3FF"
        reserveColor: "#FF3030"
        reserveVisible: true
        reserveThreshold: 200
        thresholdAtEnd: true
        fillFromLeft: true
    }
}
































































































