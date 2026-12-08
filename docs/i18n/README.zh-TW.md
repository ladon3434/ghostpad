# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · **繁體中文**

![GhostPad 預覽](../preview.png)

一款專為遊戲單手鍵盤（Razer Tartarus V2 與任意自訂座標鍵位裝置）打造的極簡 Windows 懸浮鍵位提示工具。採用純 C++20 + WinAPI + Direct2D / DirectWrite 編寫，零外部相依，單一可攜式 `.exe`（約 257 KB）。

## 功能特色

- **置頂點擊穿透（Click-through）懸浮層** — 半透明 HUD，不搶佔視窗焦點，滑鼠點擊直接穿透至下方工作視窗。
- **通用自由座標 JSON 幾何** — 在 `devices/*.json` 或設定檔中自由定義按鍵座標（`x`、`y`、`w`、`h`、`shape`）。內建 `devices/tartarus-v2.json` 範本與 `profiles/unreal.json` Unreal Engine 預設配置。
- **即時重新載入（Live Reload）** — 編輯儲存 `config.json`、`devices/*.json` 或 `profiles/*.json` 後無需重啟即可立即更新畫面。
- **多按鍵層（Main / Hypershift）** — 在主層每個按鍵右上角以紫色直接顯示 Hypershift 功能並於觸發時高亮；連按兩下 `Alt+Alt`、使用 JSON 觸發鍵或系統匣選單即可切換完整按鍵層。
- **依使用中視窗自動切換設定檔** — 依據目前前景程式（如 `UnrealEditor.exe`）自動切換設定檔，並支援「未符合應用程式時隱藏」。
- **即時按鍵高亮** — 按下的單鍵、組合鍵與滾輪操作皆會在懸浮層上即時發亮。
- **滑鼠拖曳與縮放** — 在系統匣選單勾選「解鎖位置」後可拖曳移動、滾輪縮放（50%–200%），右鍵或按 `Esc` 鎖定。
- **系統匣與開機自動啟動** — 左鍵顯示/隱藏，右鍵可切換設定檔、按鍵層、不透明度及「隨 Windows 啟動」。

## 操作方式

| 動作 | 預設 |
| --- | --- |
| 顯示 / 隱藏懸浮層 | `Esc+Esc`（連按兩下 `Esc`，或左鍵點擊系統匣圖示） |
| 切換按鍵層 | `Alt+Alt`（連按兩下拇指 `Alt` 鍵） |
| 按住切換 Hypershift 層（使用自由觸發鍵時） | 按住 `F13` |
| 移動 / 縮放 | 系統匣 → **解鎖位置** → 拖曳 / 滾輪 → 右鍵或 `Esc` |

## 支援語言

系統匣選單自動跟隨 Windows 顯示語言：英文、俄文、烏克蘭文、德文、法文、西班牙文、義大利文、葡萄牙文、波蘭文、土耳其文、日文、韓文以及中文（簡體與繁體）。其餘語言會回退至英文。

## 建置

需要安裝具備 **使用 C++ 的桌面開發** 工作負載的 Visual Studio 2022 或更新版本。

```cmd
build.cmd
```

輸出檔案：`build\ghostpad.exe`。圖示 `res\ghostpad.ico` 由 `tools\make-icon.ps1` 產生。

## 限制

Windows 不會將系統管理員權限視窗的鍵盤/滑鼠事件傳遞給一般權限處理程序。如需在管理員視窗中即時高亮或觸發雙擊快捷鍵，請以系統管理員身分執行 GhostPad。

## 授權

[MIT](../../LICENSE)
