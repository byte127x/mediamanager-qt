import QtQuick

Item {
    id: groupRoot
    property Item selected: null
    property var selectedValue: null
    property var allItems: []

    function updateSelected() {

        for (var i = 0; i < allItems.length; i++)
        {
            let item = allItems[i]

            if (item === groupRoot.selected) {
                item.state = "Selected"
                selectedValue = item.selectedValue
            } else {
                item.state = "Default"
            }
        }
    }
}
