import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

CardFrame {
    default property alias content: column.children
    property bool isVerticalScrollable: true

    ScrollView {
        anchors.fill: parent
        anchors.margins: 15
        anchors.rightMargin: 5

        contentWidth: availableWidth
        contentHeight: isVerticalScrollable ? column.height : 0

        ColumnLayout {
            id: column

            width: parent.width - 10
            spacing: 10
        }
    }
}
