# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · **Deutsch** · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![GhostPad-Vorschau](../preview.png)

Ein minimalistisches Windows-HUD-Overlay für Gaming-Keypads (Razer Tartarus V2 und beliebige eigene Keypads mit freien Koordinaten). Geschrieben in reinem C++20 mit WinAPI, Direct2D und DirectWrite — eine einzige portable `.exe` (~257 KB), ohne externe Abhängigkeiten.

## Funktionen

- **Immer-im-Vordergrund-HUD (Click-through)** — halbtransparentes Overlay, das niemals den Fokus stiehlt und Mausklicks direkt an die aktive Anwendung durchreicht.
- **Universelle JSON-Geometrie** — Tastenkoordinaten (`x`, `y`, `w`, `h`, `shape`) in `devices/*.json` oder direkt im Profil. Enthält `devices/tartarus-v2.json` und ein fertiges `profiles/unreal.json`-Layout.
- **Live Reload** — Änderungen an `config.json`, `devices/*.json` oder `profiles/*.json` werden sofort ohne Neustart übernommen.
- **Mehrere Ebenen (Main / Hypershift)** — Hypershift-Belegungen werden direkt oben rechts auf den Tasten angezeigt und leuchten beim Auslösen violett auf; die gesamte Ebene lässt sich per Doppelklick auf `Alt+Alt`, JSON-Trigger oder Tray-Menü umschalten.
- **Automatischer Profilwechsel nach aktivem Fenster** — wechselt Profile anhand der aktiven `.exe` (z. B. `UnrealEditor.exe`), optional mit „Bei anderen Apps ausblenden“.
- **Echtzeit-Tastenhervorhebung** — gedrückte Tasten, Tastenkombinationen und Mausrad-Schritte leuchten live auf dem Overlay auf.
- **Interaktives Verschieben & Skalieren** — über „Position entsperren“ im Tray-Menü per Maus verschieben, mit dem Mausrad skalieren (50 %–200 %) und per Rechtsklick oder `Esc` wieder sperren.
- **Tray-Menü & Autostart** — Linksklick blendet das Overlay ein/aus, Rechtsklick öffnet Profile, Ebenen, Deckkraft und „Mit Windows starten“.

## Steuerung

| Aktion | Standard |
| --- | --- |
| Overlay ein-/ausblenden | `Esc+Esc` (Doppeltippen auf `Esc` oder Linksklick auf Tray-Symbol) |
| Ebene wechseln | `Alt+Alt` (Doppeltippen auf die Daumentaste `Alt`) |
| Hypershift-Ebene halten (bei freiem Trigger) | `F13` gedrückt halten |
| Verschieben / Skalieren | Tray → **Position entsperren** → Ziehen / Mausrad → Rechtsklick oder `Esc` |

## Sprachen

Das Menü folgt automatisch der Windows-Anzeigesprache: Englisch, Russisch, Ukrainisch, Deutsch, Französisch, Spanisch, Italienisch, Portugiesisch, Polnisch, Türkisch, Japanisch, Koreanisch sowie Chinesisch (vereinfacht und traditionell). Andere Sprachen fallen auf Englisch zurück.

## Kompilieren

Erfordert Visual Studio 2022 oder neuer mit der Workload **Desktopentwicklung mit C++**.

```cmd
build.cmd
```

Ergebnis: `build\ghostpad.exe`. Das Symbol `res\ghostpad.ico` wird durch `tools\make-icon.ps1` erzeugt.

## Einschränkungen

Windows leitet Tastatur- und Maus-Hook-Ereignisse aus Fenstern mit Administratorrechten nicht an unprivilegierte Prozesse weiter. Starten Sie GhostPad bei Bedarf als Administrator.

## Lizenz

[MIT](../../LICENSE)
