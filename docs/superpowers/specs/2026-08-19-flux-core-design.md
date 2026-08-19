# Flux Core Design

**Date:** 2026-08-19  
**Product:** Flux — desktop media player (GStreamer + Qt)  
**Scope of this spec:** Flux Core only (phase 1)

## Context

Flux aims to become a VLC-like player long term (playlists, network streams, discs, equalizer, plugins). That full vision is split into sub-projects. **This document specifies only Flux Core**: a reliable local-file player with a clean engine boundary so later phases can grow without rewriting the UI.

| Decision | Choice |
|---|---|
| Name | Flux |
| Platforms (Core) | Windows + Linux |
| UI | Qt 6 Widgets (C++) |
| Playback | GStreamer `playbin3` via `GstPlaybinBackend` |
| HW decode | Prefer HW when available; silent fallback to software |
| Subtitles | Embedded + same-directory `.srt` / `.ass` auto-match |
| Out of Core | Playlist, network/RTSP, discs, equalizer, plugin host |

## Goals

- Open and play common local video/audio files with play/pause, seek, volume, fullscreen.
- Embed video in a Qt window; audio via system output.
- Auto-attach matching external subtitles beside the media file.
- Attempt hardware decoding; if it fails, continue with software decoding without user intervention.
- Keep UI free of GStreamer types so backends can be replaced later.

## Non-goals (Core)

- Media library, playlist UI, recent-files persistence beyond OS “Open With” / argv.
- HTTP/RTSP streaming, optical discs, audio equalizer, skin/theme engine, third-party plugins.
- Bundling a full GStreamer plugin universe inside the app installer (Core uses system/runtime packages).

## Architecture

Four layers inside one process:

1. **UI (`ui/`)** — `MainWindow`, `VideoWidget`, `ControlBar`, menus/shortcuts.
2. **PlayerEngine** — abstract playback API used by UI only.
3. **GstPlaybinBackend** — `playbin3`, Qt video sink wiring, HW attempt/fallback, subtitle URI setup.
4. **GStreamer runtime** — installed plugins and codecs.

```text
UI (Qt Widgets)
    ↓ commands / ↑ signals (state, position, error)
PlayerEngine  (no Gst types in public API)
    ↓
GstPlaybinBackend  (playbin3)
    ↓
GStreamer plugins / sinks
```

### PlayerEngine surface (conceptual)

- `open(uri, subtitlePaths?)`, `close()`
- `play()`, `pause()`, `stop()`
- `seek(positionMs)`, `setVolume(0..1)`, `setMuted(bool)`
- Queries: state, position, duration, hasVideo, subtitle/audio track lists (minimal for Core)
- Signals/callbacks: `stateChanged`, `positionChanged`, `durationChanged`, `error(message)`, `endOfStream`

Concrete Qt integration may use `QObject` signals; the important rule is **UI never includes GStreamer headers**.

## Repository layout

Repository root (this workspace) holds the tree below. The application/binary name is **Flux**.

```text
.
├── CMakeLists.txt
├── README.md
├── cmake/
├── src/
│   ├── main.cpp
│   ├── app/           # Application bootstrap
│   ├── ui/            # MainWindow, VideoWidget, ControlBar
│   ├── player/
│   │   ├── PlayerEngine.h      # Abstract interface (QObject-friendly)
│   │   ├── PlayerTypes.h
│   │   └── gst/GstPlaybinBackend.*   # Implements PlayerEngine
│   └── util/SubtitleMatcher.*
└── resources/
```

Dependency rule: `ui/` → `PlayerEngine` + Qt only; `player/gst/` may use GStreamer. `GstPlaybinBackend` **implements** `PlayerEngine` (no separate god-object facade required in Core).

## Data flow

1. User opens a file (dialog, drag-and-drop, or CLI argument).
2. `SubtitleMatcher` finds same-directory `.srt` / `.ass` candidates (basename heuristics).
3. `PlayerEngine.open` passes file URI and optional subtitle URIs to the backend.
4. Backend configures `playbin3` (URI, text sinks/flags, video sink bound to `VideoWidget` window handle).
5. Backend tries HW-oriented sink/features where appropriate; on failure, reconfigures for software path and continues.
6. `play()`; bus messages drive state; a timer or bus-driven updates push position/duration to UI.
7. Video frames render into `VideoWidget`; audio goes to the default system device.

## State machine

States: `Idle` → `Ready` → `Playing` ⇄ `Paused` → `End`.  
Any fatal failure → `Error` with a human-readable message. From `Error` or `End`, a new `open` returns to `Ready` (or `Error` again).

Illegal transitions are ignored or no-op at the engine boundary so the UI cannot put GStreamer into an undefined state through raw calls.

## Error handling

- Translate GStreamer bus `ERROR` / `EOS` / state changes inside the backend into engine signals.
- Missing plugins / unopenable files: show readable UI feedback; do not crash.
- HW decode failure: silent fallback to software; do not treat as a hard error unless software path also fails.
- UI must not parse `GstMessage` directly.

## Subtitles (Core)

- Auto-discover same-directory external `.srt` / `.ass` via `SubtitleMatcher` (e.g. `Movie.mkv` ↔ `Movie.srt`, `Movie.zh.srt` per matcher rules).
- If at least one external match exists, attach and enable the best match (matcher defines priority).
- Else use `playbin3`’s default embedded subtitle stream when the container has one.
- Manual “Open subtitle file…” and full audio/subtitle track picker UI are **out of Core** (Library phase).

## Build & dependencies

- **Build:** CMake  
- **UI:** Qt 6 Widgets  
- **Media:** GStreamer 1.x with `playbin3` and baseline playback plugins  
- **Windows:** GStreamer MSVC runtime or package manager (e.g. vcpkg); document exact setup in README during implementation  
- **Linux:** distribution packages (`gstreamer1.0`, plugins-base/good/… as needed)

Same source tree for Windows and Linux; platform `#ifdef`s only at sink/window-handle edges.

## Testing strategy

| Layer | Coverage |
|---|---|
| Unit | `SubtitleMatcher` matching rules |
| Unit | Engine state transitions with a mock backend |
| Manual | Common `mp4`/`mkv`, external `srt`, seek, fullscreen, drag-drop, CLI open |
| Manual | Corrupt file / missing plugin → clear error, no crash |
| CI (initial) | Configure + build on at least one platform; expand to Win+Linux as packaging matures |

## Future phases (not in this spec)

1. **Flux Library** — playlist, recent files, multi-track UI, speed  
2. **Flux Network** — HTTP(S), RTSP, …  
3. **Flux Disc** — optical media  
4. **Flux Audio FX** — equalizer, …  
5. **Flux Plugins** — extension API  

Replacing `GstPlaybinBackend` with a custom `uridecodebin3` pipeline remains possible without UI changes if the `PlayerEngine` contract is preserved.

## Success criteria (Core done)

- Build and run on Windows and Linux from the same codebase.
- Play a local video with controls, fullscreen, and volume.
- Show embedded or auto-matched external subtitles for a typical anime/movie file layout.
- Survive HW-decode unavailability via software fallback.
- UI code has zero direct GStreamer includes.
