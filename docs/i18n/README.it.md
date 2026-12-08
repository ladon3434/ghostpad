# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · **Italiano** · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![Anteprima di GhostPad](../preview.png)

Un overlay HUD minimalista per Windows dedicato ai keypad gaming (Razer Tartarus V2 e qualsiasi keypad personalizzato a coordinate libere). Scritto in puro C++20 con WinAPI, Direct2D e DirectWrite — un solo eseguibile portatile (~257 KB) senza dipendenze esterne.

## Funzionalità

- **HUD sempre in primo piano (click-through)** — overlay semitrasparente che non ruba mai il focus e lascia passare i clic direttamente all’applicazione attiva.
- **Geometria JSON libera e universale** — definisci i tasti (`x`, `y`, `w`, `h`, `shape`) in `devices/*.json` o direttamente nel profilo. Include `devices/tartarus-v2.json` e il profilo pronto `profiles/unreal.json`.
- **Live Reload** — modifica `config.json`, `devices/*.json` o `profiles/*.json` in qualsiasi editor e l’HUD si aggiorna all’istante.
- **Più livelli (Main / Hypershift)** — le etichette Hypershift appaiono in viola nell’angolo dei tasti e si illuminano all’attivazione; cambia livello completo con doppio tocco `Alt+Alt`, trigger JSON o dal menu nella tray.
- **Cambio automatico per app attiva** — seleziona il profilo in base al processo in primo piano (`UnrealEditor.exe`, ecc.), con opzione «Nascondi nelle altre app».
- **Evidenziazione dei tasti in tempo reale** — tasti premuti, scorciatoie e rotella del mouse si illuminano in diretta.
- **Spostamento e scala col mouse** — attiva «Sblocca posizione» nella tray per trascinare l’overlay, usare la rotella per scalare (50%–200%) e fare clic destro o premere `Esc` per bloccarlo.
- **Tray e avvio automatico** — clic sinistro per mostrare/nascondere, clic destro per profili, livelli, opacità e «Avvia con Windows».

## Controlli

| Azione | Predefinito |
| --- | --- |
| Mostra / nascondi overlay | `Esc+Esc` (doppio tocco su `Esc` o clic sinistro sulla tray) |
| Cambia livello | `Alt+Alt` (doppio tocco sul tasto `Alt` del pollice) |
| Mantieni livello Hypershift (trigger libero) | Tieni premuto `F13` |
| Sposta / ridimensiona | Tray → **Sblocca posizione** → trascina / rotella → clic destro o `Esc` |

## Lingue

Il menu segue automaticamente la lingua di Windows: inglese, russo, ucraino, tedesco, francese, spagnolo, italiano, portoghese, polacco, turco, giapponese, coreano e cinese (semplificato e tradizionale). Le altre lingue usano l’inglese.

## Compilazione

Richiede Visual Studio 2022 o successivo con il carico di lavoro **Sviluppo di applicazioni desktop con C++**.

```cmd
build.cmd
```

Output: `build\ghostpad.exe`. L’icona `res\ghostpad.ico` viene generata da `tools\make-icon.ps1`.

## Limitazioni

Windows non inoltra gli eventi tastiera/mouse delle finestre eseguite come amministratore ai processi non elevati. Avvia GhostPad come amministratore se necessario.

## Licenza

[MIT](../../LICENSE)
