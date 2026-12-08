# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![GhostPad 미리보기](../preview.png)

게이밍 키패드(Razer Tartarus V2 및 자유 좌표 커스텀 키패드)를 위한 미니멀리스트 Windows HUD 오버레이입니다. 외부 라이브러리 없이 순수 C++20 + WinAPI + Direct2D / DirectWrite로 작성되었으며, 단일 포터블 `.exe`(~257 KB)로 동작합니다.

## 기능

- **항상 위 클릭 통과(click-through) HUD** — 포커스를 빼앗지 않고 마우스 클릭이 아래 앱으로 그대로 전달되는 반투명 오버레이입니다.
- **자유 좌표 JSON 지오메트리** — `devices/*.json` 또는 프로필 내부에서 자유롭게 키 배치(`x`, `y`, `w`, `h`, `shape`)를 정의할 수 있습니다. `devices/tartarus-v2.json`과 `profiles/unreal.json` 프리셋이 포함됩니다.
- **실시간 다시 불러오기(Live Reload)** — `config.json`, `devices/*.json`, `profiles/*.json`을 저장하면 재시작 없이 즉시 반영됩니다.
- **멀티 레이어(Main / Hypershift)** — 각 키 오른쪽 상단에 Hypershift 기능을 보라색으로 표시하며 입력 시 강조됩니다. `Alt+Alt` 두 번 누르기, JSON 트리거 또는 트레이 메뉴로 전체 레이어를 전환할 수 있습니다.
- **활성 창 자동 프로필 전환** — 현재 포커스된 실행 파일(`UnrealEditor.exe` 등)에 따라 자동 전환하며, 「일치하지 않는 앱에서 숨기기」 옵션을 지원합니다.
- **실시간 키 강조 표시** — 누른 키, 단축키 조합, 마우스 휠 동작이 HUD에 즉시 표시됩니다.
- **마우스 이동 및 크기 조절** — 트레이의 「위치 잠금 해제」로 드래그 이동, 휠로 크기 조절(50%–200%), 우클릭 또는 `Esc`로 잠금할 수 있습니다.
- **시스템 트레이 및 자동 실행** — 좌클릭으로 표시/숨기기, 우클릭으로 프로필, 레이어, 투명도 및 「Windows 시작 시 실행」을 제어합니다.

## 조작

| 동작 | 기본값 |
| --- | --- |
| 오버레이 표시 / 숨기기 | `Esc+Esc` (`Esc` 두 번 누르기 또는 트레이 아이콘 좌클릭) |
| 레이어 전환 | `Alt+Alt` (엄지 `Alt` 버튼 두 번 누르기) |
| Hypershift 레이어 홀드 (자유 트리거 시) | `F13` 길게 누르기 |
| 이동 / 크기 조절 | 트레이 → **위치 잠금 해제** → 드래그 / 휠 → 우클릭 또는 `Esc` |

## 지원 언어

트레이 메뉴는 Windows 표시 언어를 자동으로 따릅니다: 영어, 러시아어, 우크라이나어, 독일어, 프랑스어, 스페인어, 이탈리아어, 포르투갈어, 폴란드어, 튀르키예어, 일본어, 한국어, 중국어(간체 및 번체). 그 외 언어는 영어로 표시됩니다.

## 빌드

**C++를 사용한 데스크톱 개발** 워크로드가 포함된 Visual Studio 2022 이상이 필요합니다.

```cmd
build.cmd
```

결과물: `build\ghostpad.exe`. 아이콘 `res\ghostpad.ico`는 `tools\make-icon.ps1`로 생성됩니다.

## 제한 사항

Windows는 관리자 권한 창에서 발생하는 키보드/마우스 이벤트를 일반 프로세스로 전달하지 않습니다. 필요한 경우 GhostPad를 관리자 권한으로 실행하세요.

## 라이선스

[MIT](../../LICENSE)
