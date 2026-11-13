import QtQuick

Item
{
    id: clusterMainView
    width: 1920
    height: 720

    Rectangle
    {
        width: 200
        height: 200
        color: "#FF0000"
    }

    Loader
    {
        id: mainViewLoader
        anchors.fill: parent
        source: "qrc:/uiPresenters/commonComponents/StatusBar.qml"
        //source: uiResource.commonUrl + "/StatusBar.qml"

    }

}
