#pragma once

#include "json.h"
#include "model.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

namespace gp {

inline std::wstring utf8ToWide(std::string_view s) {
    if (s.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), needed);
    return out;
}

inline std::string wideToUtf8(std::wstring_view s) {
    if (s.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

inline std::wstring toLowerWide(std::wstring_view s) {
    std::wstring out(s);
    if (!out.empty()) {
        CharLowerBuffW(out.data(), static_cast<DWORD>(out.size()));
    }
    return out;
}

inline bool parseHexColor(std::string_view sv, Color& out) {
    std::string s = trimAscii(sv);
    if (!s.empty() && s[0] == '#') s.erase(s.begin());
    if (s.size() != 6 && s.size() != 8) return false;
    auto hexByte = [&](size_t idx, uint8_t& b) -> bool {
        auto hd = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        int hi = hd(s[idx]);
        int lo = hd(s[idx + 1]);
        if (hi < 0 || lo < 0) return false;
        b = static_cast<uint8_t>((hi << 4) | lo);
        return true;
    };
    uint8_t r = 0, g = 0, b = 0, a = 255;
    if (!hexByte(0, r) || !hexByte(2, g) || !hexByte(4, b)) return false;
    if (s.size() == 8 && !hexByte(6, a)) return false;
    out.r = r / 255.0f;
    out.g = g / 255.0f;
    out.b = b / 255.0f;
    out.a = a / 255.0f;
    out.hasColor = true;
    return true;
}

inline bool readWholeFile(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart < 0 || sz.QuadPart > 8 * 1024 * 1024) {
        CloseHandle(h);
        return false;
    }
    out.resize(static_cast<size_t>(sz.QuadPart));
    DWORD total = 0;
    while (total < static_cast<DWORD>(sz.QuadPart)) {
        DWORD chunk = 0;
        if (!ReadFile(h, out.data() + total, static_cast<DWORD>(sz.QuadPart) - total, &chunk, nullptr) || chunk == 0) {
            CloseHandle(h);
            return false;
        }
        total += chunk;
    }
    CloseHandle(h);
    return true;
}

inline KeyShape parseShape(std::string_view s) {
    std::string low = toLowerAscii(s);
    if (low == "round" || low == "circle") return KeyShape::Round;
    if (low == "pill") return KeyShape::Pill;
    if (low == "paddle") return KeyShape::Paddle;
    return KeyShape::Rect;
}

inline bool parseDeviceJson(const Json& root, std::string_view id, Device& dev) {
    if (!root.isObject()) return false;
    dev.id = std::string(id);
    std::string nm = root.getString("name");
    dev.name = nm.empty() ? utf8ToWide(id) : utf8ToWide(nm);
    dev.unit = std::clamp(root.getFloat("unit", 68.0f), 28.0f, 160.0f);
    dev.gap = std::clamp(root.getFloat("gap", 6.0f), 0.0f, 24.0f);
    dev.padding = std::clamp(root.getFloat("padding", 14.0f), 4.0f, 48.0f);
    dev.keys.clear();

    const Json* keys = root.get("keys");
    if (!keys || !keys->isArray()) return false;
    for (const Json& k : keys->arr) {
        if (!k.isObject()) continue;
        std::string kid = k.getString("id");
        if (kid.empty()) continue;
        KeyGeom g;
        g.id = kid;
        const Json* badgeJson = k.get("badge");
        if (badgeJson && badgeJson->isString()) {
            g.badge = utf8ToWide(badgeJson->str);
        } else {
            g.badge = utf8ToWide(kid);
        }
        g.x = k.getFloat("x", 0.0f);
        g.y = k.getFloat("y", 0.0f);
        g.w = std::max(0.2f, k.getFloat("w", 1.0f));
        g.h = std::max(0.2f, k.getFloat("h", 1.0f));
        g.shape = parseShape(k.getString("shape", "rect"));
        dev.keys.push_back(std::move(g));
    }
    return !dev.keys.empty();
}

inline std::vector<std::wstring> listJsonFiles(const std::wstring& dir) {
    std::vector<std::wstring> files;
    WIN32_FIND_DATAW fd{};
    std::wstring pattern = dir + L"\\*.json";
    HANDLE h = FindFirstFileW(pattern.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return files;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            files.push_back(fd.cFileName);
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    std::sort(files.begin(), files.end());
    return files;
}

inline std::string stemUtf8(const std::wstring& filename) {
    size_t dot = filename.rfind(L'.');
    std::wstring stem = (dot == std::wstring::npos) ? filename : filename.substr(0, dot);
    return wideToUtf8(stem);
}

inline std::unordered_map<std::string, Device> loadDevices(const std::wstring& devicesDir) {
    std::unordered_map<std::string, Device> map;
    for (const auto& file : listJsonFiles(devicesDir)) {
        std::string raw;
        if (!readWholeFile(devicesDir + L"\\" + file, raw)) continue;
        Json root;
        if (!parseJson(raw, root)) continue;
        std::string id = stemUtf8(file);
        Device dev;
        if (parseDeviceJson(root, id, dev)) {
            map[toLowerAscii(id)] = std::move(dev);
        }
    }
    return map;
}

inline bool parseProfileJson(const Json& root,
                             std::string_view id,
                             const std::unordered_map<std::string, Device>& devices,
                             Profile& out) {
    if (!root.isObject()) return false;
    out.id = std::string(id);
    std::string nm = root.getString("name");
    out.name = nm.empty() ? utf8ToWide(id) : utf8ToWide(nm);
    out.deviceId = root.getString("device");

    // Resolve geometry: load referenced device first, then allow inline overrides/geometry
    bool hasGeom = false;
    if (!out.deviceId.empty()) {
        auto it = devices.find(toLowerAscii(out.deviceId));
        if (it != devices.end()) {
            out.device = it->second;
            hasGeom = true;
        }
    }
    if (root.get("keys") && root.get("keys")->isArray()) {
        Device inlineDev;
        if (parseDeviceJson(root, out.deviceId.empty() ? id : std::string_view(out.deviceId), inlineDev)) {
            out.device = std::move(inlineDev);
            hasGeom = true;
        }
    }
    if (!hasGeom && !devices.empty()) {
        out.device = devices.begin()->second;
        hasGeom = true;
    }
    if (!hasGeom) return false;

    out.processes.clear();
    if (const Json* proc = root.get("process")) {
        if (proc->isString() && !proc->str.empty()) {
            out.processes.push_back(toLowerWide(utf8ToWide(proc->str)));
        } else if (proc->isArray()) {
            for (const Json& p : proc->arr) {
                if (p.isString() && !p.str.empty()) {
                    out.processes.push_back(toLowerWide(utf8ToWide(p.str)));
                }
            }
        }
    }

    out.defaultLayerId = root.getString("defaultLayer");
    out.layers.clear();
    if (const Json* layers = root.get("layers"); layers && layers->isArray()) {
        for (const Json& lj : layers->arr) {
            if (!lj.isObject()) continue;
            Layer layer;
            layer.id = lj.getString("id");
            std::string lname = lj.getString("name");
            if (layer.id.empty()) layer.id = lname.empty() ? "main" : toLowerAscii(lname);
            layer.name = lname.empty() ? utf8ToWide(layer.id) : utf8ToWide(lname);
            parseHexColor(lj.getString("accent"), layer.accent);
            std::string trig = lj.getString("trigger");
            if (!trig.empty()) layer.trigger = parseKeyCombo(trig);
            std::string mode = toLowerAscii(lj.getString("triggerMode", "hold"));
            layer.triggerHold = (mode != "toggle");

            if (const Json* km = lj.get("keys"); km && km->isObject()) {
                for (const auto& [kid, kv] : km->obj) {
                    if (!kv.isObject()) continue;
                    KeyBind kb;
                    kb.label = utf8ToWide(kv.getString("label"));
                    kb.sub = utf8ToWide(kv.getString("sub"));
                    std::string keySpec = kv.getString("key");
                    if (!keySpec.empty()) kb.combo = parseKeyCombo(keySpec);
                    parseHexColor(kv.getString("color"), kb.color);
                    layer.keys[kid] = std::move(kb);
                }
            }
            out.layers.push_back(std::move(layer));
        }
    }

    if (out.layers.empty()) {
        Layer fallback;
        fallback.id = "main";
        fallback.name = L"Main";
        out.layers.push_back(std::move(fallback));
    }
    if (out.defaultLayerId.empty()) {
        out.defaultLayerId = out.layers[0].id;
    }
    return true;
}

inline std::vector<Profile> loadProfiles(const std::wstring& profilesDir,
                                         const std::unordered_map<std::string, Device>& devices) {
    std::vector<Profile> list;
    for (const auto& file : listJsonFiles(profilesDir)) {
        std::string raw;
        if (!readWholeFile(profilesDir + L"\\" + file, raw)) continue;
        Json root;
        if (!parseJson(raw, root)) continue;
        Profile p;
        if (parseProfileJson(root, stemUtf8(file), devices, p)) {
            list.push_back(std::move(p));
        }
    }
    return list;
}

inline Config loadConfig(const std::wstring& configPath) {
    Config cfg;
    std::string raw;
    if (readWholeFile(configPath, raw)) {
        Json root;
        if (parseJson(raw, root) && root.isObject()) {
            if (const Json* v = root.get("toggleHotkey"); v && v->isString()) cfg.toggleHotkeyStr = v->str;
            if (const Json* v = root.get("layerHotkey"); v && v->isString()) cfg.layerHotkeyStr = v->str;
            if (const Json* v = root.get("defaultProfile"); v && v->isString()) cfg.defaultProfile = utf8ToWide(v->str);
            if (const Json* v = root.get("opacity"); v && v->isNumber()) {
                cfg.hasOpacity = true;
                cfg.opacity = std::clamp(static_cast<float>(v->number), 0.25f, 1.0f);
            }
            if (const Json* v = root.get("scale"); v && v->isNumber()) {
                cfg.hasScale = true;
                cfg.scale = std::clamp(static_cast<float>(v->number), 0.5f, 2.0f);
            }
            if (const Json* v = root.get("autoSwitch"); v && v->isBool()) {
                cfg.hasAutoSwitch = true;
                cfg.autoSwitch = v->boolean;
            }
            if (const Json* v = root.get("hideWhenNoMatch"); v && v->isBool()) {
                cfg.hasHideWhenNoMatch = true;
                cfg.hideWhenNoMatch = v->boolean;
            }
            if (const Json* v = root.get("highlightKeys"); v && v->isBool()) {
                cfg.hasHighlightKeys = true;
                cfg.highlightKeys = v->boolean;
            }
            if (const Json* v = root.get("showKeyIds"); v && v->isBool()) {
                cfg.hasShowKeyIds = true;
                cfg.showKeyIds = v->boolean;
            }
            if (const Json* v = root.get("showSecondaryLayer"); v && v->isBool()) {
                cfg.hasShowSecondaryLayer = true;
                cfg.showSecondaryLayer = v->boolean;
            }
        }
    }
    cfg.toggleHotkey = parseKeyCombo(cfg.toggleHotkeyStr);
    cfg.layerHotkey = parseKeyCombo(cfg.layerHotkeyStr);
    return cfg;
}

inline Device makeBuiltinTartarusDevice() {
    Device d;
    d.id = "tartarus-v2";
    d.name = L"Razer Tartarus V2";
    d.unit = 68.0f;
    d.gap = 6.0f;
    d.padding = 14.0f;
    auto add = [&](const char* id, float x, float y, float w = 1.0f, float h = 1.0f,
                   KeyShape s = KeyShape::Rect, const wchar_t* badge = nullptr) {
        KeyGeom g;
        g.id = id;
        g.badge = badge ? badge : utf8ToWide(id);
        g.x = x; g.y = y; g.w = w; g.h = h; g.shape = s;
        d.keys.push_back(std::move(g));
    };
    const char* gridIds[19] = {
        "01","02","03","04","05",
        "06","07","08","09","10",
        "11","12","13","14","15",
        "16","17","18","19"
    };
    for (int i = 0; i < 19; ++i) {
        add(gridIds[i], static_cast<float>(i % 5), static_cast<float>(i / 5));
    }
    add("wheel_up",    4.04f, 2.98f, 0.96f, 0.34f, KeyShape::Pill, L"\u25B2");
    add("wheel_click", 4.04f, 3.33f, 0.96f, 0.34f, KeyShape::Pill, L"\u25CF");
    add("wheel_down",  4.04f, 3.68f, 0.96f, 0.34f, KeyShape::Pill, L"\u25BC");
    add("thumb_top",   6.08f, 0.48f, 1.16f, 0.72f, KeyShape::Round, L"");
    add("dpad_up",     6.18f, 1.44f, 0.96f, 0.68f, KeyShape::Rect, L"\u2191");
    add("dpad_left",   5.36f, 2.12f, 0.96f, 0.68f, KeyShape::Rect, L"\u2190");
    add("dpad_right",  7.00f, 2.12f, 0.96f, 0.68f, KeyShape::Rect, L"\u2192");
    add("dpad_down",   6.18f, 2.80f, 0.96f, 0.68f, KeyShape::Rect, L"\u2193");
    add("20",          5.40f, 3.66f, 2.52f, 0.72f, KeyShape::Paddle);
    return d;
}

} // namespace gp
