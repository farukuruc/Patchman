import QtQuick 2.3
import QtQml.Models 2.1
import "CassetteLogic.js" as Logic
import "file:///system/vendor/sony-peq/ui/QueueCache.js" as QueueCache
import "file:///system/vendor/sony-peq/ui/GoToLogic_v11.js" as Identity
Item {
    id: info
    objectName: "cassetteLiveInfo"
    property var snapshot: null
    property var metadataSource: null
    property bool active: false
    property string runtimeUrl: "file:///data/sony-peq/runtime/"
    property string year: ""
    property string counter: ""
    property string modRemaining: "--:--"
    property var sampleModel: null
    property var liveState: snapshot ? snapshot() : null
    property var clock: null
    property var modShuffle: null
    property bool modReady: false
    property bool modStopped: false
    property int modCursor: 0
    property int modMissing: 0
    property int modPass: 0
    property var modDurations: []
    property var modSuffix: []
    property string trackKey: ""
    property string currentIdentity: {
        var p=metadataSource, m=p&&p.meta_data?p.meta_data:({})
        return JSON.stringify([p?p.entry_id:null,m.play_title,m.artist_name,m.album_name])
    }
    property string requestId: ""
    property var original: null
    property var resolved: null
    property var pending: null
    property int attempts: 0
    property real started: 0
    property bool queryIssued: false
    onCurrentIdentityChanged: {
        year="";resolved=null;requestId="";trackKey="";queryIssued=false;modRemaining="--:--"
        abortRequest()
        warm.restart()
    }
    onLiveStateChanged: { if(!queryIssued)warm.restart() }
    onMetadataSourceChanged:warm.restart()
    Timer { id:warm;interval:0;onTriggered:info.prepareMetadata() }
    DelegateModel { id: rows; model:info.sampleModel; delegate:Item{} }
    Loader { id: years; source:"YearLookup.qml"; onLoaded:info.updateYear() }
    function updateYear() {
        year=""
        if(years.status!==Loader.Ready)return
        try {
            if(resolved)year=years.item.lookup(resolved.albumArtist,resolved.albumId)
            if(!year && metadataSource && metadataSource.meta_data) {
                var m=metadataSource.meta_data
                year=years.item.metadataYear(m.artist_name||"",m.album_name||"")
            }
        }catch(e){}
    }
    function resetQueue() {
        modReady=false; modStopped=false; modCursor=0; modMissing=0; modPass=0
        modDurations=[]; modSuffix=[]; modRemaining="--:--"
    }
    function modParseTime(value){return Logic.parseTime(value)}
    function modUpdateRemaining(){modRemaining=modReady?Logic.remaining(clock,modDurations,modSuffix):"--:--"}
    function readClock(state) {
        var c=Logic.chooseClock(state)
        // Copy primitives on every sample. Sony's map can change without
        // notifying a QML binding, so a cached QVariant/JS object is unsafe.
        clock=c?{total_playtrack_num:Number(c.total_playtrack_num),currentry_playtrack_num:Number(c.currentry_playtrack_num),currently_playing_time:Number(c.currently_playing_time),is_shuffle:c.is_shuffle}:null
        counter=Logic.counter(clock)
    }
    function liveIdentity() {
        var p=metadataSource, m=p&&p.meta_data?p.meta_data:({})
        return JSON.stringify([p?p.entry_id:null,m.play_title,m.artist_name,m.album_name])
    }
    function abortRequest() {
        if(pending){pending.onreadystatechange=null;pending.abort();pending=null}
    }
    function acceptMetadata(data) {
        if(!original || !data || data.requestId!==requestId)return
        if(!Identity.validTarget(data,original))return
        var live=metadataSource
        if(!live || Number(live.entry_id)!==original.entry_id || !live.meta_data)return
        if(live.meta_data.play_title!==original.meta_data.play_title || live.meta_data.album_name!==original.meta_data.album_name || live.meta_data.artist_name!==original.meta_data.artist_name)return
        resolved=data;requestId="";updateYear()
    }
    function requestYear(source) {
        year="";resolved=null;requestId="";abortRequest();attempts=0
        if(!source || !source.meta_data || !source.entry_id)return
        var m=source.meta_data
        original={entry_id:Number(source.entry_id),meta_data:{play_title:m.play_title,album_name:m.album_name,artist_name:m.artist_name}}
        requestId="cassette-"+Date.now()+"-"+original.entry_id; started=Date.now()
        var q=new XMLHttpRequest();pending=q
        q.onreadystatechange=function(){if(q.readyState===XMLHttpRequest.DONE)pending=null}
        q.open("PUT",runtimeUrl+"goto-target-command");q.send(requestId+"\n"+original.entry_id)
    }
    function pollYear() {
        if(!requestId || pending)return
        if(Date.now()-started>6500 || attempts++>=26){requestId="";return}
        var q=new XMLHttpRequest();pending=q
        q.onreadystatechange=function(){
            if(q.readyState!==XMLHttpRequest.DONE)return
            pending=null
            try{acceptMetadata(JSON.parse(q.responseText))}catch(e){}
        }
        q.open("GET",runtimeUrl+"goto-target.json?r="+Date.now());q.send()
    }
    function prepareMetadata() {
        if(!snapshot)return
        try {
            var s=snapshot();if(!s)return
            readClock(s)
            if(!metadataSource || !metadataSource.meta_data)return
            var key=liveIdentity()
            if(key!==trackKey){trackKey=key;year="";resolved=null;requestId="";queryIssued=false;abortRequest()}
            updateYear()
            if(year)return
            if(!metadataSource.entry_id)return
            if(!queryIssued && !s.gotoBusy){queryIssued=true;requestYear(metadataSource)}
        }catch(e){}
    }
    function refresh() {
        if(!active || !snapshot)return
        try {
            var s=snapshot();if(!s)return
            readClock(s)
            prepareMetadata()
            var model=s.queue&&s.queue.list?s.queue.list:null
            if(model!==sampleModel){sampleModel=model;resetQueue()}
            if(clock && typeof clock.is_shuffle==="boolean") {
                if(modShuffle!==null && modShuffle!==clock.is_shuffle)resetQueue()
                modShuffle=clock.is_shuffle
            }
            modUpdateRemaining()
        }catch(e){clock=null;counter="";modRemaining="--:--"}
    }
    onActiveChanged: {
        if(active)refresh()
        else {sampleModel=null;modShuffle=null;resetQueue()}
    }
    onSampleModelChanged:resetQueue()
    Timer { interval:250;repeat:true;running:info.active;onTriggered:info.refresh() }
    Timer { interval:1000;repeat:true;running:!info.active && !!info.snapshot;onTriggered:info.prepareMetadata() }
    // Bounded, track-change-only metadata preparation. Queue scans stay hidden/off.
    Timer { interval:250;repeat:true;running:info.requestId!=="";onTriggered:info.pollYear() }
    Timer { interval:100;repeat:true;running:info.active&&!info.modReady&&!info.modStopped&&rows.count>0;onTriggered:QueueCache.step(info,rows) }
    Connections {
        target:info.sampleModel;ignoreUnknownSignals:true
        onModelReset:info.resetQueue()
        onRowsInserted:info.resetQueue()
        onRowsRemoved:info.resetQueue()
        onLayoutChanged:info.resetQueue()
        onDataChanged:{if(info.modStopped){info.modStopped=false;info.modPass=0}if(info.modReady)info.modUpdateRemaining()}
    }
    Component.onDestruction:abortRequest()
}
