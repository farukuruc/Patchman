.pragma library
function parseTime(value) {
    var p=String(value).split(":"), seconds=0
    if(p.length<2 || p.length>3)return -1
    for(var i=0;i<p.length;i++) {
        if(!/^\d+$/.test(p[i]))return -1
        var n=Number(p[i]); if(!isFinite(n) || (i>0 && n>=60))return -1
        seconds=seconds*60+n
    }
    return seconds
}
function formatTime(n) {
    function pad(v){return v<10?"0"+v:String(v)}
    return n>=3600?Math.floor(n/3600)+":"+pad(Math.floor(n/60)%60)+":"+pad(n%60):Math.floor(n/60)+":"+pad(n%60)
}
function counter(clock) {
    if(!clock)return ""
    var n=Number(clock.currentry_playtrack_num), total=Number(clock.total_playtrack_num)
    return isFinite(n)&&isFinite(total)&&Math.floor(n)===n&&Math.floor(total)===total&&n>=1&&n<=total?n+"/"+total:""
}
function chooseClock(state) {
    if(!state)return null
    var candidates=state.clocks||[]
    if(state.clock)candidates=candidates.concat([state.clock])
    for(var i=0;i<candidates.length;i++) {
        var c=candidates[i]
        if(!counter(c))continue
        var elapsed=Number(c.currently_playing_time)
        if(isFinite(elapsed)&&elapsed>=0)return c
    }
    return null
}
function remaining(clock,durations,suffix) {
    if(!counter(clock) || Number(clock.total_playtrack_num)!==durations.length)return "--:--"
    var i=Number(clock.currentry_playtrack_num)-1, elapsed=Number(clock.currently_playing_time)
    if(!isFinite(elapsed)||elapsed<0||elapsed>(durations[i]+2)*1000||durations[i]<0||!isFinite(suffix[i]))return "--:--"
    return formatTime(Math.max(0,suffix[i]-Math.min(durations[i],Math.floor(elapsed/1000))))
}
