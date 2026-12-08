import QtQuick 2.3
import "file:///data/sony-peq/runtime/AlbumYearCache.js" as Years
Item {
    function lookup(artist, albumId) {
        return Years.year(artist,2164260864+Number(albumId))
    }
    function metadataYear(artist,album) {
        return typeof Years.metadataYear==="function"?Years.metadataYear(artist,album):""
    }
}
