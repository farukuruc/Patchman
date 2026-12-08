# Patchman v2.0 — 2026-12-03

## What is new in v2.0

**Compared with v1.5.1, v2.0 includes all of the following. You do not need the versions in between.**

- **Modern METALLIC cassette:** replaces the purple UCX design. The label layout is cleaner, with matching gold details and a Walkman symbol. Old tape labels such as INDEX, A/B, noise reduction, tape type and 46-minute markings are removed. There is no CD symbol.
- **More information on the cassette:** song and artist on the white label; album and tagged year below it; current track/queue count and remaining queue time on the right. Long album names are shortened with `...`. Missing information is left out rather than guessed.
- **Cassette movement and updates:** the reels and the tape window move together during playback. Metadata and the remaining-time display update during playback and track changes. The cassette also gets current playback information when HOLD is used from another screen. Animation stops while the display is off.
- **Playlist Play and total time:** the playlist track page gets an album-style Play button and a total-duration row. Play starts from the first track. Empty playlists cannot start, and the added controls are hidden in Sony's edit mode. Total time may show `--:--` while information loads.
- **Go to from playlist playback:** Go to Album and Album Artist can resolve tracks played from a playlist. The track must match the library metadata. An ambiguous match stops instead of opening a guessed album.
- **Cassette year lookup for playlist playback:** the year can be found from exact artist and album metadata when a playlist entry does not provide a usable library track ID. Missing or conflicting years stay blank. Restart after library changes is still needed.
- **Stereo Channel Swap:** a saved On/Off checkbox below Parametric EQ in Sound Settings. On exchanges left and right on supported PCM routes. It works independently of PEQ and does not need a restart for each switch. DSD/DoP is not swapped.
- **Classic / Precise PEQ:** choose the existing Classic calculation or FluidEQ-based, analog-matched Precise in the Parametric EQ page. The choice is saved and the active profile is recalculated. Changing the mode does not turn PEQ on if it is off.
- **PEQ mode in Audio Path:** Parametric EQ shows the saved mode next to its state, such as `ON (configured) / Precise` or `OFF / Classic`.
- **Stereo Swap in Audio Path:** shows `ON (configured)`, `OFF` or `Unknown`, using the same saved switch. This is configuration information, not a measurement of the final output.
- **Version label:** Unit Information shows **Patchman v2.0**.

**Known issue:** Add to Playlist can freeze the player. The playlist additions above do not mean this issue is fixed.

### Features already present in v1.5.1

These are kept, not new v2.0 changes:

- PEQ profiles, album Play/total time and Play Queue Remaining time.
- Album-year sorting choices, optional internal artist photos and Go to.
- The compact shared top bar, Sony-reported battery percentage and half-ring indicator.
- The top-bar volume shortcut, even though the old volume marks are hidden.
- The two-row song/artist layout, smaller visible full/mini playback controls and new shuffle/repeat/Go to icons.
- Sony's original long-title scrolling. The experimental continuous loop is not restored.

### Installer changes

The same complete Install package handles first installations and supported updates. It checks file identities, package checksums and free space. It uses internal contents storage for the large archive and keeps the small runtime partition for runtime data when space allows.

An identical installed file is not copied again, but its expected owner and permissions are still enforced. User music, profiles, photos and saved preferences are kept. An already verified **identical audio build** keeps its confirmation. An update from v1.5.1 changes the audio binary and must pass its own first-playback check.


The known Add to Playlist freeze remains unresolved.
