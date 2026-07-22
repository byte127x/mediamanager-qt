import QtQuick

Text {
    font.pixelSize: 13
    //font.family: "Segoe UI"
    color: "#fafafa"
    elide: Text.ElideRight

    property string type;

    Component.onCompleted: {
        if (type == "h1") {font.pixelSize = 28;}
        if (type == "h2") {font.pixelSize = 24;}
        if (type == "h3") {font.pixelSize = 20;}
        if (type == "h4") {font.pixelSize = 16;}
        if (type == "h5") {font.pixelSize = 14;}
    }
}
