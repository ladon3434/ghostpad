# GhostPad

[![Build](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml/badge.svg)](https://github.com/ladon3434/ghostpad/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](../../LICENSE)

[English](../../README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [Deutsch](README.de.md) · [Français](README.fr.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Polski](README.pl.md) · **Türkçe** · [日本語](README.ja.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

![GhostPad Önizleme](../preview.png)

Oyun tuş takımları (Razer Tartarus V2 ve serbest koordinatlı herhangi bir özel tuş takımı) için minimalist bir Windows HUD katmanı. Saf C++20, WinAPI, Direct2D ve DirectWrite ile yazılmıştır — harici bağımlılığı olmayan tek taşınabilir `.exe` (~257 KB).

## Özellikler

- **Her zaman üstte (click-through) HUD** — odak çalmayan ve fare tıklamalarını doğrudan aktif uygulamaya geçiren yarı saydam katman.
- **Evrensel serbest koordinatlı JSON geometrisi** — tuş koordinatlarını (`x`, `y`, `w`, `h`, `shape`) `devices/*.json` içinde veya doğrudan profilde tanımlayın. Hazır `devices/tartarus-v2.json` şablonu ve `profiles/unreal.json` profiliyle gelir.
- **Canlı Yenileme (Live Reload)** — `config.json`, `devices/*.json` veya `profiles/*.json` dosyalarını düzenleyip kaydettiğinizde katman anında güncellenir.
- **Çoklu katmanlar (Main / Hypershift)** — Hypershift etiketleri tuşların sağ üst köşesinde mor renkte görünür ve tetiklendiğinde parlar; tam katmanı `Alt+Alt` çift basışı, JSON tetikleyicisi veya tepsi menüsüyle değiştirebilirsiniz.
- **Aktif pencereye göre otomatik profil değişimi** — ön plandaki programa göre (`UnrealEditor.exe` vb.) profili otomatik seçer; isteğe bağlı «Eşleşmeyen uygulamalarda gizle» modu vardır.
- **Gerçek zamanlı tuş vurgulama** — basılan tuşlar, kısayollar ve tekerlek hareketleri katmanda anlık olarak parlar.
- **Fare ile taşıma ve ölçekleme** — tepsiden «Konumu Aç» seçeneğini etkinleştirip sürükleyin, tekerlekle ölçekleyin (%50–%200), sağ tık veya `Esc` ile kilitleyin.
- **Sistem tepsisi ve otomatik başlatma** — sol tık gizle/göster, sağ tık profiller, katmanlar, opaklık ve «Windows ile başlat» menüsünü açar.

## Kontroller

| İşlem | Varsayılan |
| --- | --- |
| Katmanı göster / gizle | `Esc+Esc` (`Esc` çift basış veya tepsi simgesine sol tık) |
| Katman değiştir | `Alt+Alt` (başparmak `Alt` tuşuna çift basış) |
| Hypershift katmanını basılı tut (serbest tetikleyici) | `F13` basılı tut |
| Taşı / ölçekle | Tepsi → **Konumu Aç** → sürükle / tekerlek → sağ tık veya `Esc` |

## Diller

Menü Windows görüntüleme dilini otomatik olarak takip eder: İngilizce, Rusça, Ukraynaca, Almanca, Fransızca, İspanyolca, İtalyanca, Portekizce, Lehçe, Türkçe, Japonca, Korece ve Çince (Basitleştirilmiş ve Geleneksel). Diğer diller İngilizce kullanır.

## Derleme

**C++ ile masaüstü geliştirme** iş yüküne sahip Visual Studio 2022 veya üzeri gerekir.

```cmd
build.cmd
```

Çıktı: `build\ghostpad.exe`. Simge `res\ghostpad.ico`, `tools\make-icon.ps1` ile oluşturulur.

## Sınırlamalar

Windows, yönetici yetkisiyle çalışan pencerelerden gelen klavye/fare olaylarını normal işlemlere iletmez. Gerekirse GhostPad’i yönetici olarak çalıştırın.

## Lisans

[MIT](../../LICENSE)
