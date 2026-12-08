import QtQuick 2.3
// Restore the original Wampy band motion ONLY inside the central tape window.
// Never copy its rectangular surround over the new cassette material.
Item {
    id:window
    x:309; y:171; width:178; height:92
    clip:true
    property int frame:0
    Image {
        objectName:"cassetteTapeAtlas"
        source:"assets/reels.png"
        width:2144; height:1860
        x:-((window.frame%4)*268+2)*2-175
        y:-(Math.floor(window.frame/4)*62+2)*2-11
        asynchronous:false
        smooth:true
    }
}
