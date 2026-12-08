#pragma once

#include "model.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

namespace gp {

struct LayerPillHit {
    size_t layerIndex = 0;
    D2D1_RECT_F rect{}; // in logical DIPs
};

struct RenderInput {
    const Profile* profile = nullptr;
    size_t activeLayer = 0;
    float scale = 1.0f;
    float opacity = 0.86f;
    UINT dpi = 96;
    bool showKeyIds = true;
    bool showSecondaryLayer = true;
    bool unlocked = false;
    const wchar_t* unlockHint = L"Drag to move \u00B7 Scroll to resize \u00B7 Right-click to lock";
    const std::unordered_map<std::string, float>* highlights = nullptr;          // keyId -> 0..1 intensity
    const std::unordered_map<std::string, float>* secondaryHighlights = nullptr; // keyId -> 0..1 intensity (secondary accent)
};

class OverlayRenderer {
public:
    ~OverlayRenderer() { shutdown(); }

    bool init() {
        HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2dFactory_);
        if (FAILED(hr)) return false;

        hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                 reinterpret_cast<IUnknown**>(&dwriteFactory_));
        if (FAILED(hr)) return false;

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f,
            D2D1_RENDER_TARGET_USAGE_NONE,
            D2D1_FEATURE_LEVEL_DEFAULT);

        hr = d2dFactory_->CreateDCRenderTarget(&props, &rt_);
        if (FAILED(hr)) return false;
        rt_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

        hr = rt_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush_);
        if (FAILED(hr)) return false;

        D2D1_STROKE_STYLE_PROPERTIES dashProps = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
            D2D1_LINE_JOIN_ROUND, 10.0f, D2D1_DASH_STYLE_DASH, 0.0f);
        d2dFactory_->CreateStrokeStyle(&dashProps, nullptr, 0, &dashStroke_);

        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.0f, DWRITE_TEXT_ALIGNMENT_LEADING, &fmtTitle_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 10.5f, DWRITE_TEXT_ALIGNMENT_CENTER, &fmtPill_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.5f, DWRITE_TEXT_ALIGNMENT_CENTER, &fmtLabel_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 10.5f, DWRITE_TEXT_ALIGNMENT_CENTER, &fmtLabelSmall_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_REGULAR, 9.2f, DWRITE_TEXT_ALIGNMENT_CENTER, &fmtSub_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 8.2f, DWRITE_TEXT_ALIGNMENT_LEADING, &fmtBadge_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 8.4f, DWRITE_TEXT_ALIGNMENT_TRAILING, &fmtSecondary_);
        createTextFormat(L"Segoe UI", DWRITE_FONT_WEIGHT_MEDIUM, 10.0f, DWRITE_TEXT_ALIGNMENT_CENTER, &fmtBanner_);

        return fmtTitle_ && fmtPill_ && fmtLabel_ && fmtLabelSmall_ && fmtSub_ && fmtBadge_ && fmtSecondary_ && fmtBanner_;
    }

    void shutdown() {
        releaseBitmap();
        safeRelease(fmtBanner_);
        safeRelease(fmtSecondary_);
        safeRelease(fmtBadge_);
        safeRelease(fmtSub_);
        safeRelease(fmtLabelSmall_);
        safeRelease(fmtLabel_);
        safeRelease(fmtPill_);
        safeRelease(fmtTitle_);
        safeRelease(dashStroke_);
        safeRelease(brush_);
        safeRelease(rt_);
        safeRelease(dwriteFactory_);
        safeRelease(d2dFactory_);
    }

    bool render(HWND hwnd, const RenderInput& in, POINT pos, SIZE* outSize = nullptr) {
        SIZE sz{};
        if (!renderToDib(in, &sz)) return false;

        HDC screenDC = GetDC(nullptr);
        POINT ptSrc{0, 0};
        BLENDFUNCTION bf{};
        bf.BlendOp = AC_SRC_OVER;
        bf.SourceConstantAlpha = static_cast<BYTE>(std::clamp(in.opacity, 0.25f, 1.0f) * 255.0f);
        bf.AlphaFormat = AC_SRC_ALPHA;

        BOOL ok = UpdateLayeredWindow(hwnd, screenDC, &pos, &sz, memDC_, &ptSrc, 0, &bf, ULW_ALPHA);
        ReleaseDC(nullptr, screenDC);

        if (outSize) *outSize = sz;
        return ok != FALSE;
    }

    bool renderToDib(const RenderInput& in, SIZE* outSize = nullptr, const uint32_t** outBgra = nullptr) {
        if (!rt_ || !in.profile || in.profile->device.keys.empty()) return false;

        const Device& dev = in.profile->device;
        const float totalScale = std::clamp(in.scale, 0.5f, 2.0f) * (static_cast<float>(in.dpi) / 96.0f);

        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
        for (const KeyGeom& k : dev.keys) {
            minX = std::min(minX, k.x);
            minY = std::min(minY, k.y);
            maxX = std::max(maxX, k.x + k.w);
            maxY = std::max(maxY, k.y + k.h);
        }

        const float headerH = 34.0f;
        const float footerH = in.unlocked ? 24.0f : 0.0f;
        const float pad = dev.padding;
        const float logicalW = std::max(260.0f, (maxX - minX) * dev.unit + pad * 2.0f);
        const float logicalH = headerH + (maxY - minY) * dev.unit + pad * 2.0f + footerH;

        const int physW = std::max(1, static_cast<int>(std::ceil(logicalW * totalScale)));
        const int physH = std::max(1, static_cast<int>(std::ceil(logicalH * totalScale)));

        if (!ensureBitmap(physW, physH)) return false;

        RECT rc{0, 0, physW, physH};
        if (FAILED(rt_->BindDC(memDC_, &rc))) return false;
        rt_->SetDpi(96.0f * totalScale, 96.0f * totalScale);

        const size_t layerIdx = in.activeLayer < in.profile->layers.size() ? in.activeLayer : 0;
        const Layer& layer = in.profile->layers[layerIdx];
        const Color accent = layer.accent.hasColor ? layer.accent : Color{0.22f, 0.74f, 0.97f, 1.0f, true};

        const Layer* secondaryLayer = nullptr;
        Color secAccent{0.75f, 0.52f, 0.99f, 1.0f, true};
        if (in.showSecondaryLayer && layerIdx == 0 && in.profile->layers.size() >= 2) {
            secondaryLayer = &in.profile->layers[1];
            if (secondaryLayer->accent.hasColor) secAccent = secondaryLayer->accent;
        }

        layerPills_.clear();
        lastTotalScale_ = totalScale;

        rt_->BeginDraw();
        rt_->Clear(D2D1::ColorF(0, 0, 0, 0));

        // Outer glass panel
        const D2D1_ROUNDED_RECT panelRect = D2D1::RoundedRect(
            D2D1::RectF(1.0f, 1.0f, logicalW - 1.0f, logicalH - 1.0f), 14.0f, 14.0f);
        brush_->SetColor(D2D1::ColorF(0.055f, 0.070f, 0.098f, 0.92f));
        rt_->FillRoundedRectangle(panelRect, brush_);

        // Subtle header divider & highlight
        brush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.045f));
        rt_->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(2.0f, 2.0f, logicalW - 2.0f, headerH), 13.0f, 13.0f), brush_);

        brush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f));
        rt_->DrawLine(D2D1::Point2F(12.0f, headerH), D2D1::Point2F(logicalW - 12.0f, headerH), brush_, 1.0f);

        // Accent dot + Profile title
        brush_->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, 0.95f));
        rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pad + 4.0f, headerH * 0.5f + 0.5f), 4.2f, 4.2f), brush_);

        // Layer pills on right side of header
        float pillRight = logicalW - pad;
        for (size_t i = in.profile->layers.size(); i-- > 0;) {
            const Layer& l = in.profile->layers[i];
            float tw = measureTextWidth(l.name, fmtPill_);
            float pw = std::clamp(tw + 18.0f, 44.0f, 130.0f);
            float ph = 20.0f;
            float px = pillRight - pw;
            float py = (headerH - ph) * 0.5f + 0.5f;
            D2D1_RECT_F pr = D2D1::RectF(px, py, px + pw, py + ph);
            D2D1_ROUNDED_RECT prr = D2D1::RoundedRect(pr, 9.5f, 9.5f);

            const bool active = (i == layerIdx);
            const Color la = l.accent.hasColor ? l.accent : accent;
            if (active) {
                brush_->SetColor(D2D1::ColorF(la.r, la.g, la.b, 0.24f));
                rt_->FillRoundedRectangle(prr, brush_);
                brush_->SetColor(D2D1::ColorF(la.r, la.g, la.b, 0.85f));
                rt_->DrawRoundedRectangle(prr, brush_, 1.15f);
                brush_->SetColor(D2D1::ColorF(0.97f, 0.98f, 1.0f, 1.0f));
            } else {
                brush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.05f));
                rt_->FillRoundedRectangle(prr, brush_);
                brush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f));
                rt_->DrawRoundedRectangle(prr, brush_, 0.9f);
                brush_->SetColor(D2D1::ColorF(0.68f, 0.74f, 0.82f, 0.88f));
            }
            rt_->DrawText(l.name.c_str(), static_cast<UINT32>(l.name.size()), fmtPill_, pr, brush_,
                          D2D1_DRAW_TEXT_OPTIONS_CLIP);

            layerPills_.push_back({i, pr});
            pillRight = px - 6.0f;
        }

        // Profile name text
        float titleLeft = pad + 14.0f;
        float titleRight = std::max(titleLeft + 40.0f, pillRight - 6.0f);
        brush_->SetColor(D2D1::ColorF(0.94f, 0.96f, 0.99f, 0.96f));
        rt_->DrawText(in.profile->name.c_str(), static_cast<UINT32>(in.profile->name.size()), fmtTitle_,
                      D2D1::RectF(titleLeft, 1.0f, titleRight, headerH), brush_,
                      D2D1_DRAW_TEXT_OPTIONS_CLIP);

        // Keycaps
        const float gap = dev.gap;
        for (const KeyGeom& k : dev.keys) {
            const float kx = pad + (k.x - minX) * dev.unit + gap * 0.5f;
            const float ky = headerH + pad + (k.y - minY) * dev.unit + gap * 0.5f;
            const float kw = std::max(14.0f, k.w * dev.unit - gap);
            const float kh = std::max(14.0f, k.h * dev.unit - gap);
            const D2D1_RECT_F kr = D2D1::RectF(kx, ky, kx + kw, ky + kh);

            float radius = 8.0f;
            switch (k.shape) {
            case KeyShape::Round:  radius = std::min(kw, kh) * 0.46f; break;
            case KeyShape::Pill:   radius = std::min(kw, kh) * 0.48f; break;
            case KeyShape::Paddle: radius = 10.0f; break;
            case KeyShape::Rect:   radius = std::min(8.0f, std::min(kw, kh) * 0.24f); break;
            }
            const D2D1_ROUNDED_RECT krr = D2D1::RoundedRect(kr, radius, radius);

            const auto bindIt = layer.keys.find(k.id);
            const KeyBind* bind = (bindIt != layer.keys.end()) ? &bindIt->second : nullptr;

            const KeyBind* secBind = nullptr;
            if (secondaryLayer) {
                auto sit = secondaryLayer->keys.find(k.id);
                if (sit != secondaryLayer->keys.end() && !sit->second.label.empty()) {
                    if (!bind || sit->second.label != bind->label) {
                        secBind = &sit->second;
                    }
                }
            }

            float glow = 0.0f;
            if (in.highlights) {
                auto hi = in.highlights->find(k.id);
                if (hi != in.highlights->end()) glow = std::clamp(hi->second, 0.0f, 1.0f);
            }
            float secGlow = 0.0f;
            if (in.secondaryHighlights) {
                auto shi = in.secondaryHighlights->find(k.id);
                if (shi != in.secondaryHighlights->end()) secGlow = std::clamp(shi->second, 0.0f, 1.0f);
            }

            if (!bind) {
                // Unbound ghost key silhouette
                brush_->SetColor(D2D1::ColorF(0.10f, 0.12f, 0.16f, 0.58f));
                rt_->FillRoundedRectangle(krr, brush_);
                brush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f));
                rt_->DrawRoundedRectangle(krr, brush_, 1.0f);
                if (in.showKeyIds && !k.badge.empty()) {
                    brush_->SetColor(D2D1::ColorF(0.55f, 0.62f, 0.72f, 0.42f));
                    rt_->DrawText(k.badge.c_str(), static_cast<UINT32>(k.badge.size()), fmtBadge_,
                                  D2D1::RectF(kx + 5.0f, ky + 3.0f, kx + kw - 4.0f, ky + 15.0f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                continue;
            }

            const float activeGlow = std::max(glow, secGlow);
            const Color baseKc = bind->color.hasColor ? bind->color : accent;
            const Color kc = (secGlow > glow) ? secAccent : baseKc;

            // Fill blended with Chroma color + highlight glow (softened for very bright colors to keep white text crisp)
            const float luma = 0.299f * kc.r + 0.587f * kc.g + 0.114f * kc.b;
            const float maxGlowTint = (luma > 0.75f) ? 0.28f : 0.42f;
            const float tint = 0.13f + maxGlowTint * activeGlow;
            const float baseR = 0.10f, baseG = 0.125f, baseB = 0.165f;
            const float fr = baseR * (1.0f - tint) + kc.r * tint;
            const float fg = baseG * (1.0f - tint) + kc.g * tint;
            const float fb = baseB * (1.0f - tint) + kc.b * tint;

            brush_->SetColor(D2D1::ColorF(fr, fg, fb, 0.90f + 0.10f * activeGlow));
            rt_->FillRoundedRectangle(krr, brush_);

            // Crisp border (brightens strongly when pressed)
            const float borderAlpha = 0.52f + 0.48f * activeGlow;
            const float borderWidth = 1.15f + 1.15f * activeGlow;
            brush_->SetColor(D2D1::ColorF(
                kc.r * (1.0f - 0.25f * activeGlow) + 0.25f * activeGlow,
                kc.g * (1.0f - 0.25f * activeGlow) + 0.25f * activeGlow,
                kc.b * (1.0f - 0.25f * activeGlow) + 0.25f * activeGlow,
                borderAlpha));
            rt_->DrawRoundedRectangle(krr, brush_, borderWidth);

            // Subtle top accent bar for normal rect/paddle keys
            if (k.shape == KeyShape::Rect || k.shape == KeyShape::Paddle) {
                brush_->SetColor(D2D1::ColorF(kc.r, kc.g, kc.b, 0.75f + 0.25f * activeGlow));
                const float barInset = std::min(12.0f, kw * 0.20f);
                rt_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(kx + barInset, ky + 1.2f, kx + kw - barInset, ky + 3.4f), 1.0f, 1.0f),
                    brush_);
            }

            // Text layout inside keycap
            const bool compactPill = (kh < 32.0f);
            if (compactPill) {
                // Single-line compact layout (e.g. scroll wheel pills)
                float leftPad = 5.0f;
                if (in.showKeyIds && !k.badge.empty()) {
                    brush_->SetColor(D2D1::ColorF(kc.r, kc.g, kc.b, 0.85f));
                    rt_->DrawText(k.badge.c_str(), static_cast<UINT32>(k.badge.size()), fmtBadge_,
                                  D2D1::RectF(kx + 6.0f, ky, kx + 18.0f, ky + kh), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    leftPad = 14.0f;
                }
                brush_->SetColor(D2D1::ColorF(0.96f, 0.98f, 1.0f, 0.98f));
                rt_->DrawText(bind->label.c_str(), static_cast<UINT32>(bind->label.size()), fmtLabelSmall_,
                              D2D1::RectF(kx + leftPad, ky, kx + kw - 5.0f, ky + kh), brush_,
                              D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                // Standard keycap: optional top-left badge, optional top-right Hypershift label, centered label, optional bottom sub
                const bool showSecOnKey = (secBind != nullptr && kh >= 46.0f && kw >= 46.0f);

                if (in.showKeyIds && !k.badge.empty()) {
                    brush_->SetColor(D2D1::ColorF(0.75f, 0.82f, 0.90f, 0.56f + 0.30f * activeGlow));
                    rt_->DrawText(k.badge.c_str(), static_cast<UINT32>(k.badge.size()), fmtBadge_,
                                  D2D1::RectF(kx + 5.0f, ky + 4.0f, kx + 22.0f, ky + 16.0f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }

                if (showSecOnKey) {
                    const float leftSec = (in.showKeyIds && !k.badge.empty()) ? (kx + 18.0f) : (kx + 5.0f);
                    brush_->SetColor(D2D1::ColorF(
                        secAccent.r * (1.0f - 0.35f * secGlow) + 0.35f * secGlow,
                        secAccent.g * (1.0f - 0.35f * secGlow) + 0.35f * secGlow,
                        secAccent.b * (1.0f - 0.35f * secGlow) + 0.35f * secGlow,
                        0.88f + 0.12f * secGlow));
                    rt_->DrawText(secBind->label.c_str(), static_cast<UINT32>(secBind->label.size()), fmtSecondary_,
                                  D2D1::RectF(leftSec, ky + 4.0f, kx + kw - 4.5f, ky + 16.5f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }

                const bool hasSub = !bind->sub.empty() && kh >= 38.0f;
                IDWriteTextFormat* lblFmt = (kh < 48.0f || kw < 56.0f || bind->label.size() > 7)
                                                ? fmtLabelSmall_
                                                : fmtLabel_;

                brush_->SetColor(D2D1::ColorF(0.97f, 0.98f, 1.0f, 1.0f));
                if (hasSub) {
                    const float topOff = showSecOnKey ? 15.0f : ((kh >= 54.0f) ? 10.0f : 5.0f);
                    const float splitY = ky + kh * (showSecOnKey ? 0.67f : 0.62f);
                    rt_->DrawText(bind->label.c_str(), static_cast<UINT32>(bind->label.size()), lblFmt,
                                  D2D1::RectF(kx + 3.0f, ky + topOff, kx + kw - 3.0f, splitY + 3.0f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);

                    brush_->SetColor(D2D1::ColorF(0.78f, 0.84f, 0.92f, 0.78f + 0.22f * activeGlow));
                    rt_->DrawText(bind->sub.c_str(), static_cast<UINT32>(bind->sub.size()), fmtSub_,
                                  D2D1::RectF(kx + 3.0f, splitY - 1.0f, kx + kw - 3.0f, ky + kh - 2.5f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                } else {
                    const float topOff = showSecOnKey ? 14.0f : ((in.showKeyIds && kh >= 54.0f) ? 4.0f : 0.0f);
                    rt_->DrawText(bind->label.c_str(), static_cast<UINT32>(bind->label.size()), lblFmt,
                                  D2D1::RectF(kx + 3.0f, ky + topOff, kx + kw - 3.0f, ky + kh - 2.0f), brush_,
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            }
        }

        // Outer border (amber dashed when unlocked, subtle accent otherwise)
        if (in.unlocked) {
            brush_->SetColor(D2D1::ColorF(0.96f, 0.62f, 0.04f, 0.95f));
            rt_->DrawRoundedRectangle(panelRect, brush_, 1.8f, dashStroke_);

            const D2D1_RECT_F footRect = D2D1::RectF(pad, logicalH - footerH - 2.0f, logicalW - pad, logicalH - 4.0f);
            brush_->SetColor(D2D1::ColorF(0.96f, 0.62f, 0.04f, 0.16f));
            rt_->FillRoundedRectangle(D2D1::RoundedRect(footRect, 6.0f, 6.0f), brush_);
            brush_->SetColor(D2D1::ColorF(0.99f, 0.80f, 0.30f, 0.98f));
            if (in.unlockHint) {
                rt_->DrawText(in.unlockHint, static_cast<UINT32>(wcslen(in.unlockHint)), fmtBanner_,
                              footRect, brush_, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        } else {
            brush_->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, 0.32f));
            rt_->DrawRoundedRectangle(panelRect, brush_, 1.15f);
        }

        HRESULT hr = rt_->EndDraw();
        if (FAILED(hr)) return false;

        if (outSize) *outSize = SIZE{physW, physH};
        if (outBgra) *outBgra = dibBits_;
        return true;
    }

    int hitTestLayerPill(int clientX, int clientY) const {
        if (lastTotalScale_ <= 0.0f) return -1;
        const float lx = static_cast<float>(clientX) / lastTotalScale_;
        const float ly = static_cast<float>(clientY) / lastTotalScale_;
        for (const auto& p : layerPills_) {
            if (lx >= p.rect.left && lx <= p.rect.right && ly >= p.rect.top && ly <= p.rect.bottom) {
                return static_cast<int>(p.layerIndex);
            }
        }
        return -1;
    }

private:
    ID2D1Factory* d2dFactory_ = nullptr;
    IDWriteFactory* dwriteFactory_ = nullptr;
    ID2D1DCRenderTarget* rt_ = nullptr;
    ID2D1SolidColorBrush* brush_ = nullptr;
    ID2D1StrokeStyle* dashStroke_ = nullptr;

    IDWriteTextFormat* fmtTitle_ = nullptr;
    IDWriteTextFormat* fmtPill_ = nullptr;
    IDWriteTextFormat* fmtLabel_ = nullptr;
    IDWriteTextFormat* fmtLabelSmall_ = nullptr;
    IDWriteTextFormat* fmtSub_ = nullptr;
    IDWriteTextFormat* fmtBadge_ = nullptr;
    IDWriteTextFormat* fmtSecondary_ = nullptr;
    IDWriteTextFormat* fmtBanner_ = nullptr;

    HDC memDC_ = nullptr;
    HBITMAP dib_ = nullptr;
    HGDIOBJ oldBmp_ = nullptr;
    const uint32_t* dibBits_ = nullptr;
    int bmpW_ = 0;
    int bmpH_ = 0;

    float lastTotalScale_ = 1.0f;
    std::vector<LayerPillHit> layerPills_;

    template <typename T>
    static void safeRelease(T*& p) {
        if (p) { p->Release(); p = nullptr; }
    }

    void createTextFormat(const wchar_t* family,
                          DWRITE_FONT_WEIGHT weight,
                          float size,
                          DWRITE_TEXT_ALIGNMENT align,
                          IDWriteTextFormat** out) {
        if (FAILED(dwriteFactory_->CreateTextFormat(
                family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                size, L"en-us", out))) {
            return;
        }
        (*out)->SetTextAlignment(align);
        (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        (*out)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

        IDWriteInlineObject* ellipsis = nullptr;
        if (SUCCEEDED(dwriteFactory_->CreateEllipsisTrimmingSign(*out, &ellipsis))) {
            DWRITE_TRIMMING trim{};
            trim.granularity = DWRITE_TRIMMING_GRANULARITY_CHARACTER;
            (*out)->SetTrimming(&trim, ellipsis);
            ellipsis->Release();
        }
    }

    float measureTextWidth(const std::wstring& text, IDWriteTextFormat* fmt) const {
        if (!dwriteFactory_ || !fmt || text.empty()) return 0.0f;
        IDWriteTextLayout* layout = nullptr;
        if (FAILED(dwriteFactory_->CreateTextLayout(
                text.c_str(), static_cast<UINT32>(text.size()), fmt, 400.0f, 40.0f, &layout))) {
            return 0.0f;
        }
        DWRITE_TEXT_METRICS m{};
        layout->GetMetrics(&m);
        layout->Release();
        return m.widthIncludingTrailingWhitespace;
    }

    void releaseBitmap() {
        if (memDC_) {
            if (oldBmp_) SelectObject(memDC_, oldBmp_);
            DeleteDC(memDC_);
            memDC_ = nullptr;
            oldBmp_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
        }
        dibBits_ = nullptr;
        bmpW_ = bmpH_ = 0;
    }

    bool ensureBitmap(int w, int h) {
        if (memDC_ && dib_ && bmpW_ == w && bmpH_ == h) return true;
        releaseBitmap();

        HDC screenDC = GetDC(nullptr);
        memDC_ = CreateCompatibleDC(screenDC);
        ReleaseDC(nullptr, screenDC);
        if (!memDC_) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h; // top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        dib_ = CreateDIBSection(memDC_, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib_) {
            releaseBitmap();
            return false;
        }
        dibBits_ = static_cast<const uint32_t*>(bits);
        oldBmp_ = SelectObject(memDC_, dib_);
        bmpW_ = w;
        bmpH_ = h;
        return true;
    }
};

} // namespace gp
