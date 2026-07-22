import QtQuick
import QtQuick.Layouts
import QtQuick.VectorImage

Rectangle {
    id: buttonRoot
    state: "Default"
    property string text: ""
    property ButtonGroup group
    property string image

    property int imageHeight: 0
    property int imageWidth: imageHeight
    property var selectedValue

    property var click;
    property var clickMouseArea: buttonMouseArea.clickProcedure

    property bool centerText: false

    border.width: 1
    border.color: "#88161616"

    height: 30
    width: 30
    radius: 5

    MouseArea {
        id: buttonMouseArea
        activeFocusOnTab: true
        //focus: true

        anchors.fill: parent
        hoverEnabled: true

        function clickProcedure() {
            if (click !== undefined) {click()}
            if (buttonRoot.group == null) {
                return
            }

            // buttonRoot.state = "Selected"

            focus = true
        }

        onClicked: {
            clickProcedure()
        }
        onFocusChanged: {
            //console.log(`${focus} } ${buttonRoot.text}`)

            if (buttonRoot.group) {
                if (focus) {
                    buttonRoot.group.selected = buttonRoot
                    buttonRoot.group.updateSelected()
                }
            } else {
                if (focus) {
                    buttonRoot.state = "Hovered"
                } else {
                    buttonRoot.state = "Default"
                }
            }
        }

        onEntered: {
            if (buttonRoot.group) {
                if (buttonRoot.group.selected !== buttonRoot) {
                    buttonRoot.state = "Hovered"
                }
            } else {
                buttonRoot.state = "Hovered"
            }
        }
        onExited: {
            if (buttonRoot.group) {
                if (buttonRoot.group.selected !== buttonRoot) {
                    buttonRoot.state = "Default"
                }
            } else {
                buttonRoot.state = "Default"
            }
        }
        onPressed: {
            if (buttonRoot.group == null) {
                buttonRoot.state = "Selected"
            }
        }
        onReleased: {
            if ((buttonRoot.group == null) && containsMouse) {
                buttonRoot.state = "Hovered"
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 5

        VectorImage {
            id: internalImg
            source: buttonRoot.image

            Layout.maximumHeight: (buttonRoot.imageHeight < 1) ? buttonRoot.height - 10 : buttonRoot.imageHeight
            Layout.maximumWidth: (buttonRoot.imageWidth < 1) ? buttonRoot.height - 10 : buttonRoot.imageWidth
            fillMode: Image.PreserveAspectFit

            preferredRendererType: VectorImage.CurveRenderer

            // hacky centering of images in no-text buttons
            x: 0
            Component.onCompleted: {
                if (buttonLabel.text === "") {
                    x += (buttonRoot.width - (internalImg.width + 10)) / 2
                }
            }
        }

        Label {
            id: buttonLabel
            text: buttonRoot.text
            //anchors.centerIn: buttonRoot

            Layout.fillHeight: true
            Layout.fillWidth: centerText

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        Item { Layout.fillWidth: true }

    }

    // makes sure that the group knows the button is a part of it
    Component.onCompleted: {
        if (buttonRoot.group != null) {
            buttonRoot.group.allItems.push(buttonRoot)
        } else {

        }
    }

    states: [
        State {
            name: "Default"
            PropertyChanges { target: buttonRoot; color: "#44060606"; border.color: "#88161616" }
        },
        State {
            name: "Hovered"
            PropertyChanges { target: buttonRoot; color: "#88242424"; border.color: "#88323232" }
        },
        State {
            name: "Selected"
            PropertyChanges { target: buttonRoot; color: "#88161616"; border.color: "#88323232" }
        }
    ]

    transitions: Transition {
        ColorAnimation { properties: "color"; duration: 150; easing.type: Easing.InOutCubic }
    }
}
