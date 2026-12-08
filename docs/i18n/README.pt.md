# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · **Português** · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![Prévia do GhostPad](../preview.png)

Um overlay HUD minimalista para Windows voltado para keypads gamer (Razer Tartarus V2 e qualquer keypad personalizado com coordenadas livres). Escrito em C++20 puro com WinAPI, Direct2D e DirectWrite — um único executável portátil (~257 KB) sem dependências externas.

## Recursos

- **HUD sempre no topo (click-through)** — overlay semitransparente que nunca rouba o foco e deixa os cliques passarem diretamente para o aplicativo ativo.
- **Geometria livre universal em JSON** — defina as teclas (`x`, `y`, `w`, `h`, `shape`) em `devices/*.json` ou diretamente no perfil. Inclui `devices/tartarus-v2.json` e o perfil pronto `profiles/unreal.json`.
- **Live Reload** — edite `config.json`, `devices/*.json` ou `profiles/*.json` em qualquer editor e o HUD atualiza na hora.
- **Múltiplas camadas (Main / Hypershift)** — os rótulos Hypershift aparecem em roxo no canto das teclas e brilham ao serem acionados; alterne a camada completa com toque duplo em `Alt+Alt`, gatilho JSON ou menu da bandeja.
- **Troca automática pelo app ativo** — alterna perfis automaticamente pelo executável em foco (`UnrealEditor.exe`, etc.), com opção «Ocultar em outros aplicativos».
- **Destaque de teclas em tempo real** — teclas pressionadas, atalhos e rolagem do mouse acendem ao vivo.
- **Mover e escalar com o mouse** — ative «Desbloquear posição» na bandeja para arrastar o overlay, usar a roda para escalar (50%–200%) e clicar com o botão direito ou pressionar `Esc` para travar.
- **Bandeja do sistema e inicialização automática** — clique esquerdo para mostrar/ocultar, clique direito para perfis, camadas, opacidade e «Iniciar com o Windows».

## Controles

| Ação | Padrão |
| --- | --- |
| Mostrar / ocultar overlay | `Esc+Esc` (toque duplo em `Esc` ou clique esquerdo na bandeja) |
| Alternar camada | `Alt+Alt` (toque duplo no botão `Alt` do polegar) |
| Manter camada Hypershift (gatilho livre) | Segurar `F13` |
| Mover / redimensionar | Bandeja → **Desbloquear posição** → arrastar / roda → botão direito ou `Esc` |

## Idiomas

O menu segue automaticamente o idioma de exibição do Windows: inglês, russo, ucraniano, alemão, francês, espanhol, italiano, português, polonês, turco, japonês, coreano e chinês (simplificado e tradicional). Outros idiomas usam inglês.

## Compilação

Requer Visual Studio 2022 ou superior com a carga de trabalho **Desenvolvimento para desktop com C++**.

```cmd
build.cmd
```

Saída: `build\ghostpad.exe`. O ícone `res\ghostpad.ico` é gerado por `tools\make-icon.ps1`.

## Limitações

O Windows não entrega eventos de teclado/mouse de janelas executadas como administrador para processos comuns. Execute o GhostPad como administrador se precisar.

## Licença

[MIT](../../LICENSE)
