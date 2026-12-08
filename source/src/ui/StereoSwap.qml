import QtQuick 2.3
import "qrc:/components"
import "qrc:/parts"
import "qrc:/"

SettingItemCheckbox {
    id: row
    property var settingsScreen: null
    property string preferenceUrl: "file:///data/sony-peq/runtime/stereo-swap.txt"
    property bool ready: false
    property bool saving: false
    property bool swapEnabled: false
    property string error: ""
    property int generation: 0
    property var request: null
    title: "Stereo Channel Swap"
    description: error.length ? error : "Swap left and right PCM channels"
    checked: swapEnabled
    enabled: ready && !saving && settingsScreen && !settingsScreen.is_usb_audio_connect
    checkboxHideWhenDisabled: false
    onClicked: save(!swapEnabled)
    onEdgeReleased: if (settingsScreen) settingsScreen.onReleased()
    onEdgeCanceled: if (settingsScreen) settingsScreen.onReleased()
    onPressedYPosition: if (settingsScreen) settingsScreen.pressedYPosition(posY)
    onMovedYPosition: if (settingsScreen) settingsScreen.movingYPosition(posY)

    function read(done) {
        var xhr = new XMLHttpRequest()
        request = xhr
        xhr.onreadystatechange = function() {
            if (xhr.readyState === XMLHttpRequest.DONE) done(xhr.responseText)
        }
        xhr.open("GET", preferenceUrl + "?r=" + Date.now())
        xhr.send()
    }
    function load() {
        if (saving) return
        var serial = ++generation
        timeout.restart()
        read(function(value) {
            if (serial !== row.generation) return
            timeout.stop()
            row.swapEnabled = value === "1\n"
            row.error = value === "0\n" || value === "1\n" ? "" : "Setting unavailable. Tap to save again."
            row.ready = true
        })
    }
    function save(value) {
        if (!ready || saving || (settingsScreen && settingsScreen.is_usb_audio_connect)) return
        saving = true
        error = ""
        var serial = ++generation
        var body = value ? "1\n" : "0\n"
        var xhr = new XMLHttpRequest()
        request = xhr
        timeout.restart()
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE || serial !== row.generation) return
            row.read(function(actual) {
                if (serial !== row.generation) return
                timeout.stop()
                row.saving = false
                if (actual === body) row.swapEnabled = value
                else row.error = "Could not save channel swap. Try again."
            })
        }
        xhr.open("PUT", preferenceUrl)
        xhr.send(body)
    }
    Timer {
        id: timeout
        interval: 3000
        onTriggered: {
            row.generation++
            row.saving = false
            row.ready = true
            if (row.request) row.request.abort()
            row.error = "Channel swap setting timed out. Try again."
        }
    }
    onVisibleChanged: if (visible && ready && !saving) load()
    Component.onCompleted: load()
    Component.onDestruction: {
        generation++
        if (request) request.abort()
    }
}
