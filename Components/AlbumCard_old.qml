import QtQuick
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: base
    color: "#44111111"
    border.color: "#88333333"
    border.width: 1
    radius: 10

    property int cardWidth: 175
    property int cardHeight: 240

    height: cardHeight
    width: cardWidth

    property string title: "Abbey Road"
    property string artist: "The Beatles"
    property var imgSource

    ColumnLayout {
        spacing: 8
        Picture {
            Layout.preferredWidth: base.width
            Layout.preferredHeight: base.width
            radius: 0
            source: imgSource
        }

        ColumnLayout {
            Layout.preferredHeight: 45
            Layout.fillWidth: true
            spacing: 0

            Label {
                text: title
                Layout.preferredHeight: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                Layout.fillWidth: true
            }

            Label {
                text: artist
                Layout.preferredHeight: 15
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                Layout.fillWidth: true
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
}
