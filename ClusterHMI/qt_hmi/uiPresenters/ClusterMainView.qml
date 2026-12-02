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
    Loader {
            id: telltaleLoader
            z: 10
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 20

            // Point to where Telltale.qml is registered in your .qrc / .rcc
            source: "qrc:/uiPresenters/common/Telltale.qml"

            onStatusChanged: {
                if (status === Loader.Error) {
                    console.warn("Failed to load Telltale.qml:", source)
                }
            }
    }
}

