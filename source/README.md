# Patchman v2.0 source snapshot

This folder contains the current NW-A55 v2.0 source changes, including Classic / Precise PEQ, Stereo Channel Swap, the modern cassette, playlist controls and Go to fixes. Use the firmware ZIP to install Patchman; do not copy this folder to the Walkman.

The separate FluidEQ-based coefficient helper uses GPL-3.0-or-later. Cinder-derived code keeps the PolyForm Noncommercial terms. Read THIRD_PARTY_NOTICES.md, LICENSES and third_party/fluideq/LICENSE. No blanket license is applied to every component.

Check the files from the repository root:

```sh
python3 source/tools/check-source.py
```

With Linux/WSL, Rust and a C++17 compiler:

```sh
bash source/tools/check-host.sh
```

The checks do not install firmware or write to a device. Reconstruct the exact native player from your own supported original Walkman One file:

```sh
python3 source/tools/apply-player-patches.py /path/to/original/HgrmMediaPlayerApp /path/to/output
```

Both original and resulting hashes are checked. Full Sony resources and firmware binaries are excluded; only source edit recipes are supplied. Cassette images are also excluded. SOURCE-MAP.json lists provenance and limits. release-manifest.json lists current component hashes; SHA256SUMS.txt checks this snapshot.

The source is for review and development. It is not a complete portable one-command firmware build: user-supplied firmware, art assets, native libraries and the existing ARM/Qt packing environment are still needed. The current cache-builder and Go to resolver C sources are included and checked against their recorded v2 build identities; the old v1.5.1 snapshot's historical B6-source warning does not describe this resolver.

User instructions and known issues are in docs/USER-GUIDE.md and docs/CHANGELOG.md. Add to Playlist can still freeze the player; it is unresolved. Physically testing an update or clean install is separate from checking this source tree.
