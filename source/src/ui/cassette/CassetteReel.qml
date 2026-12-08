import QtQuick 2.3
// Only the circular spool rotates; surrounding cassette material stays intact.
Canvas {
    id:spool
    width:98; height:98
    property real centerX:238.5
    property real centerY:218.5
    property url artwork:Qt.resolvedUrl("assets/tape.png")
    x:centerX-width/2; y:centerY-height/2
    antialiasing:true
    transformOrigin:Item.Center
    Component.onCompleted:loadImage(artwork)
    onImageLoaded:requestPaint()
    onPaint: {
        var c=getContext("2d")
        c.clearRect(0,0,width,height)
        if(!isImageLoaded(artwork))return
        c.save(); c.beginPath(); c.arc(width/2,height/2,width/2-0.5,0,Math.PI*2); c.clip()
        c.drawImage(artwork,centerX-width/2,centerY-height/2,width,height,0,0,width,height)
        c.restore()
    }
}
