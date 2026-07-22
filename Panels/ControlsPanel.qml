import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

CardFrame {
    height: 100
    width: 800

    property var bridge
    RowLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        uniformCellSizes: true

        // Album Info
        GridLayout {
            columns: 2
            columnSpacing: 10

            Picture {
                id: albumArt
                Layout.fillHeight: true
                Layout.minimumWidth: height
                Layout.preferredWidth: height

                Layout.rowSpan: 3
            }

            Label { text: "Song"; font.pixelSize: 16; Layout.fillWidth: true; id: songText;  }
            Label { text: "Default Artist"; font.pixelSize: 15; Layout.fillWidth: true; id: artistText; }
            Label { text: "Default Albumus"; font.pixelSize: 15; Layout.fillWidth: true; id: albumText; }

            Layout.fillWidth: true
            Layout.horizontalStretchFactor: 1
            clip: true
        }

        // Playback Controls
        ColumnLayout {
            RowLayout {
                Layout.alignment: Qt.AlignCenter
                spacing: 10

                Button {image: "qrc:/ImgAssets/Assets/shuffle-solid-full.svg"; text: ""; width: 30; height: 30; imageHeight: 15;}
                Button {
                    image: "qrc:/ImgAssets/Assets/backward-step-solid-full.svg"; text: ""; width: 30; height: 30; imageHeight: 15;
                    click: function () { cppbridge.prev() }
                }
                Button {
                    id: playButton
                    image: "qrc:/ImgAssets/Assets/play-solid-full.svg"; text: ""
                    width: 35; height: 35
                    click: function() {
                        cppbridge.togglePlayback()
                    }
                }
                Button {
                    image: "qrc:/ImgAssets/Assets/forward-step-solid-full.svg"; text: ""; width: 30; height: 30; imageHeight: 15;
                    click: function () { cppbridge.next() }
                }
                Button {image: "qrc:/ImgAssets/Assets/repeat-solid-full.svg"; text: ""; width: 30; height: 30; imageHeight: 15;}
            }

            RowLayout {
                spacing: 0
                Label {text: "0:00"; id: startingLabel}
                Slider {
                    Layout.fillWidth: true
                    id: trackSlider

                    from: 0
                    to: 1
                    value: 0

                    onMoved: {
                        cppbridge.setPosition(trackSlider.value)
                    }
                }
                Label {text: "0:00"; id: endingLabel}

                Layout.fillWidth: true
                Layout.maximumWidth: 1000
                Layout.alignment: Qt.AlignCenter
            }
            Item { Layout.fillWidth: true }

            Layout.fillWidth: true
            Layout.horizontalStretchFactor: 3

            Layout.maximumWidth: 1000
            Layout.alignment: Qt.AlignCenter
        }

        // Other
        RowLayout {
            Item {Layout.fillWidth: true; }
            Button { image: "qrc:/ImgAssets/Assets/bars-solid-full.svg"; width: 35; height: 35; imageHeight: 20; }
            Button { image: "qrc:/ImgAssets/Assets/volume-high-solid-full.svg"; width: 35; height: 35; imageHeight: 20; }
            Button { image: "qrc:/ImgAssets/Assets/gear-solid-full.svg"; width: 35; height: 35; imageHeight: 20; }

            Layout.horizontalStretchFactor: 1
            Layout.fillWidth: true
            clip: true
            spacing: 10
        }
    }

    Connections {
        target: cppbridge

        function onLengthChanged(len) {
            trackSlider.to = len
            endingLabel.text = cppbridge.lengthToTime(len)

        }
        function onPositionChanged(pos) {
            trackSlider.value = pos
            startingLabel.text = cppbridge.lengthToTime(pos)
        }

        function onStartPlaying() {
            playButton.image = "qrc:/ImgAssets/Assets/pause-solid-full.svg"
        }

        function onStopPlaying() {
            playButton.image = "qrc:/ImgAssets/Assets/play-solid-full.svg"
        }

        function onDisplayMediaInfo(title, artist, album, coverart) {

            songText.text = title
            artistText.text = artist
            albumText.text = album
            albumArt.source = coverart
        }
    }
}
