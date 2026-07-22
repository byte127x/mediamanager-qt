import QtQuick
import QtQuick.Effects

Image {
    id: imageRoot
    property int radius: 5
    fillMode: Image.PreserveAspectCrop
    source: "qrc:/ImgAssets/album.svg"

    layer.enabled: true

    layer.effect: MultiEffect {
        source: imageRoot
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
        width: imageRoot.width
        height: imageRoot.height
        layer.enabled: true
        visible: false

        Rectangle {
            width: imageRoot.width
            height: imageRoot.height
            radius: imageRoot.radius
        }
    }


}
