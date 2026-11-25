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
    ProgressbarImageText {
        id: rpmImageArc
        x: 36
        y: 196
        width: 332
        height: 332
        z: 3
        minValue: 0
        maxValue: 5.6
        value: vehicleDataReader ? vehicleDataReader.rpm/1000.0 : 0
        valueDecimalPlaces: 1
        trackTexture: "qrc:/defaultColor/images/Track.png"
        progressTexture: "qrc:/defaultColor/images/Color_Track.png"
        innerGlowMaskTexture: "qrc:/defaultColor/images/Inner_Glow_Track.png"
        outerGlowMaskTexture: "qrc:/defaultColor/images/Outer_Glow_Track.png"
        needleTexture: "qrc:/defaultColor/images/needle.png"
        capStyle: ShapePath.SquareCap
        arcRadius: 158.5
        progressWidth: 14
        innerGlowWidth: 30.8
        outerGlowWidth: 44.8
        outerGlowEnabled: true
        needleVisible: false
        textVisible: true
        // TEXT SETTINGS
        showValue: true
        showUnit: true
        unitText: "x1000 rpm"
        textColor: "white"
        textLayoutMode: "custom"
        // VALUE TEXT POSITION
        valueTextX: 100
        valueTextY: 91
        valueTextWidth: 136
        valueTextHeight: 106
        // VALUE TYPOGRAPHY
        valueFontFamily: "Barlow"
        valueFontSize: 96
        valueFontWeight: Font.DemiBold
        valueLetterSpacing: 0
        // UNIT TEXT POSITION
        unitTextX: 91.5
        unitTextY: 193.5
        unitTextWidth: 153
        unitTextHeight: 35
        // UNIT TYPOGRAPHY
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
    ProgressbarImageText {
        id: speedImageArc
        x: 1552
        y: 196
        width: 332
        height: 332
        z: 3
        minValue: 0
        maxValue: 240
        value: vehicleDataReader ? vehicleDataReader.velspeed : 0
        valueDecimalPlaces: 0
        trackTexture: "qrc:/defaultColor/images/Track.png"
        progressTexture: "qrc:/defaultColor/images/Color_Track.png"
        innerGlowMaskTexture: "qrc:/defaultColor/images/Inner_Glow_Track.png"
        outerGlowMaskTexture: "qrc:/defaultColor/images/Outer_Glow_Track.png"
        needleTexture: "qrc:/defaultColor/images/needle.png"
        capStyle: ShapePath.SquareCap
        arcRadius: 158.5
        progressWidth: 14
        innerGlowWidth: 30.8
        outerGlowWidth: 44.8
        trackVisible: true
        arcVisible: true
        innerGlowEnabled: true
        outerGlowEnabled: false
        needleVisible: false
        textVisible: true
        // TEXT SETTINGS
        showValue: true
        showUnit: true
        unitText: "km/h"
        textColor: "white"
        textLayoutMode: "custom"
        // VALUE TEXT POSITION
        valueTextX: 114.5
        valueTextY: 127
        valueTextWidth: 107
        valueTextHeight: 106
        // VALUE TYPOGRAPHY
        valueFontFamily: "Barlow"
        valueFontSize: 96
        valueFontWeight: Font.DemiBold
        valueLetterSpacing: 0
        // UNIT TEXT POSITION
        unitTextX: 129
        unitTextY: 229.5
        unitTextWidth: 78
        unitTextHeight: 35
        // UNIT TYPOGRAPHY
        unitFontFamily: "Barlow"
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
    //ProgressbarImageHorizontal {
    //     id: fuelGauge
    //     x: 32
    //     y: 672
    //     width: 336
    //     height: 10
    //     minValue: 0
    //     maxValue: 240
    //     value: vehicleDataReader ? vehicleDataReader.velspeed : 0
    //     trackTexture: "qrc:/defaultColor/images/Bar_Gray_Track.png"
    //     colorTexture: "qrc:/defaultColor/images/Bar_Color_Track.png"
    //     maskTexture: "qrc:/defaultColor/images/Bar_Mask.png"
    //     fillFromLeft: true
    //     trackVisible: true
    //     progressVisible: true
    //     trackOpacity: 1.0
    //     progressOpacity: 1.0
    // }

    // ProgressbarImageHorizontal {
    //     id: rightTempGauge
    //     x: 1552
    //     y: 672
    //     width: 336
    //     height: 10
    //     minValue: 0
    //     maxValue: 240
    //     value: vehicleDataReader ? vehicleDataReader.velspeed : 0
    //     trackTexture: "qrc:/defaultColor/images/Bar_Gray_Track.png"
    //     colorTexture: "qrc:/defaultColor/images/Bar_Color_Track.png"
    //     maskTexture: "qrc:/defaultColor/images/Bar_Mask.png"
    //     fillFromLeft: true
    //     trackVisible: true
    //     progressVisible: true
    //     trackOpacity: 1.0
    //     progressOpacity: 1.0
    // }

    //with Text and icon
    ProgressbarImageHorizontalText {
        id: fuelGauge
        x: 32
        y: 624
        width: 336
        height: 64
        minValue: 0
        maxValue: 100
        value: vehicleDataReader ? vehicleDataReader.velspeed : 0
        valueTextVisible: true
        valueAsPercentage: false
        valueSuffix: "%"
        valueDecimals: 0
        valueTextX: 44
        valueTextY: -2
        secondaryTextVisible: false
        iconVisible: true
        iconSource: "qrc:/defaultColor/images/fuel.png"
        iconX: 0
        iconY: 0
        iconWidth: 32
        iconHeight: 32
        trackTexture: "qrc:/defaultColor/images/Bar_Gray_Track.png"
        colorTexture: "qrc:/defaultColor/images/Bar_Color_Track.png"
        maskTexture: "qrc:/defaultColor/images/Bar_Mask.png"
        fillFromLeft: true
        barY: 48
        barHeight: 10
        trackVisible: true
        progressVisible: true
        trackOpacity: 1.0
        progressOpacity: 1.0
    }
    ProgressbarImageHorizontalText {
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
        valueTextX: 44
        valueTextY: -2
        secondaryTextVisible: false
        iconVisible: true
        iconSource: "qrc:/defaultColor/images/temp.png"
        iconX: 0
        iconY: 0
        iconWidth: 32
        iconHeight: 32
        trackTexture: "qrc:/defaultColor/images/Bar_Gray_Track.png"
        colorTexture: "qrc:/defaultColor/images/Bar_Color_Track.png"
        maskTexture: "qrc:/defaultColor/images/Bar_Mask.png"
        fillFromLeft: true
        barY: 48
        barHeight: 10
        trackVisible: true
        progressVisible: true
        trackOpacity: 1.0
        progressOpacity: 1.0
    }


}































































































