import QtQuick
import QtQuick.Window

Window
{
    id: rootWindow
    width: 1920
    height: 720
    visible: true
    title: qsTr("Cluster HMI")
    color: "#060A10"

    function applicationInitialized()
    {
        console.log("applicationInitialized")
        mainViewLoader.source = "qrc:/uiPresenters/ClusterMainView.qml"
    }

    Loader
    {
        id: mainViewLoader
        anchors.fill: parent
        // onStatusChanged: {
        //             console.log("mainViewLoader status:", status, "error:", errorString)
        // }
    }
}