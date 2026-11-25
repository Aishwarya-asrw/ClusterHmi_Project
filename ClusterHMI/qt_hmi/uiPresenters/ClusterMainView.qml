import QtQuick

Item {
    id: clusterMainView

    width: 1920
    height: 720

    Loader {
        id: themeLoader
        anchors.fill: parent
        source: "qrc:/uiPresenters/defaultColor/DefaultColor.qml"
    }
}

