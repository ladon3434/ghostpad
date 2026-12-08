# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

**English** · [Русский](docs/i18n/README.ru.md) · [Українська](docs/i18n/README.uk.md) · [Deutsch](docs/i18n/README.de.md) · [Français](docs/i18n/README.fr.md) · [Español](docs/i18n/README.es.md) · [Italiano](docs/i18n/README.it.md) · [Português](docs/i18n/README.pt.md) · [Polski](docs/i18n/README.pl.md) · [Türkçe](docs/i18n/README.tr.md) · [日本語](docs/i18n/README.ja.md) · [한국어](docs/i18n/README.ko.md) · [简体中文](docs/i18n/README.zh-CN.md) · [繁體中文](docs/i18n/README.zh-TW.md)

![GhostPad Preview](docs/preview.png)

A minimalist, zero-dependency Windows overlay HUD for gaming keypads (Razer Tartarus V2 and any custom free-coordinate keypad). Built in plain C++20 with WinAPI, Direct2D, and DirectWrite — single portable executable (~250 KB), no runtime dependencies.

## Features

- **Always-on-top click-through HUD** — semi-transparent dark-glass overlay that never steals focus and lets mouse clicks pass straight through to your app.
- **Universal free-coordinate JSON geometry** — define any keypad layout (`x`, `y`, `w`, `h`, `shape`) in `devices/*.json` (or inline inside a profile). Includes a ready-made `devices/tartarus-v2.json` template and `profiles/unreal.json` layout.
- **Live Reload** — edit `config.json`, `devices/*.json`, or `profiles/*.json` in any editor and the HUD redraws immediately without restarting.
- **Multi-layer support (Main / Hypershift)** — switch layers by holding or toggling a trigger key (`trigger` / `triggerMode` in profile JSON), via global `layerHotkey` (`Alt+1`), or from the tray menu.
- **Auto-switch by active window** — automatically switches profiles based on the foreground executable (e.g. `UnrealEditor.exe`), with an optional «Hide on Unmatched Apps» mode.
- **Real-time keypress highlight** — pressed keys, combos, and scroll wheel ticks glow live on the HUD.
- **Interactive move & scale** — toggle **Unlock Position** in the tray menu to drag the overlay anywhere, scroll the mouse wheel to scale (50%–200%), click layer pills directly, and right-click or press `Esc` to lock back.
- **Tray utility** — left-click tray icon to show/hide, right-click for profiles, layers, opacity presets, options, and **Start with Windows**.

## Languages

The tray menu and unlock banner follow the Windows display language: English, Russian, Ukrainian, German, French, Spanish, Italian, Portuguese, Polish, Turkish, Japanese, Korean, Chinese (Simplified and Traditional). Other languages fall back to English.

## Controls

| Action | Default |
| --- | --- |
| Toggle overlay visibility | `Esc+Esc` (double-tap `Esc`, or left-click tray icon) |
| Cycle layers | `Alt+Alt` (double-tap thumb `Alt` button) |
| Hold Hypershift layer (if bound to non-Synapse trigger) | Hold `F13` |
| Move / scale overlay | Tray → **Unlock Position** → drag / mouse wheel → right-click or `Esc` to lock |

Both regular hotkeys (e.g. `Alt+\``) and double-tap hotkeys (`Esc+Esc`, `Alt+Alt`, `2xEsc`, `Double+Esc`, `Ctrl+Ctrl`) are supported for `toggleHotkey`, `layerHotkey`, and layer `trigger`. With **Show Hypershift on Keys** enabled (default), secondary-layer labels also appear inline in the top-right corner of each keycap and flash purple when triggered.

> **Note on Razer Synapse Hypershift:** When key `20` is bound to Razer Hypershift inside Synapse, Synapse intercepts key `20` at the driver level and does not forward a Windows key event for it. To switch GhostPad's layer automatically on hold, bind a trigger key such as `F13`–`F24`, or cycle layers manually with `Alt+1` (configurable in `config.json`).

## Configuration

Place `config.json`, `devices/`, and `profiles/` next to `ghostpad.exe` (when running `build\ghostpad.exe` from the repo, GhostPad also finds them in the parent folder automatically).

### `config.json`

```json
{
  "toggleHotkey": "Esc+Esc",
  "layerHotkey": "Alt+Alt",
  "defaultProfile": "Unreal Engine",
  "opacity": 0.86,
  "scale": 1.0,
  "autoSwitch": true,
  "hideWhenNoMatch": false,
  "highlightKeys": true,
  "showKeyIds": true,
  "showSecondaryLayer": true
}
```

### Custom Device Geometry (`devices/*.json`)

Keys use logical grid units (`1.0` = one keycap of `unit` DIPs). Supported shapes: `"rect"`, `"round"`, `"pill"`, `"paddle"`.

```json
{
  "name": "My Macropad",
  "unit": 68,
  "gap": 6,
  "padding": 14,
  "keys": [
    { "id": "01", "x": 0.0, "y": 0.0, "w": 1.0, "h": 1.0 },
    { "id": "02", "x": 1.0, "y": 0.0, "w": 1.5, "h": 1.0, "shape": "paddle" }
  ]
}
```

### Profile (`profiles/*.json`)

Reference any device in `devices/` via `"device"`, or embed `"keys": [...]` directly inside the profile.

```json
{
  "name": "Unreal Engine",
  "device": "tartarus-v2",
  "process": ["UnrealEditor.exe"],
  "defaultLayer": "main",
  "layers": [
    {
      "id": "main",
      "name": "Main",
      "accent": "#38BDF8",
      "keys": {
        "08": { "label": "W", "key": "W", "color": "#3B82F6" },
        "15": { "label": "Focus", "sub": "F", "key": "F", "color": "#F59E0B" }
      }
    },
    {
      "id": "hypershift",
      "name": "Hypershift",
      "accent": "#C084FC",
      "trigger": "F13",
      "triggerMode": "hold",
      "keys": {
        "01": { "label": "Lit", "sub": "Alt+4", "key": "Alt+4", "color": "#F59E0B" }
      }
    }
  ]
}
```

## Build

Requires Visual Studio 2022 or newer with the **Desktop development with C++** workload.

```cmd
build.cmd
```

Output: `build\ghostpad.exe`. The icon `res\ghostpad.ico` is generated by `tools\make-icon.ps1`.

## Limitations

Windows does not deliver low-level keyboard/mouse hook events from elevated (administrator) windows to a non-elevated process. To highlight keypresses or trigger hold-layers while an elevated app is focused, run GhostPad elevated.

## License

[MIT](LICENSE)
