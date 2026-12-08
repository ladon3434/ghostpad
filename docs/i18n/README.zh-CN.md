# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · **简体中文** · [繁體中文](README.zh-TW.md)

![GhostPad 预览](../preview.png)

一款面向游戏单手键盘（Razer Tartarus V2 及任意自定义坐标键位设备）的极简 Windows 悬浮键位提示工具。使用纯 C++20 + WinAPI + Direct2D / DirectWrite 编写，零外部依赖，单一便携式 `.exe`（约 257 KB）。

## 功能特性

- **置顶点击穿透（Click-through）悬浮层** — 半透明磨砂 HUD，不抢占窗口焦点，鼠标点击直接穿透至下方工作软件。
- **通用自由坐标 JSON 布局** — 在 `devices/*.json` 或配置文件中自由定义按键坐标（`x`、`y`、`w`、`h`、`shape`）。内置 `devices/tartarus-v2.json` 模板与 `profiles/unreal.json` 虚幻引擎预设。
- **实时热重载（Live Reload）** — 编辑保存 `config.json`、`devices/*.json` 或 `profiles/*.json` 后无需重启即可即时刷新界面。
- **多层键位（Main / Hypershift）** — 在主层每个按键右上角以紫色直接显示 Hypershift 功能并在触发时高亮；双击 `Alt+Alt`、使用 JSON 触发键或托盘菜单即可切换完整图层。
- **按活动窗口自动切换配置** — 根据当前前台进程（如 `UnrealEditor.exe`）自动切换配置，并支持「未匹配应用时隐藏」。
- **实时按键高亮** — 按下的单键、组合键及滚轮动作会在悬浮层上实时点亮。
- **鼠标拖动与缩放** — 在托盘菜单勾选「解锁位置」后可拖动移动、滚轮缩放（50%–200%），右键或按 `Esc` 锁定。
- **系统托盘与开机自启** — 左键切换显示/隐藏，右键切换配置、图层、不透明度及「随 Windows 启动」。

## 快捷键

| 操作 | 默认 |
| --- | --- |
| 显示 / 隐藏悬浮层 | `Esc+Esc`（双击 `Esc`，或左键点击托盘图标） |
| 切换按键层 | `Alt+Alt`（双击拇指 `Alt` 键） |
| 按住切换 Hypershift 层（使用自由触发键时） | 按住 `F13` |
| 移动 / 缩放 | 托盘 → **解锁位置** → 拖动 / 滚轮 → 右键或 `Esc` |

## 支持语言

托盘菜单自动跟随 Windows 显示语言：英语、俄语、乌克兰语、德语、法语、西班牙语、意大利语、葡萄牙语、波兰语、土耳其语、日语、韩语以及中文（简体和繁体）。其他语言回退至英语。

## 构建

需要安装带 **使用 C++ 的桌面开发** 工作负载的 Visual Studio 2022 或更高版本。

```cmd
build.cmd
```

输出文件：`build\ghostpad.exe`。图标 `res\ghostpad.ico` 由 `tools\make-icon.ps1` 生成。

## 限制

Windows 不会将管理员权限窗口的键盘/鼠标钩子事件传递给普通权限进程。如需在管理员窗口中实时高亮或触发双击快捷键，请以管理员身份运行 GhostPad。

## 许可证

[MIT](../../LICENSE)
