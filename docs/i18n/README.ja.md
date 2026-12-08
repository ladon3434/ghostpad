# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · **日本語** · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![GhostPad プレビュー](../preview.png)

ゲーミングキーパッド（Razer Tartarus V2 や任意の自由座標キーパッド）向けのミニマリストな Windows 用 HUD オーバーレイです。外部ライブラリ不要の純粋な C++20 + WinAPI + Direct2D / DirectWrite で書かれており、単体のポータブル `.exe`（約 257 KB）として動作します。

## 機能

- **常に最前面・クリックスルー HUD** — フォーカスを奪わず、マウスクリックを下の作業ウィンドウへそのまま透過する半透明オーバーレイです。
- **自由座標 JSON ジオメトリ** — `devices/*.json` またはプロファイル内で任意のキー配置（`x`, `y`, `w`, `h`, `shape`）を定義可能。`devices/tartarus-v2.json` と `profiles/unreal.json` を同梱しています。
- **ライブ再読み込み（Live Reload）** — `config.json`、`devices/*.json`、`profiles/*.json` を保存すると再起動なしで即座に反映されます。
- **マルチレイヤー（Main / Hypershift）** — 各キーの右上に Hypershift の割り当てを紫色で表示し、入力時に発光します。`Alt+Alt` のダブルタップ、JSON トリガー、またはトレイメニューでレイヤー全体も切り替えられます。
- **アクティブアプリによる自動プロファイル切替** — 最前面の実行ファイル（`UnrealEditor.exe` など）に応じて自動切替し、「対象外アプリでは非表示」にも対応します。
- **リアルタイムキーハイライト** — 押下中のキー、ショートカット、ホイール回転を HUD 上でリアルタイムに点灯表示します。
- **マウスでの移動と拡大縮小** — トレイメニューの「位置のロック解除」でドラッグ移動・ホイール拡大縮小（50%〜200%）、右クリックまたは `Esc` で固定できます。
- **タスクトレイ常駐 & 自動起動** — 左クリックで表示/非表示、右クリックでプロファイル・レイヤー・不透明度・「Windows の起動時に実行」を操作できます。

## 操作

| 操作 | デフォルト |
| --- | --- |
| オーバーレイの表示 / 非表示 | `Esc+Esc`（`Esc` ダブルタップ、またはトレイアイコン左クリック） |
| レイヤー切替 | `Alt+Alt`（親指ボタン `Alt` のダブルタップ） |
| Hypershift レイヤーをホールド（自由トリガー時） | `F13` を長押し |
| 移動 / サイズ変更 | トレイ → **位置のロック解除** → ドラッグ / ホイール → 右クリックまたは `Esc` |

## 対応言語

トレイメニューは Windows の表示言語に自動で従います：英語、ロシア語、ウクライナ語、ドイツ語、フランス語、スペイン語、イタリア語、ポルトガル語、ポーランド語、トルコ語、日本語、韓国語、中国語（簡体字・繁体字）。その他の言語では英語が表示されます。

## ビルド

**C++ によるデスクトップ開発** ワークロードを含む Visual Studio 2022 以降が必要です。

```cmd
build.cmd
```

出力：`build\ghostpad.exe`。アイコン `res\ghostpad.ico` は `tools\make-icon.ps1` で生成されます。

## 制限事項

Windows は管理者権限で実行されているウィンドウからのキーボード/マウスイベントを通常プロセスへ渡しません。管理者権限アプリ上でハイライト等を使う場合は、GhostPad も管理者として実行してください。

## ライセンス

[MIT](../../LICENSE)
