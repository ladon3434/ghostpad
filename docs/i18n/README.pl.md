# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · **Polski** · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![Podgląd GhostPad](../preview.png)

Minimalistyczna nakładka HUD dla Windows do gamingowych keypadów (Razer Tartarus V2 oraz dowolnych własnych keypadów z układem współrzędnych w JSON). Napisana w czystym C++20 z WinAPI, Direct2D i DirectWrite — jeden przenośny plik `.exe` (~257 KB), bez zewnętrznych zależności.

## Funkcje

- **Nakładka zawsze na wierzchu (click-through)** — półprzezroczysty HUD, który nigdy nie zabiera fokusu i przepuszcza kliknięcia myszy wprost do aktywnej aplikacji.
- **Uniwersalna geometria w JSON** — współrzędne klawiszy (`x`, `y`, `w`, `h`, `shape`) w `devices/*.json` lub bezpośrednio w profilu. W zestawie szablon `devices/tartarus-v2.json` i gotowy profil `profiles/unreal.json`.
- **Live Reload** — edytuj `config.json`, `devices/*.json` lub `profiles/*.json` w dowolnym edytorze, a nakładka odświeży się natychmiast bez restartu.
- **Wiele warstw (Main / Hypershift)** — etykiety Hypershift są widoczne na fioletowo w rogu klawiszy i rozbłyskują przy użyciu; pełną warstwę przełączysz podwójnym naciśnięciem `Alt+Alt`, wyzwalaczem w JSON lub z menu w zasobniku.
- **Automatyczne przełączanie według aktywnego okna** — dobiera profil po nazwie procesu (`UnrealEditor.exe` itp.), z opcją „Ukrywaj w innych aplikacjach”.
- **Podświetlanie wciśniętych klawiszy na żywo** — wciśnięte klawisze, skróty i przewijanie kółkiem podświetlają się w czasie rzeczywistym.
- **Przesuwanie i skalowanie myszą** — włącz „Odblokuj pozycję” w zasobniku, przeciągnij nakładkę, zmień skalę kółkiem (50%–200%) i zablokuj PPM lub `Esc`.
- **Zasobnik i autostart** — LPM pokazuje/ukrywa nakładkę, PPM otwiera profile, warstwy, przezroczystość i „Uruchamiaj z systemem Windows”.

## Sterowanie

| Akcja | Domyślnie |
| --- | --- |
| Pokaż / ukryj nakładkę | `Esc+Esc` (podwójne naciśnięcie `Esc` lub LPM na ikonie w zasobniku) |
| Zmień warstwę | `Alt+Alt` (podwójne naciśnięcie przycisku kciuka `Alt`) |
| Przytrzymaj warstwę Hypershift (wolny wyzwalacz) | Przytrzymaj `F13` |
| Przesuwanie / skala | Zasobnik → **Odblokuj pozycję** → przeciągnij / kółko → PPM lub `Esc` |

## Języki

Menu automatycznie dopasowuje się do języka systemu Windows: angielski, rosyjski, ukraiński, niemiecki, francuski, hiszpański, włoski, portugalski, polski, turecki, japoński, koreański oraz chiński (uproszczony i tradycyjny). Pozostałe języki korzystają z angielskiego.

## Budowanie

Wymaga Visual Studio 2022 lub nowszego z pakietem **Programowanie aplikacji klasycznych w języku C++**.

```cmd
build.cmd
```

Wynik: `build\ghostpad.exe`. Ikona `res\ghostpad.ico` generowana jest skryptem `tools\make-icon.ps1`.

## Ograniczenia

Windows nie przekazuje zdarzeń klawiatury i myszy z okien uruchomionych jako administrator do zwykłych procesów. W razie potrzeby uruchom GhostPad jako administrator.

## Licencja

[MIT](../../LICENSE)
