import QtQuick

Item {
    id: root
    width: 1920
    height: 720

    property string layoutMode: "TwoDial"
    //property string layoutMode: "TwoDialImages"
    Loader {
        id: layoutLoader
        anchors.fill: parent
        source: {
            switch (root.layoutMode) {
            case "OneDial":
                return "qrc:/uiPresenters/defaultColor/OneDial.qml"

            case "TwoDial":
                return "qrc:/uiPresenters/defaultColor/TwoDial.qml"

            case "Digital":
                return "qrc:/uiPresenters/defaultColor/Digital.qml"

            case "TwoDialImages":
                return "qrc:/uiPresenters/defaultColor/TwoDialImages.qml"

            default:
                return "qrc:/uiPresenters/defaultColor/TwoDial.qml"
            }
        }
    }
}