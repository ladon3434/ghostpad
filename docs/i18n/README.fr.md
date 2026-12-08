# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · **Français** · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![Aperçu de GhostPad](../preview.png)

Un overlay HUD minimaliste pour Windows destiné aux keypads gaming (Razer Tartarus V2 et tout keypad personnalisé à coordonnées libres). Écrit en C++20 pur avec WinAPI, Direct2D et DirectWrite — un seul exécutable portable (~257 Ko), sans aucune dépendance externe.

## Fonctionnalités

- **HUD toujours au premier plan (click-through)** — overlay semi-transparent qui ne vole jamais le focus et laisse passer les clics directement vers votre application.
- **Géométrie JSON libre et universelle** — définissez les coordonnées (`x`, `y`, `w`, `h`, `shape`) dans `devices/*.json` ou directement dans un profil. Inclut `devices/tartarus-v2.json` et un profil prêt à l’emploi `profiles/unreal.json`.
- **Rechargement en direct (Live Reload)** — modifiez `config.json`, `devices/*.json` ou `profiles/*.json` dans n’importe quel éditeur et l’overlay se met à jour instantanément.
- **Multi-couches (Main / Hypershift)** — les libellés Hypershift s’affichent en violet dans le coin des touches et s’illuminent lors du déclenchement ; basculez toute la couche via double appui `Alt+Alt`, déclencheur JSON ou menu de la zone de notification.
- **Bascule automatique selon l’application active** — sélectionne automatiquement le profil correspondant au processus actif (`UnrealEditor.exe`, etc.), avec option « Masquer dans les autres applications ».
- **Surlignage en temps réel** — les touches pressées, raccourcis et crans de molette s’illuminent en direct sur le HUD.
- **Déplacement et mise à l’échelle à la souris** — activez « Déverrouiller la position » dans le menu, faites glisser l’overlay, utilisez la molette (50 %–200 %), puis clic droit ou `Échap` pour verrouiller.
- **Zone de notification et démarrage automatique** — clic gauche pour afficher/masquer, clic droit pour les profils, couches, opacité et « Lancer au démarrage de Windows ».

## Contrôles

| Action | Par défaut |
| --- | --- |
| Afficher / masquer l’overlay | `Esc+Esc` (double appui sur `Échap` ou clic gauche sur l’icône) |
| Changer de couche | `Alt+Alt` (double appui sur le bouton pouce `Alt`) |
| Maintenir la couche Hypershift (déclencheur libre) | Maintenir `F13` |
| Déplacer / redimensionner | Menu → **Déverrouiller la position** → glisser / molette → clic droit ou `Échap` |

## Langues

Le menu suit automatiquement la langue d’affichage de Windows : anglais, russe, ukrainien, allemand, français, espagnol, italien, portugais, polonais, turc, japonais, coréen et chinois (simplifié et traditionnel). Les autres langues utilisent l’anglais.

## Compilation

Nécessite Visual Studio 2022 ou supérieur avec la charge de travail **Développement Desktop en C++**.

```cmd
build.cmd
```

Résultat : `build\ghostpad.exe`. L’icône `res\ghostpad.ico` est générée par `tools\make-icon.ps1`.

## Limitations

Windows ne transmet pas les événements clavier/souris des fenêtres lancées en administrateur à un processus non élevé. Lancez GhostPad en tant qu’administrateur si nécessaire.

## Licence

[MIT](../../LICENSE)
