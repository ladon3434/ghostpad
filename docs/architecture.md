# GhostPad Architecture Decisions

This document records the key engineering and design decisions made while building **GhostPad**, following the minimalist style of [keyswitcher](https://github.com/ladon3434/keyswitcher).

## 1. Goals & Constraints

- **Purpose:** A minimalist semi-transparent HUD overlay cheat-sheet over active work windows (primarily tailored for Razer Tartarus V2 and Unreal Engine, with a universal architecture supporting any keypad).
- **Minimalism (matching `keyswitcher`):** Native C++, zero third-party libraries, single portable `.exe`, negligible CPU/RAM usage (0% CPU when idle), instant startup, system tray icon, and Start with Windows support.
- **Unobtrusiveness:** Click-through mode (`WS_EX_TRANSPARENT | WS_EX_NOACTIVATE`) — the overlay never steals focus and passes mouse clicks straight through to the active application.

---

## 2. Architectural Decision Records (ADR)

### ADR-01: Stack & Build — Plain C++20 + WinAPI + `build.cmd` (MSVC)
- **Decision:** Build directly with `build.cmd` (`cl` + `rc`) using `/std:c++20 /O1 /Os /MT /GR- /W4 /WX`, without CMake, vcpkg, or external packages.
- **Rationale:** Mirrors `keyswitcher`'s lightweight build loop and GitHub Actions CI. Static CRT linking (`/MT`) lets us use safe STL containers (`std::vector`, `std::string`, `std::unordered_map`) for the dynamic JSON parser and profiles while keeping a single self-contained binary (~257 KB with zero `vcruntime140.dll` dependency).
- **MSVC Discovery Fallback:** `build.cmd` queries `vswhere.exe` first and falls back to scanning `%ProgramFiles%\Microsoft Visual Studio\*\*\VC\Auxiliary\Build\vcvars64.bat`.

### ADR-02: Rendering — Direct2D + DirectWrite via `UpdateLayeredWindow`
- **Decision:** Render into a 32-bit premultiplied BGRA DIB (`ID2D1DCRenderTarget`) with `D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE` and present via `UpdateLayeredWindow`.
- **Rationale:**
  - True per-pixel alpha: smooth antialiased rounded corners on the HUD card and keycaps with no GDI alpha artifacts and no DWM window chrome.
  - Scaling `scale * (dpi / 96.0)` is handled via `ID2D1RenderTarget::SetDpi`, so all layout math stays in logical DIPs and renders crisply on Per-Monitor DPI V2 displays.
  - Global `opacity` is applied through `BLENDFUNCTION::SourceConstantAlpha` without re-tinting individual elements.

### ADR-03: Viewer + Live Reload JSON (No In-App Editor in v1)
- **Decision:** Layouts are edited in any text editor; GhostPad watches the app root, `devices/`, and `profiles/` on a background thread (`FindFirstChangeNotificationW`) and reloads configs after a 180 ms debounce.
- **Rationale:** Keeps UI and codebase minimal, while the debounce handles atomic saves from VS Code, Notepad++, and other editors cleanly.

### ADR-04: Universal Free-Coordinate Geometry in JSON (`devices/` + `profiles/`)
- **Decision:** Button geometry is never hardcoded — it is defined in logical grid units (`x`, `y`, `w`, `h`, `shape`: `rect`/`round`/`pill`/`paddle`, `badge`) inside `devices/*.json`. Each profile in `profiles/*.json` references a device via `"device": "tartarus-v2"` and may optionally define or override `"keys"` inline.
- **Rationale:**
  - Multiple app profiles for Tartarus V2 share one geometry file without duplicating 28 button coordinates.
  - Any other keypad (Tartarus Pro, Orbweaver, Azeron, custom macropad) can be added by dropping a JSON file into `devices/`.
  - A built-in `makeBuiltinTartarusDevice()` fallback ensures the app still runs cleanly even if `devices/` is missing.

### ADR-05: Layers & Razer Synapse Hypershift Limitation
- **Problem (empirically verified via Raw Input / HID):** When key `20` is bound to native **Razer Hypershift** in Razer Synapse 4, Synapse's driver absorbs the key internally and emits no Windows events — neither via `WH_KEYBOARD_LL` nor via `WM_INPUT` across any of the 8 HID interfaces of Razer Tartarus V2 (`VID 1532 / PID 022B`).
- **Decision:**
  1. **Inline Hypershift hints on keycaps (`showSecondaryLayer`, enabled by default):** The top-right corner of each keycap on the primary layer displays the secondary-layer action label in purple (`Lit`, `Select`, `Persp`, `Console`, etc.). Triggering a Hypershift binding (e.g. `Shift+1` or `Alt+4`) flashes that keycap purple directly on the primary view.
  2. **Instant full-layer toggle via `Alt+Alt` (`layerHotkey`):** Double-tapping the thumb `Alt` button switches the entire overlay to the `Hypershift` layer and back (in addition to `trigger`/`triggerMode`, the tray menu, and clicking layer pills while unlocked).

### ADR-06: Real-Time Keypress Highlight
- **Decision:** Lightweight `WH_KEYBOARD_LL` and `WH_MOUSE_LL` callbacks perform no heavy work and simply post `WM_APP_KEY` messages to the UI thread.
- **Matching Rules:**
  - Modifiers (`Ctrl`, `Shift`, `Alt`, `Win`) remain lit while held.
  - Plain keys (`W`, `A`, `S`, `D`, `F`) remain lit while held; if an exact modified combo exists on the active layer (e.g. `Ctrl+Z` or `Shift+1`), it takes precedence over the unmodified key.
  - Modified combos and scroll wheel events (`WheelUp`/`WheelDown`) trigger a 280 ms fade-out flash. The 33 ms animation timer runs only while flashes are active and stops immediately afterward.

### ADR-07: Active Window Profile Auto-Switch
- **Decision:** Event-driven `SetWinEventHook(EVENT_SYSTEM_FOREGROUND)` instead of timer polling. Extracts the foreground executable name (`QueryFullProcessImageNameW`) and matches case-insensitively against each profile's `"process"` array.
- **Behavior:** Switches automatically on match; when **Hide on Unmatched Apps** (`hideWhenNoMatch`) is enabled, hides the overlay on unmatched windows and restores it when returning to a matched app (respecting manual hide via `Esc+Esc`).

### ADR-08: Repositioning, Scaling & Settings Persistence
- **Decision:**
  - Normally the overlay is click-through. Toggling **Unlock Position** in the tray temporarily removes `WS_EX_TRANSPARENT | WS_EX_NOACTIVATE`, draws an amber dashed border, and enables left-drag moving, mouse-wheel scaling (50%–200%), clicking layer pills, and locking back via right-click or `Esc`.
  - `config.json` stores portable defaults and hotkeys (supports Live Reload).
  - Registry `HKCU\Software\GhostPad` persists window position (`PosX`, `PosY`), scale, opacity, and tray toggles.
  - Autostart uses `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` and `StartupApproved\Run`, identical to `keyswitcher`.
  - Running `build\ghostpad.exe` directly from the repository automatically resolves `config.json`, `devices/`, and `profiles/` from the parent folder.

### ADR-09: Double-Tap Hotkeys (`Esc+Esc`, `Alt+Alt`, `Ctrl+Ctrl`)
- **Decision:** [keys.h](../src/keys.h) supports double-tap syntax (`Esc+Esc`, `Alt+Alt`, `2xEsc`, `Double+Esc`, `Ctrl+Ctrl`), and `onKeyEvent` detects two quick lone taps (hold `<= 320 ms`, gap `<= 380 ms`, cancelled by any other key or mouse click — matching `keyswitcher`'s tap detector).
- **Rationale:** Lets you toggle overlay visibility (`Esc+Esc`) and layers (`Alt+Alt`) directly with your left hand on Tartarus V2 without reaching for the main keyboard or breaking normal `Esc` / `Alt+drag` usage in Unreal Engine.

---

## 3. Source Structure

| File | Responsibility |
| --- | --- |
| `src/json.h` | Zero-dependency UTF-8 JSON parser (`\uXXXX`, surrogate pairs, `//` and `/* */` comments) |
| `src/keys.h` | Key combo & double-tap parser (`Ctrl+Shift+S`, `Esc+Esc`, `Alt+Alt`, `F13`, `WheelUp`) and Win32 VK/modifier mapping |
| `src/model.h` | Core data models: `Device`, `KeyGeom`, `Profile`, `Layer`, `KeyBind`, `Config` |
| `src/loader.h` | Loads `config.json`, `devices/*.json`, `profiles/*.json`, parses HEX colors, and provides a built-in Tartarus V2 fallback |
| `src/i18n.h` | 14-language UI string table (EN, RU, UK, DE, FR, ES, IT, PT, PL, TR, JA, KO, ZH-CN, ZH-TW) selected via `GetUserDefaultUILanguage()` |
| `src/renderer.h` | Direct2D/DirectWrite renderer to premultiplied DIB + `UpdateLayeredWindow` + layer pill hit-testing |
| `src/ghostpad.cpp` | Entry point, tray icon/menu, registry & autostart, keyboard/mouse hooks, `SetWinEventHook`, Live Reload, drag & scale |
| `src/version.h`, `src/ghostpad.rc` | Version metadata and icon resource |
| `tools/make-icon.ps1` | Multi-size icon generator for `res/ghostpad.ico` (16–64 px) |

---

## 4. Known Limitations & Future Ideas

- **UIPI (elevated windows):** Windows does not deliver `WH_KEYBOARD_LL` / `WH_MOUSE_LL` events from elevated (administrator) windows to a non-elevated process — run GhostPad elevated to highlight keys or trigger double-tap hotkeys over elevated apps (same as `keyswitcher`).
- **`.synapse4` importer:** Exported Razer Synapse 4 profiles are JSON files containing a Base64-encoded key matrix — a one-way converter (`.synapse4` → `profiles/*.json`) can be added in the future (reverse import into Synapse 4 is blocked by Synapse's internal profile `"hash"` integrity check).
- **Exclusive Fullscreen apps:** The overlay works over Windowed and Borderless Windowed modes (standard for Unreal Editor and desktop creative apps).
