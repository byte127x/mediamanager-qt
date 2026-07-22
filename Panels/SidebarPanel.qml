import QtQuick
import QtQuick.Layouts
import "../Components"

CardFrame {
    property var tab: selectedMenuItem.selectedValue
    property var albumPage
    ButtonGroup { id: selectedMenuItem; selected: homeBtn }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        Button {
            id: homeBtn
            state: "Selected"

            text: qsTr("Home")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 0
        }

        Button {
            text: qsTr("Artists")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 1
        }

        Button {
            text: qsTr("Albums")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 2
        }

        Button {
            text: qsTr("Songs")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 3
        }

        Button {
            text: qsTr("Years")
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 4
        }

        Button {
            text: qsTr("Playlists")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 5
        }

        Button {
            id: albumPageDummy
            visible: false

            text: qsTr("Playlists")
            image: ""
            group: selectedMenuItem
            Layout.fillWidth: true
            selectedValue: 6
        }

        Item { Layout.fillHeight: true; }

    }

    Connections {
        target: cppbridge

        function onOpenAlbumPage(albumID) {
            albumPage.albumID = albumID
            albumPage.updateAlbumInfo()

            //albumPageDummy.focus = true
            albumPageDummy.clickMouseArea()//{x: 0, y: 0, wasHeld: false})
            //selectedMenuItem.selected = albumPageDummy
            //selectedMenuItem.selectedValue = 6
            //selectedMenuItem.updateSelected()
        }
    }
}
