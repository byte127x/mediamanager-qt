import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../Components"

BasePage {
    LabeledSeparator {text: "Welcome ..."; type: "h1"}
    ScrollView {
        Layout.fillWidth: true
        RowLayout {
            anchors.bottomMargin: 10
            spacing: 10
        }
    }

    //Label {text: "ok leave now"}
}
