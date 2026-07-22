import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtMultimedia

import "Panels"
import "Components"
import "Pages"

Window {
    required property CppBridge cppbridge;
    width: 1080
    height: 560

    minimumHeight: 410
    minimumWidth: 675

    visible: true
    title: "MediaManager"

    property int panelPadding: 15
    property int sidebarWidth: 135
    property int controlsHeight: 100

    MenuBar {
        Menu {
            title: "File"
            MenuItem {
                text: "Open"
                onTriggered: console.log("Open action triggered!")
            }
            MenuItem {
                text: "Save"
                onTriggered: console.log("Save action triggered!")
            }
        }
    }

    // Background
    Image {
        source: "qrc:/ImgAssets/bg.png"

        x: Math.min(0, (1920 - parent.width) / -2)
        y: Math.min(0, (1080 - parent.height) / -2)
        width: Math.max(1920, parent.width)
        height: Math.max(1080, parent.height)
    }

    SidebarPanel {
        id: sidebar

        x: panelPadding
        y: panelPadding
        width: sidebarWidth
        height: parent.height - (panelPadding * 3) - (controlsHeight)

        albumPage: albumViewPage
    }

    ControlsPanel {
        x: panelPadding
        y: parent.height - panelPadding - controlsHeight
        width: parent.width - (panelPadding * 2)
        height: controlsHeight

        bridge: cppbridge
    }

    RowLayout {
        x: (panelPadding * 2) + sidebarWidth
        y: panelPadding
        width: parent.width - (panelPadding * 3) - sidebarWidth
        height: parent.height - (panelPadding * 3) - (controlsHeight)

        spacing: 15

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: sidebar.tab

            HomePage { }
            ArtistsPage { }
            AlbumsPage { }
            SongsPage { bridge: cppbridge }
            YearsPage { }
            Item { }
            AlbumViewPage { id: albumViewPage }
        }

        QueuePanel {
            bridge: cppbridge
            Layout.preferredWidth: 200
            Layout.fillHeight: true
        }
    }

    Component.onCompleted: {
        cppbridge.init()
    }

    Shortcut {
        context: Qt.ApplicationShortcut
        sequences: ["Space"]

        onActivated: {
            cppbridge.togglePlayback()
        }
    }
}
