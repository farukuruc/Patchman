# Patchman v2.0

**Small, useful features for the Sony NW-A55 with Walkman One 3.02.**

Patchman adds album information, Parametric EQ, an optional cassette screen,
Audio Path information, quick links to the current album and album artist,
album years, sorting choices, optional artist photos and a cleaner player screen.
It keeps Sony's familiar interface.

> **Known issue: Add to Playlist can freeze the player.** It may happen with one track or a whole album, sometimes after several successful additions. The player may restart. This issue is **not fixed in v2.0**. Avoid this action if you need uninterrupted use. Normal playlist playback is a different operation. See [Known issue: Add to Playlist](#known-issue-add-to-playlist).

**Classic / Precise PEQ is included in this v2.0 package. Classic is the default; a saved choice is preserved.**

**One complete package, two installation paths:**

- **Working Patchman v1.1, v1.5, v1.5.1, v1.6 or a supported v2 preview:** install v2.0 directly with **Install**. Do not remove v1.1, return to stock or reset the player just for this update.
- **First Patchman installation, or an old/unknown firmware setup:** complete the clean preparation: **stock Sony firmware > fresh official Walkman One 3.02 > Patchman v2.0**. Follow the clean steps even if an old installation already says Walkman One 3.02.

Patchman does not install Walkman One. This is a full package, not a small update that needs an older Patchman ZIP.

**Go to requires Playback Settings > Artist List Display > Album Artist.**
The Artist setting is not supported by this feature.

## Contents

- [What is new in v2.0](#what-is-new-in-v20)
- [Requirements](#requirements)
- [Features](#features)
- [Installation](#installation)
- [Check your installation](#check-your-installation)
- [Album Play and total time](#album-play-and-total-time)
- [Playlist Play and total time](#playlist-play-and-total-time)
- [Player screen and battery](#player-screen-and-battery)
- [Sorting Options](#sorting-options)
- [Album years and scrolling](#album-years-and-scrolling)
- [Artist photos](#artist-photos)
- [Queue Remaining time](#queue-remaining-time)
- [Parametric EQ](#parametric-eq)
- [Classic and Precise PEQ](#classic-and-precise-peq)
- [Stereo Channel Swap](#stereo-channel-swap)
- [Cassette Screen](#cassette-screen)
- [Audio Path](#audio-path)
- [Go to Album and Album Artist](#go-to-album-and-album-artist)
- [Update or remove Patchman](#update-or-remove-patchman)
- [Known issue: Add to Playlist](#known-issue-add-to-playlist)
- [Required clean setup](#required-clean-setup)
- [If Walkman One is not accepted](#if-your-walkman-one-installation-is-not-accepted)
- [Problems and solutions](#problems-and-solutions)
- [Testing and limits](#testing-and-limits)
- [Questions](#questions)
- [Credits](#credits)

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

## Requirements

| Item | Requirement |
| --- | --- |
| Player | Sony NW-A55 |
| Firmware | Supported Walkman One 3.02; working supported Patchman installations can update directly |
| Computer | Windows, to run the included installer |
| Connection | A USB cable that supports data transfer |
| Storage | Free space on the player's internal storage |
| Go to setting | Artist List Display set to Album Artist |
| First PEQ test | Wired headphones and a normal PCM/FLAC music file |

Charge the player before installation. Keep a copy of your music and your
current working firmware package before changing the system.

You do not need to choose the WM1Z sound signature. Patchman keeps your existing
Walkman One sound signature and Plus mode choices.

Other models and firmware versions have not been verified. Do not assume the
package works on another Walkman because it looks similar.

Patchman changes the player software. It is not an official Sony update.

## Features

| Feature | What it does |
| --- | --- |
| Album and playlist total time | Shows the total length on the open track page when durations are available |
| Play button | Starts the open album or playlist from its first track |
| Album years and order | Shows tagged years; offers newest, oldest, A–Z and Z–A inside an artist |
| Artist photos | Uses optional JPG/PNG files from internal ARTIST-PHOTOS |
| Queue Remaining | Shows the time left in the current playback list |
| Parametric EQ | Loads headphone EQ profiles from `.txt` files, with saved Classic / Precise choice |
| Cassette Screen | Shows the custom METALLIC cassette, track metadata, queue count and remaining time during HOLD |
| Audio Path | Shows format, Direct Source, PEQ, Stereo Channel Swap and connection information |
| Stereo Channel Swap | Exchanges left and right PCM channels with a saved On/Off switch |
| Go to | Opens the current album or album artist from Now Playing |
| Help label | Shows Audio Path instead of Bookmark List in View Help |
| Version label | Shows Patchman v2.0 in Unit Information |

Bookmark List is replaced by Audio Path. Bookmark actions are removed from the
affected menus. **Add to Playlist** remains visible, but it has the unresolved freeze issue described above.

On Standard Now Playing, **Change Playback Screen** is replaced by **Go to**.
That menu no longer offers the spectrum analyzer or level meters.

## Installation

### Choose the correct path

| Your player now | What to do |
| --- | --- |
| Supported Patchman v1.1 / v1.5 / v1.5.1 / v1.6 works normally | Follow **Update from working Patchman** below. Use Install directly. |
| A supported working Patchman release or project preview | Use the same direct Install steps. |
| No Patchman, only stock firmware or an older/unknown Walkman One setup | Follow **Required clean setup**, then install the patch. |
| Unsupported player version or unknown modified files | Keep the log and follow the clean setup. Do not bypass checks. |

### Update from working Patchman

1. Back up `PEQ`, `ARTIST-PHOTOS`, `CFW` and any other important files to your PC. Keep your previous working ZIP too.
2. Download this v2.0 `Patchman_NW-A55_v2.0.zip` and extract the **whole ZIP to a new folder**. Do not mix its files with an older release or a test package.
3. Keep the microSD card inserted if it contains your library. Connect the player by USB.
4. Run **Install/FirmwareUpdateTool.exe** from the v2.0 folder and follow the instructions.
5. Wait until the update is complete. Disconnect USB, fully turn the player off, and start it again without USB.
6. Open Unit Information and check **Patchman v2.0**. Play wired PCM/FLAC audio for at least 30 seconds before the next full restart if you came from v1.5.1, the earlier v2 without Precise, or another older audio build. Then check playback, PEQ, Stereo Channel Swap and Audio Path.

**Do not run Remove first. No stock return, Walkman One reinstall or factory reset is needed for a supported direct update.**

The installer keeps music, PEQ profile files, the selected PEQ profile/on-off choice, artist photos and supported preferences. It keeps a successful playback check only when the installed audio build is identical. An update from v1.5.1 needs a new check because v2.0 adds Stereo Channel Swap and new profile compilation. The earlier v2 without Precise also needs a new check. If you already confirmed the working Precise package, this release keeps the same audio identity and does not ask for a new check. A missing sorting preference starts at Newest first.

If the installer rejects unknown files, save the error and log. Use the clean route below instead of forcing installation.

### Required clean setup

**Use this section for a first Patchman installation or an old/unknown setup. It is not required for the supported direct update path above. Return fully to stock Sony firmware, then install a fresh official Walkman One 3.02. An old setup already showing 3.02 still needs this preparation.**

Follow this order:

**Remove active Patchman, if present > matching StockRevert > official Sony NW-A55 firmware > fresh official Walkman One A50 installation > Patchman.**

A settings reset alone is not a return to stock firmware. StockRevert alone is not the whole return process: complete the official Sony update too, following the StockRevert instructions. Factory reset is a separate, optional step that erases internal user data.

1. Back up your music and important files to the PC. Also copy `CFW`, `PEQ` and `ARTIST-PHOTOS`, if present. A firmware backup tool may not include all music or the whole internal storage.
2. Turn the player off and remove the microSD card. Keep it out during the optional reset, stock return and Walkman One installation. Put it back before installing Patchman, as described in step 9.
3. If Patchman is already installed, remove it with the matching Patchman **Remove** package first. If the installation was only rejected by the version check and you have no active Patchman installation, skip this step.
4. Copy the **StockRevert** package for your current **Walkman One A50** firmware to the PC. It is normally in `CFW/StockRevert` on internal storage. Follow the instructions included with that package. Do not use a StockRevert package for a different model or firmware.
5. Complete the stock return by applying the official Sony firmware update for your **NW-A55**, as described in the StockRevert instructions. StockRevert and the Sony update are separate parts of the return process. See the [MrWalkman stock-return guide](https://www.mrwalkman.com/p/faq.html).
6. **Optional, for a full reset of user settings and internal storage:** on the stock player, open **Settings > Device Settings (under Basic Settings) > Reset/Format > Restore to Factory Configuration**. This erases transferred files from internal storage and starts the initial setup again. Use it only after checking your backup. Do not format the player from Windows. This reset does not by itself prove that every hidden mod file has been removed. See the [Sony NW-A55 reset guide](https://helpguide.sony.net/dmp/nwa50/v1/en/contents/TP0002342881.html).
7. Download **Walkman One for the NW-A50 series** again from the [official MrWalkman page](https://www.mrwalkman.com/p/walkman-one-a50series.html). Extract the whole archive and follow its installation instructions, including any required tuning steps. Do not use a package for the WM1A/Z, ZX300 or another Walkman series.
8. Confirm that Walkman One starts normally and appears in **Unit Information**. For this first test, do not copy your old `CFW/settings.txt` or other old mod files back yet. A specific sound signature such as Neutral or WM1Z is not a confirmed fix for the file mismatch.
9. Before installing Patchman, put the microSD card back if your music is on it. Let Sony finish its library update. Install Patchman using the steps below. On the first cable-free start, play wired PCM/FLAC audio before another restart. After testing, restore your profiles and photos, then reapply your personal settings as needed.

Do not install Patchman directly over an old or unknown Walkman One setup. Complete the preparation above first. The installer checks known files, but this check cannot prove that you followed every preparation step.

### Before you start

1. Confirm that the player is an **NW-A55**.
2. For a first installation, complete **Required clean setup** above. Existing supported users should follow **Update from working Patchman** instead.
3. Download `Patchman_NW-A55_v2.0.zip`.
4. Extract the **whole ZIP** to a new folder on your computer.

Keep every file and folder together. Do not run the installer from inside the
ZIP. Do not copy only the `.exe` file to another location.

The extracted package contains:

```text
Patchman_NW-A55/
  Install/
    FirmwareUpdateTool.exe
    Data/
  Remove/
    FirmwareUpdateTool.exe
    Data/
    FirmwareUpdateTool.exe
    Data/
  README.md
  CHANGELOG.md
  THIRD_PARTY_NOTICES.md
  Source/Precise/
  SHA256SUMS.txt
  manifest.json
```

The Data folders contain files needed by the installers.

### Install the patch

1. Connect the Walkman to the computer by USB.
2. Open the extracted **Install** folder.
3. Run `FirmwareUpdateTool.exe`.
4. Read the message and follow the installer instructions.
5. Wait for installation to finish. Do not disconnect the cable while the
   installer is still working.
6. Optional: copy artist photos into **ARTIST-PHOTOS on internal storage**,
   as explained below, while USB is still connected.
7. When installation is complete, disconnect USB.
8. Fully turn the Walkman off, then turn it on **without USB connected**.

Turning the screen off and on is not a full restart.

When the player starts with USB connected, the original Sony interface may
appear. This is expected. Check Patchman after a start without USB.

### First playback check

Follow these steps on a first installation, when updating from v1.5.1 or the earlier v2 without Precise, or whenever the installer says **Audio check required**:

1. Start the player without USB.
2. Connect wired headphones.
3. Play a normal PCM/FLAC track for at least **30 seconds** and confirm that sound plays. PEQ and Stereo Channel Swap can stay off for this check.
4. Do this **before the next full restart**. It completes the first playback
   check.

USB-connected boots defer the first playback check. On the first start without
USB, play wired PCM/FLAC audio before restarting again. The check looks for successful audio output; 30 seconds is a simple recommended test period, not an exact timer built into the patch.

An update keeps an existing successful PEQ playback check when the audio
components match. You do not need to repeat this first-install process for
every profile change.

On a first installation, PEQ and Cassette Screen start **off**. Enable them in
Settings if you want to use them. Supported updates keep existing preferences.

## Check your installation

After starting without USB, check these items:

- Open an album: total time and a **Play** button should appear.
- Open Play Queue: **Remaining** should appear when the required information
  is ready.
- Open Sound Settings: **Parametric EQ** and **Stereo Channel Swap** should be available. Check the saved swap state on **Audio Path** too.
- Open Basic Settings: **Sorting Options** and **Cassette Screen** should be available near Device Settings.
- Open the old Bookmark List page: it should now show **Audio Path**.
- Open View Help from Now Playing: its right-hand label should say **Audio Path**.
- Open Unit Information: it should show **Patchman v2.0**.
- Open an album artist: years should appear below album names. Newest first is the default; another saved order may be active. The All row is hidden in this list.
- Check the new top bar, original Sony long-title scrolling and mini-player controls.
- If you added an artist photo, check it in the Artist list. An artist without
  a photo should keep the original Sony album artwork.

Then select **Playback Settings > Artist List Display > Album Artist** and test
both Go to choices, as described below.

## Album Play and total time

Open an album's track list to see its total time and the **Play** button.
For example, open Artist, choose an album artist, then choose an album.

Tap **Play** to start the album from its first track. You can still tap an
individual track to start from that track.

The total time is calculated from track information. It may take a short time
to appear, especially when the player has not loaded the information yet.
It is not always available at the exact moment you open the page.

Album and artist names keep their original single-line layout. The album-year
label is shown separately below each album name. This release does not add disc
groups or a large album cover above the track list.

## Playlist Play and total time

Open a playlist to see its track list. **Play** starts from the first track. You can still tap any individual track. The total includes the tracks in that playlist; it may show `--:--` while durations load. An incomplete total is not shown as a finished value.

Sony's **Edit Song Order** mode keeps its normal Done header and ordering controls. The added Play/total row is hidden while editing. An empty playlist cannot start through Play.

Playing a playlist and **Add to Playlist** are different operations. The Add to Playlist action has the known freeze issue below. Adding tracks to a saved playlist does not promise that an already-playing queue will be rebuilt immediately.

## Player screen and battery

The top bar is shared across the player screens. Format information stays on the left. The right side shows playback state, wireless icons when Sony reports them, speaker/volume and battery. Bluetooth and NFC icons do not take space when they are hidden.

**The old strip of volume marks is removed, but the top-bar touch area still works. Tap the top bar to open Sony's volume control panel, including the area where the old strip was.** Removing the visible marks does not remove the volume shortcut. The small playback/seek status moved from below the format text into the right group. Play, pause, next/previous and fast-seek notifications use Sony's reported state.

On Standard Now Playing, only the **song title and artist** remain below the timeline. The separate album-name row is removed. Use Go to > Album to open the album. Long song titles use the original Sony scrolling on Now Playing and the mini-player, including the original pause and restart behavior. Short titles stay centered. The experimental continuous loop from v1.5 was removed in v1.5.1 and stays removed.

The three main playback buttons have smaller visible images in both layouts. Their touch areas and click/hold actions remain native. Shuffle is dim when off and white when on. Repeat keeps Off, One and All; One shows a small 1.

### What the battery number means

The percentage comes from the player's reported battery value. It is **not a new battery-health measurement** and does not prove the remaining listening time.

The number can rise or fall quickly when USB is connected or removed. For example, a charging value near 99 may return to a lower value after unplugging. Patchman does not replace this with a made-up smoother number.

The battery box and white fill are replaced by a half-circle beside the white percentage. The remaining level is white; the used part is dim. As the level falls, the upper part becomes dim first and the lower part stays white. The percentage always stays white. There is no animated fill. A lightning mark means charging. **FULL** appears only when the system reports full charge. Battery Care does not force the number to 90 or 100. Sony's charge control, hardware charging LED and native low-battery warnings are not changed.

## Sorting Options

Open **Settings > Basic Settings > Sorting Options**, near Device Settings.

Choose:

| Choice | Album order |
| --- | --- |
| Newest first | Higher tagged years first; default |
| Oldest first | Lower tagged years first |
| A–Z | Sony's original alphabetical order |
| Z–A | Reverse of Sony's alphabetical order |

The choice applies to **albums inside an Artist / Album Artist**, including singles and EPs that Sony lists there as albums. It does not reorder the artist-name list, an album's tracks, Play Queue or every other library page.

Wait for the saved message, then open or reopen an artist to use the order. Back returns to the previous settings page. The choice is kept after restarting.

## Album years and scrolling

In an album artist's album list, the year appears under each album name. Albums
use your Sorting Options choice; newest first is the default. The All row is hidden in this list. Other
library views, such as Recently Added, keep their original behavior.

The year comes from the release-year metadata in Sony's database. It is not an
online lookup of the original release date. A remaster can therefore show the
year written in its tags. Albums with unknown or conflicting valid years show
no year and go last in the year-based orders. Albums with the same year keep their original Sony order.
Albums with the same title under different album artists are matched separately.

The result is ordered in the native media client before the album screen model
is created. There is no added Loading page or visible A–Z list followed by a
reorder. If the native layout check fails, Sony's original order is kept.
Year-based sorting also needs a valid metadata snapshot; without it, the
original order is kept. A–Z and Z–A do not need album-year metadata.

The year snapshot is prepared once before the modified player starts. After
adding music or changing tags, let Sony finish updating the music library, then
fully turn the player off and on without USB. This refreshes the years and
artist-photo matches together. The snapshot supports up to 8,192 album-artist /
album pairs and has a bounded size.

Long album lists use a consistently thin position indicator. Swipe the list to
scroll; the indicator itself is not a draggable handle. It stays visible while
this page is open and the list is long enough to scroll. This page also stops
at its top and bottom boundaries to avoid a large blank overscroll area. Other
pages keep Sony's original scrollbar and scrolling settings.

## Artist photos

Artist photos are optional. Put them in **ARTIST-PHOTOS on the Walkman's internal
storage**, not on the SD card. The installer creates the folder if needed.

```text
WALKMAN internal storage/
  ARTIST-PHOTOS/
    Queen.jpg
    Pink Floyd.png
```

On Windows this may be `D:\ARTIST-PHOTOS\Queen.jpg`. The drive letter can be
different on another computer. The folder is directly at the top of the internal
drive. Do not put it inside MUSIC, and do not create a subfolder per artist.

The photo filename must match the **Album Artist** metadata. For Album Artist
`Pink Floyd`, use `Pink Floyd.jpg` or `Pink Floyd.png`. The extension can be JPG
or PNG. If both exist, JPG has priority. `Pink Floyd Live.jpg` does not match
`Pink Floyd`. Use the same spelling, spaces and accents as the tag.

Use a square image, for example 500×500, 600×600 or 640×640. The image is requested
at the existing 84×84 display size and cropped to fit the square. Keep a face near
the center. Empty files and files larger than 8 MiB are ignored.

For a name with a Windows-forbidden character, use its percent code in the
filename. For example, Album Artist `AC/DC` uses `AC%2FDC.jpg`. A literal `%`
becomes `%25`. Ordinary spaces and letters do not need escaping.

After adding, changing or deleting photos, disconnect USB and fully turn the
player off and on. Photo matches are prepared at startup; this release does not
have a photo Refresh button. You can add many photos and restart once.

For a new artist, add the music to your usual music storage and put the photo
in internal ARTIST-PHOTOS. Wait for Sony's music-library update to finish, then
fully restart without USB. The music can be on SD; the artist photo stays in
internal storage.

When a matching artist photo is loading, its square stays empty until the photo
is ready. The representative album cover is not shown first.

If no photo matches, the original Sony album artwork stays. If a selected photo
is broken or cannot load, that artwork also stays. No setup is required for
artists without photos. Year sorting does not change which representative album
cover Sony uses for this fallback. This feature never edits your photo files.

## Queue Remaining time

The Play Queue page shows **Remaining** beside its title.

It uses the current playback position and available track lengths to calculate
the time left. It includes the part of the current track that has not played yet.

The queue fix covers long lists, including the 50-track and 58-track cases used
during testing. The value may need a short time to appear while information loads.

If the player cannot provide enough information for a correct value, the display
may be blank or show a placeholder. A repeat setting can also mean that playback
has no final end. Do not treat the number as a promise that the player will stop
at that time.

## Parametric EQ

Parametric EQ, or **PEQ**, changes the sound using a profile with frequency,
gain and filter settings. You can use different profiles for different headphones.
It is not limited to the included Truthear Gate profile.

Open **Settings > Sound > Parametric EQ**.

### Add a new profile

1. Get a profile in the supported **Equalizer APO `.txt` format**.
2. Connect the Walkman to your computer by USB.
3. Open the player's **internal storage**.
4. Copy the profile into the **PEQ** folder. Create this folder if it is missing.
5. Put profile files directly in that folder, not in subfolders.
6. Disconnect USB and return to the patched interface. If you started with USB
   connected, fully restart without USB.
7. Open **Sound > Parametric EQ**.
8. Tap **Refresh**.
9. Tap the profile name to load it. Selecting a profile also enables PEQ.

Example folder:

```text
Internal storage/
  PEQ/
    Truthear Gate PEQ.txt
    My Other Headphones.txt
    active.txt
```

`active.txt` is the selection file used by Patchman. **Do not use that name for a
headphone profile.** You normally do not need to edit it yourself. The PEQ screen
manages the selection.

Use clear file names so that you can recognise your headphones in the list.
Check that Windows has not saved a file as `profile.txt.txt`.

### Turn PEQ on or off

- Tap **PEQ On** to switch processing off.
- Tap **PEQ Off** to enable the selected profile again.
- If no profile is selected, choose one from the list first.
- To change headphones, tap the other headphone's profile.

Manage profile files on your computer over USB. The player UI does not include
a profile Delete button.

The selected profile and PEQ on/off choice are saved across normal restarts.
If you edit a profile file on the computer, refresh the list and select that
profile again to load the changed settings.

### Supported filters

| Profile name | Filter type |
| --- | --- |
| PK | Peak filter |
| LS / LSC | Low shelf |
| HS / HSC | High shelf |

The profile can also include a **Preamp** value.

The included `Truthear Gate PEQ.txt` uses this format:

```text
Preamp: -2.0 dB
Filter 1: ON PK Fc 33 Hz Gain -4 dB Q 0.35
Filter 2: ON PK Fc 410 Hz Gain 1 dB Q 0.4
Filter 3: ON PK Fc 2000 Hz Gain 1.5 dB Q 1.5
Filter 4: ON PK Fc 4700 Hz Gain -3.5 dB Q 1.5
```

This is an example for a specific headphone profile, not a setting for every
headphone. A `.txt` file must still contain a supported profile. Changing another
file's extension does not convert it.

The included Gate file is not written over an existing file with the same name.

### Direct Source and PEQ

**Direct Source and Patchman PEQ can be used together.** This combination was
tested with wired headphones on the author's NW-A55.

Direct Source being on does not mean Patchman PEQ is off. Check the PEQ screen
for your selected profile and on/off setting.

Bluetooth audio and Bluetooth PEQ have **not** been tested. The author uses wired
headphones. The wired test does not prove that Bluetooth, USB audio, or every
playback mode works in the same way.

## Classic and Precise PEQ

Open **Sound Settings > Parametric EQ** and choose **Classic** or **Precise**. The first-install default is Classic. An existing saved choice stays selected during a supported update.

| Mode | How it works |
| --- | --- |
| Classic | Keeps the existing Patchman cookbook filter calculation, as used by Equalizer APO-style profiles |
| Precise | Uses the pinned FluidEQ analog-matched filter designs, with minimum phase and clean/constant Q |

Both modes read the same frequency, gain, Q and preamp values from your `.txt` file. The mode is a global PEQ choice, not a different setting for each profile. Selecting a mode recalculates the active profile. No full restart is needed for each change. If PEQ is off, it stays off. Loading a different profile and starting the player again use the saved mode. If a calculation fails, an error is shown and the old control file is kept.

Precise mainly changes some filter shapes near the high end of the frequency range. It does not mean that every profile becomes better or brighter. Profiles made for Classic can sound different in Precise.

The pinned FluidEQ version uses a matched shelf only near Q 0.707, with a tolerance of 0.02. Other shelf Q values use the Classic formula. For example, **HSC 4600 Hz / +4 dB / Q 1.000** stays Classic in both modes. High-frequency PK filters in the same profile can still change. Do not change Q simply to force a matched shelf.

Precise is the coefficient design from FluidEQ commit `eb18ca0107fa035d5d01ea9535601c5539e21617`, not the whole FluidEQ app. It adds no Windows engine, normalizer, DSP rack, linear-phase mode or character models. To compare with that FluidEQ design, use Precise, Minimum phase, Constant Q, Normal strength and no extra effects, with the same profile and sample rate. Matching the calculation does not prove identical physical output from different devices.

Coefficients are calculated when the profile or mode changes. The existing audio cascade processes them while music plays; no second EQ pass is added. Real-device battery use has not been measured.

## Stereo Channel Swap

Open **Settings > Sound Settings > Stereo Channel Swap**, below **Parametric EQ**.

| Setting | Result |
| --- | --- |
| Off | Normal left and right channels; first-install default |
| On | Left goes to the right ear, and right goes to the left ear |

The choice is saved. The audio layer checks it about every 250 ms during audio writes, so each switch needs no full restart. PEQ can be on or off. The swap does not change your EQ profile, filter values or volume setting.

It swaps whole PCM sample slots after the existing DSP work. Supported wired formats are S16_LE, S24_LE, S24_3LE and S32_LE. DSD/DoP, mono and unknown formats are not swapped. The setting is disabled during USB audio connection.

The wired switch was reported working on the author's NW-A55. Bluetooth uses the existing verified-format PCM path, but still needs separate device listening tests. Do not assume that the wired test verifies every output mode.

Use a trusted left/right channel test with wired headphones. Try Off, On and Off again. Audio Path reports the saved setting, not a live output measurement.

## Cassette Screen

Open **Basic Settings > Cassette Screen**, near **Sorting Options** and **Device Settings**. Turn it on to show the custom **METALLIC** cassette during HOLD. Turn it off to keep the normal Sony view.

The cassette has:

- Song and artist names, left-aligned on the two white label rows.
- Album and tagged year below them, separated by a middle dot: `Rebel Yell · 1983`.
- Current track and queue count on the right, for example `3/9`.
- Remaining queue time when the player provides enough information. This includes the unfinished part of the current track.
- Gold details and a Walkman symbol. The right-side CD symbol and old INDEX, A/B, noise-reduction, tape-type and 46-minute text are removed.

Long album names are shortened with `...`. The year comes from Sony's indexed metadata, not an internet lookup. Unknown or conflicting years stay blank. Playlist playback can use an exact artist/album metadata lookup when there is no usable native track ID. After adding music or changing tags, let Sony finish indexing, then fully restart without USB.

The reels and the middle tape-window movement share playback timing. They stop on pause, and animation stops while the display is off. The cassette returns when you wake the display with HOLD active. It reads current playback information even when HOLD was entered from a different player screen.

The current count describes the playback queue. In shuffle, repeat or a custom queue it does not necessarily describe the track's original position in its album. Missing durations or queue information can leave the remaining-time field blank. The cassette does not change your queue.

Sony's HOLD warning can still appear briefly when a locked button is pressed. A short wake-up delay is possible. This release has one cassette design, not Wampy's full interface or a theme selector.

## Audio Path

Audio Path replaces Bookmark List. You can still move between Play Queue,
Now Playing and Audio Path with the normal horizontal swipe.

It shows:

- Format information reported by Sony.
- Direct Source on/off state.
- PEQ configuration state and saved mode, for example **ON (configured) / Precise**, **ON (configured) / Classic** or **OFF / Precise**. An unreadable or invalid mode shows **Unknown**.
- Selected PEQ profile.
- The preamp value written in that profile.
- Stereo Channel Swap: **ON (configured)**, **OFF** or **Unknown**.
- Output connection information, when available.

**This is an information page.** It does not change your sound settings.
Use the Parametric EQ screen to load a profile or turn PEQ on/off.

Some values may show **Unknown** when the player does not provide the information.
The format text is not an independent check of the final audio output.
Likewise, **ON (configured)** shows the saved PEQ or channel-swap configuration. It is not a live
measurement proving that every audio sample is being processed.

## Go to Album and Album Artist

### Required setting

First open:

**Playback Settings > Artist List Display > Album Artist**

This is the setting under Playback Settings. It is **not** the old Change
Playback Screen option in the Now Playing menu.

The home icon may still be called **Artist**. That is fine if Artist List Display
is set to **Album Artist**. Keep the Artist library icon enabled.

### Use Go to

1. Play a track and open **Standard Now Playing**.
2. Tap the bottom-right options icon, which looks like a small bag.
3. Tap **Go to**.
4. Choose **Album** or **Album Artist**.

**Album** opens the current track's album track list.

**Album Artist** opens the albums belonging to that album artist.

A short **Opening library...** message can appear while the player opens the
correct page. It hides intermediate browsing screens. **Cancel** lets you stop
the move.

Go to does not select a new track or start the album. Your music and current
queue stay in place while you browse.

### Tags matter

The feature uses Sony's library information. Music files need correct track,
album and album-artist tags, and the player library must be up to date.

The track artist and album artist can be different. For example, a compilation
may use **Various Artists** as its album artist. In that case, Album Artist
opens **Various Artists**, not the individual performer.

The **Artist** display mode is not supported by Go to in v2.0. Do not switch to that mode
and expect the Album Artist shortcut to change its behaviour.

Go to is implemented for the **English Standard Now Playing menu**. Other
languages and playback screens are not verified. If track or library information
does not match, the feature stops instead of guessing a destination.

### Go to while playing a playlist

The same Album and Album Artist choices work with a track started from a playlist. Patchman looks for the matching title, track artist and album in Sony's library. It then uses that track's album and album-artist identities. Two artists can have albums with the same name, such as Greatest Hits; the album name alone is not used to choose the destination.

If the exact track cannot be found, or more than one match remains, Go to stops with an error rather than opening a guessed album. Keep **Artist List Display > Album Artist** enabled for playlist playback too.

## Update or remove Patchman

### Update an existing installation

For working v1.1, v1.5, v1.5.1, v1.6 or a supported v2 preview, use the direct Install steps in
[Update from working Patchman](#update-from-working-patchman). Do not remove Patchman first.

The same ZIP is also a complete first installer. No older Patchman package is
needed. New users follow [Required clean setup](#required-clean-setup) first.

Keep your previous ZIP as a backup. If installation is rejected, share the error
and install log. Do not bypass compatibility or space checks.

### Remove Patchman

1. Connect the player by USB.
2. Open the **Remove** folder from this v2.0 package.
3. Run `FirmwareUpdateTool.exe` and follow its instructions.
4. When finished, disconnect USB and fully turn the player off/on.

This removes active Patchman features and returns to the original **Walkman One
player interface**. It does **not** return to stock Sony firmware.

Music, PEQ profile files and the saved cassette preference are kept.
Use the combined package's remover, not an old remover for only one feature.


## Known issue: Add to Playlist

**Add to Playlist can freeze the player before the playlist selection screen opens.** It has happened with single tracks and whole albums, sometimes after one or more successful additions. The player may restart. The cause has not been confirmed.

This issue remained after restoring the original playlist track screen and after disabling the added playlist-duration scan. Those tests did not fix it. Restoring the playlist Play/total row in this release is not presented as a fix.

If you do not use playlists, avoid **Add to Playlist**. If you need playlists, keep a backup and prepare them on your computer instead of using the affected action. Existing playlist playback is separate; no equivalent freeze was reported for ordinary playback in these tests. That is not a guarantee for every library.

If it freezes, wait for the automatic restart. If it does not recover, follow Sony's NW-A55 restart procedure. Do not keep repeating the same failing action. Share the steps, version, connection and available logs. The temporary five-second process/kernel sampler from the investigation is not included in this release.

## If your Walkman One installation is not accepted

If `Patchman-install.log` says `ERROR: Unsupported Walkman One player version`, the installer has stopped before activating Patchman. The player file does not match the supported file. This message does not prove that your sound signature is the cause.

Check that you completed [Required clean setup](#required-clean-setup), using the official NW-A50 Walkman One package. One NW-A55 user reported that returning to stock and reinstalling the official Walkman One package resolved this error.

If the error remains after these steps, stop and share the latest install log, including the `player: expected=... actual=...` line and the exact Walkman One package name. Do not bypass the file check. Patchman does not install or repair Walkman One itself.

## Problems and solutions

| Problem | What to check |
| --- | --- |
| The installer says the program is damaged | Extract the full ZIP again. Keep the `.exe` and Data folder together. Download again if files are missing. |
| Installation finishes but the old interface appears | Disconnect USB and fully turn the player off/on. A USB-connected start uses the original interface. If you previously used diagnostics, remove `sony_album_test_off` from internal storage before the cable-free restart. |
| Go to cannot find the album artist | Select Album Artist in Artist List Display. Check file tags, library information and the Artist home icon. |
| Go to opens a compilation artist | Check the Album Artist tag. Various Artists may be the correct album artist. |
| A PEQ profile is missing | Put the `.txt` directly in internal storage's PEQ folder, then tap Refresh. |
| A PEQ profile cannot load | Check the file format and supported filters. A text file is not always an Equalizer APO profile. |
| PEQ gives no response | Start without USB, reopen the PEQ page and tap Refresh. Keep the error message if it continues. |
| Cassette Screen does not appear | Enable it in Basic Settings, activate HOLD, and check the normal player view. |
| Album or Remaining time is not immediate | Allow time for track lengths to load. Check again after normal playback starts. |
| Albums stay alphabetical or years are missing | Check Sorting Options. Keep the music SD card inserted, let Sony finish its library update, then fully restart without USB. Check the release-date/year tags and `sony_album-year-cache.log`. |
| Add to Playlist freezes or restarts the player | Known unresolved issue. Avoid the action and see the dedicated section above. |
| The installer reports low space | Keep the exact error and install log. Free internal music storage if needed. Do not delete unknown system files. |
| The installer reports unknown firmware or files | Confirm the model and Walkman One version. Another modification may be present. Do not bypass the check. |

### Clicks or distortion with PEQ

A small click was reported around some track changes and PEQ/profile changes.
This is a known observation, not a promise of perfectly silent changes.

If you hear distortion during a track, compare it with PEQ off. Check the profile
gains and preamp. A negative preamp, such as -2 dB, does not by itself guarantee
that every profile avoids clipping. Lower the preamp and reload the profile when
more headroom is needed.

Repeated clicks during normal playback or clear distortion should be reported.
Do not treat every sound problem as normal.

### Information for a bug report

Include the model, Walkman One version, Patchman version, connection type,
steps that cause the problem, and the exact error message.

If available, attach these files from the player's internal storage:

- `Patchman-install.log` for installation errors.
- `sony_peq_status.log` for PEQ problems.
- `sony_album_launch.log` for startup problems.
- `sony_album-year-cache.log` for album years and artist-photo indexing.
- `sony_album-native-years.log` for native album order checks.
- `sony_goto-navigation-b6.json` and `sony_goto-target.json` for Go to problems.

The Go to log still uses an internal filename from development. This does not
mean the release menu should show a beta label. Some logs appear only after
another startup exports information from the previous run.
Logs can include track titles and profile names. Check them before sharing.

### Artist photo does not appear

Check the internal ARTIST-PHOTOS folder, exact Album Artist spelling, JPG/PNG
extension and file size. Check that Windows did not save a double extension such
as `Queen.jpg.jpg`. Fully restart after copying. Do not use the SD MUSIC folder.

After a cable-free startup and a later USB connection, `sony_album-year-cache.log`
can show `internal-flat-v1`, `available=1`, and the number of indexed artist photos.
The same log reports the year snapshot. A zero photo count means that no matching
photo files were indexed at that startup.

## Testing and limits

The author tests on one **Sony NW-A55 with Walkman One 3.02**, using wired headphones. Earlier clean-install preparation was checked on that device. v2 features were developed and checked through updates on a working player; a fresh physical v2 clean-install test is separate from filesystem simulation.

| Area | Status |
| --- | --- |
| Existing PEQ profiles, album years, sorting, artist photos and compact UI | Reported working in earlier device tests |
| Modern METALLIC cassette, movement and playback information | Reported working by the author |
| Playlist Play/total time and playlist Go to | Reported working by the author |
| Wired Stereo Channel Swap | Reported working by the author |
| Classic / Precise PEQ | Wired operation reported working by the author; confirm the saved selection after a full restart on your player |
| Audio Path PEQ mode and Stereo Swap status | Real file-read tests are part of the release build; verify the new mode label after installation |
| Add to Playlist | Known intermittent freeze; unresolved |
| Audio and coefficient calculations | Stereo Swap hook tests plus Precise host/ARM and pinned FluidEQ reference comparisons passed in the confirmed feature build |
| Final installer updates, confirmation, permissions, rollback and file checks | Must pass the final build's filesystem tests before the ZIP is created |
| Bluetooth PEQ/channel swap and USB output | Not fully verified by device listening tests |
| Every audio format or other Walkman model | Not verified |

This release keeps Sony's original title scrolling. It does not include the abandoned security trial or the temporary five-second freeze sampler. Its remaining launch diagnostics are the same as the existing v2 feature bundle. The confirmed Precise audio payload is preserved; only the requested read-only Audio Path mode label is new in this packaging step.

No claim is made that v2 has lower battery use, lower RAM use or faster playback. An unsupported or unknown firmware file is rejected rather than bypassed. The known Add to Playlist issue must remain visible in release notes.

## Questions

**Is this a new operating system?**

No. Patchman adds features to the existing Sony/Walkman One system.

**Do I need Patchman 1.0 first?**

No. This is a complete package. New users prepare supported Walkman One 3.02 first. Existing supported users can update directly.

**Does it install Walkman One or change my sound signature?**

No. Install Walkman One first. Your sound signature and Plus mode choices are kept.

**Can I use a profile for another headphone?**

Yes. Add a supported Equalizer APO `.txt` profile to the PEQ folder and select it
on the player. You do not need to build a new firmware package for each headphone.

**Can I use Go to with Artist instead of Album Artist?**

No. Keep Artist List Display set to Album Artist in this release.

**Does Audio Path prove the output is bit-perfect?**

No. It displays information from Sony and the saved PEQ and channel-swap configuration.
It does not measure the final output.

**Will Remove restore stock Sony firmware?**

No. It removes Patchman and keeps Walkman One.

## Credits

- Sony, for the original Walkman hardware and software.
- MrWalkman, for Walkman One, which is required before this patch.
- Wampy, for the cassette artwork used by the optional cassette view.
- Cinder and its tools/research, including the PEQ foundation and firmware work.
- Rockbox nwztools, used in the firmware unpacking and packing workflow.
- Qt and SQLite, used by the interface and metadata components.
- FluidEQ by Ivan Carmenates Garcia, for the pinned Precise coefficient designs. The standalone helper source and GPL-3.0-or-later license are included in **Source/Precise**.
- Development included AI assistance with Codex. Device testing and release choices are maintained by the project author.

Patchman is a separate community project. It is not an official Sony or
MrWalkman firmware release.

## Release package

This is one complete **Patchman v2.0** package for supported updates and first installations. All features are included. It does not download or install Walkman One.

The public ZIP contains **Install** and **Remove**, this README, a changelog, component information, checksums, third-party notices and **Source/Precise** for the standalone GPL coefficient helper. No ReturnTo installer is included. Keep the complete folders together and use only one action at a time.

The final installer keeps the contents-based staging method. It avoids rewriting identical installed files, checks every payload, enforces the expected permissions and keeps an audio confirmation only for the same audio build. Music, PEQ files, artist photos, saved sorting, cassette choice, channel-swap choice and PEQ-mode choice are preserved on a supported update.

`SHA256SUMS.txt` checks the files inside the ZIP. The separate `.zip.sha256` file checks the download. `manifest.json` records component identities and the known issue. A build cannot remove the known-issue note from the README or installer notice.

For maintainers, the source workspace build command is:

```sh
bash outputs/Patchman-v2.0-Release/build.sh
```

End users do not need WSL, a compiler or the source tree to run the included Windows updater.
