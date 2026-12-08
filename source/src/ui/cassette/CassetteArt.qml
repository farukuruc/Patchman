import QtQuick 2.3
Item {
    width:800; height:480
    property color gold:"#cc9c4a"
    property string fontFamily:""
    // One complete background; no stretched texture-cover rectangles.
    Image { anchors.fill:parent; source:"assets/tape.png"; smooth:true }
}
