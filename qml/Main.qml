import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 1000
    height: 760
    minimumWidth: 760
    minimumHeight: 650
    visible: true
    title: "Крестики-нолики"
    color: "#101827"
    property color panel: "#1b293b"
    property color muted: "#9aabc0"

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth
        ColumnLayout {
            width: Math.min(window.width - 48, 820)
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 22
            Item { Layout.preferredHeight: 12 }
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 5
                Label {
                    text: "КРЕСТИКИ-НОЛИКИ"
                    color: "white"
                    font.pixelSize: 34
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter
                }
                Label {
                    text: "Классическая игра с тремя уровнями сложности"
                    color: window.muted
                    font.pixelSize: 15
                    Layout.alignment: Qt.AlignHCenter
                }
            }
            Rectangle {
                Layout.fillWidth: true
                radius: 18
                color: window.panel
                implicitHeight: settingsColumn.implicitHeight + 32
                ColumnLayout {
                    id: settingsColumn
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 12
                    Label { text: "РЕЖИМ ИГРЫ"; color: window.muted; font.bold: true; font.pixelSize: 12 }
                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            text: "Против компьютера"
                            checkable: true
                            checked: game.againstComputer
                            onClicked: { game.againstComputer = true; game.newGame() }
                            Layout.fillWidth: true
                        }
                        Button {
                            text: "Два игрока"
                            checkable: true
                            checked: !game.againstComputer
                            onClicked: { game.againstComputer = false; game.newGame() }
                            Layout.fillWidth: true
                        }
                    }
                    RowLayout {
                        visible: game.againstComputer
                        Layout.fillWidth: true
                        Label { text: "Сложность"; color: "white" }
                        Item { Layout.fillWidth: true }
                        ComboBox {
                            model: ["Лёгкая", "Средняя", "Сложная"]
                            currentIndex: game.difficulty
                            onActivated: { game.difficulty = currentIndex; game.newGame() }
                        }
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true
                radius: 18
                color: window.panel
                implicitHeight: boardColumn.implicitHeight + 36
                ColumnLayout {
                    id: boardColumn
                    anchors.fill: parent
                    anchors.margins: 18
                    spacing: 18
                    Label {
                        text: game.status
                        color: "white"
                        font.pixelSize: 24
                        font.bold: true
                        Layout.alignment: Qt.AlignHCenter
                    }
                    GridLayout {
                        Layout.alignment: Qt.AlignHCenter
                        columns: 3
                        rowSpacing: 9
                        columnSpacing: 9
                        Repeater {
                            model: 9
                            delegate: Rectangle {
                                required property int index
                                width: Math.min(150, (window.width - 110) / 3)
                                height: width
                                radius: 14
                                color: mouseArea.containsMouse ? "#2b405b" : "#24364d"
                                border.width: 1
                                border.color: "#344b67"
                                Label {
                                    anchors.centerIn: parent
                                    text: game.cells[index]
                                    color: text === "X" ? "#55b6ff" : "#ffad66"
                                    font.pixelSize: parent.width * 0.58
                                    font.bold: true
                                }
                                MouseArea {
                                    id: mouseArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: game.playCell(index)
                                }
                            }
                        }
                    }
                    Button {
                        text: "Новая игра"
                        Layout.alignment: Qt.AlignHCenter
                        highlighted: true
                        onClicked: game.newGame()
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true
                radius: 18
                color: window.panel
                implicitHeight: statsColumn.implicitHeight + 28
                ColumnLayout {
                    id: statsColumn
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 10
                    Label { text: "СТАТИСТИКА"; color: window.muted; font.bold: true; font.pixelSize: 12 }
                    RowLayout {
                        Layout.fillWidth: true
                        Repeater {
                            model: [
                                { name: "Игр", value: game.games },
                                { name: "Побед", value: game.wins },
                                { name: "Ничьих", value: game.draws },
                                { name: "Поражений", value: game.losses }
                            ]
                            delegate: ColumnLayout {
                                required property var modelData
                                Layout.fillWidth: true
                                Label {
                                    text: modelData.value
                                    color: "white"
                                    font.pixelSize: 25
                                    font.bold: true
                                    Layout.alignment: Qt.AlignHCenter
                                }
                                Label {
                                    text: modelData.name
                                    color: window.muted
                                    Layout.alignment: Qt.AlignHCenter
                                }
                            }
                        }
                    }
                }
            }
            Label {
                text: "Лёгкая — случайный ход · Средняя — набор правил · Сложная — Minimax"
                color: window.muted
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
            }
            Item { Layout.preferredHeight: 12 }
        }
    }
}