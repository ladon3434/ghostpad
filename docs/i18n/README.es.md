# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · **Español** · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![Vista previa de GhostPad](../preview.png)

Un overlay HUD minimalista para Windows pensado para keypads gaming (Razer Tartarus V2 y cualquier keypad personalizado con coordenadas libres). Escrito en C++20 puro con WinAPI, Direct2D y DirectWrite — un único ejecutable portátil (~257 KB) sin dependencias externas.

## Características

- **HUD siempre visible (click-through)** — superposición semitransparente que nunca roba el foco y deja pasar los clics directamente a tu aplicación.
- **Geometría libre universal en JSON** — define las teclas (`x`, `y`, `w`, `h`, `shape`) en `devices/*.json` o directamente en el perfil. Incluye `devices/tartarus-v2.json` y el perfil listo para usar `profiles/unreal.json`.
- **Recarga en vivo (Live Reload)** — edita `config.json`, `devices/*.json` o `profiles/*.json` en cualquier editor y el HUD se actualiza al instante.
- **Múltiples capas (Main / Hypershift)** — las etiquetas de Hypershift aparecen en violeta en la esquina de cada tecla y brillan al activarse; cambia la capa completa con doble pulsación de `Alt+Alt`, disparador JSON o el menú de la bandeja.
- **Cambio automático según la ventana activa** — cambia de perfil automáticamente según el ejecutable activo (`UnrealEditor.exe`, etc.), con opción «Ocultar en otras aplicaciones».
- **Resaltado de teclas en tiempo real** — las teclas pulsadas, atajos y la rueda del ratón se iluminan en vivo.
- **Mover y escalar con el ratón** — activa «Desbloquear posición» en la bandeja para arrastrar el overlay, usar la rueda para escalar (50 %–200 %) y hacer clic derecho o pulsar `Esc` para fijarlo.
- **Bandeja del sistema e inicio automático** — clic izquierdo para mostrar/ocultar, clic derecho para perfiles, capas, opacidad e «Iniciar con Windows».

## Controles

| Acción | Predeterminado |
| --- | --- |
| Mostrar / ocultar overlay | `Esc+Esc` (doble pulsación de `Esc` o clic izquierdo en la bandeja) |
| Cambiar de capa | `Alt+Alt` (doble pulsación del botón `Alt` del pulgar) |
| Mantener capa Hypershift (disparador libre) | Mantener `F13` |
| Mover / escalar | Bandeja → **Desbloquear posición** → arrastrar / rueda → clic derecho o `Esc` |

## Idiomas

El menú sigue automáticamente el idioma de Windows: inglés, ruso, ucraniano, alemán, francés, español, italiano, portugués, polaco, turco, japonés, coreano y chino (simplificado y tradicional). Otros idiomas usan inglés.

## Compilación

Requiere Visual Studio 2022 o superior con la carga de trabajo **Desarrollo para el escritorio con C++**.

```cmd
build.cmd
```

Resultado: `build\ghostpad.exe`. El icono `res\ghostpad.ico` se genera con `tools\make-icon.ps1`.

## Limitaciones

Windows no envía eventos de teclado/ratón desde ventanas ejecutadas como administrador a procesos sin privilegios. Ejecuta GhostPad como administrador si lo necesitas.

## Licencia

[MIT](../../LICENSE)
