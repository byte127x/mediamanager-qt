import QtQuick
import QtQuick.Layouts
import QtQuick.Effects
import QtQuick.Controls
import "."

Rectangle {
    id: base
    color: "#44111111"
    border.color: "#88333333"
    border.width: 1
    radius: 10

    state: "default"

    property int cardWidth: 175
    property int cardHeight: 240
    property real cardAspectRatio: cardHeight / cardWidth

    height: cardHeight
    width: cardWidth

    property string title: "Abbey Road"
    property string artist: "The Beatles"
    property var imgSource
    property int albumID: 0


    ContextMenu.menu: Menu {
        popupType: Popup.Window

        MenuItem {
            text: qsTr("Eat Tomato")
            onTriggered: { /* ... */ }
        }
        MenuItem {
            text: qsTr("Throw Tomato")
            onTriggered: { /* ... */ }
        }
        MenuItem {
            text: qsTr("Squash Tomato")
            onTriggered: { /* ... */ }
        }
    }

    ColumnLayout {
        spacing: 8
        Picture {
            Layout.preferredWidth: base.width
            Layout.preferredHeight: base.width
            radius: 0
            source: imgSource
        }

        ColumnLayout {
            property int textHorizontalSpacing: 15

            Layout.preferredHeight: 45
            Layout.margins: textHorizontalSpacing
            Layout.topMargin: ((base.height - base.width) - 65) / 2  // tries to perfectly center text using margins

            Layout.bottomMargin: 0
            //Layout.topMargin: 0
            Layout.fillWidth: true
            spacing: 0

            Label {
                text: title
                Layout.preferredHeight: 20
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                Layout.preferredWidth: base.width - (parent.textHorizontalSpacing * 2)

                type: "h5"
            }

            Label {
                text: artist
                Layout.preferredHeight: 20
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                Layout.preferredWidth: base.width - (parent.textHorizontalSpacing * 2)
            }
        }
    }

    layer.enabled: true
    layer.effect: MultiEffect {
        source: base
        //anchors.fill: imageRoot
        maskEnabled: true
        maskSource: mask

        maskSpreadAtMin: 1
        maskThresholdMin: 0.5
    }
    /*layer.effect: OpacityMask {
        //anchors.fill: imageRoot
        source: imageRoot
        maskSource: mask
    }*/

    Item {
        id: mask
        width: base.width
        height: base.height
        layer.enabled: true
        visible: false

        Rectangle {
            width: base.width
            height: base.height
            radius: base.radius
        }
    }

    MouseArea {
        id: buttonMouseArea
        activeFocusOnTab: true
        //focus: true

        anchors.fill: parent
        hoverEnabled: true

        onClicked: {
            focus = true

            cppbridge.loadAlbumPage(albumID)
        }
        onFocusChanged: {
            //console.log(`${focus} } ${buttonRoot.text}`)

            if (focus) {
                base.state = "hovered"
            } else {
                base.state = "default"
            }
        }

        onEntered: {
            base.state = "hovered"
        }
        onExited: {
            base.state = "default"
        }
        onPressed: {
            base.state = "selected"
        }
        onReleased: {
            base.state = "hovered"
        }
    }

    states: [
        State {
            name: "default"
            PropertyChanges { target: base; color: "#44111111"; border.color: "#00333333" }
        },
        State {
            name: "hovered"
            PropertyChanges { target: base; color: "#66111111"; border.color: "#66333333" }
        },
        State {
            name: "selected"
            PropertyChanges { target: base; color: "#44111111"; border.color: "#66333333" }
        }
    ]

    transitions: Transition {
        ColorAnimation { properties: "color"; duration: 150; easing.type: Easing.InOutCubic }
    }
}
