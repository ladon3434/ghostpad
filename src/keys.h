#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace gp {

constexpr uint8_t GP_MOD_CTRL  = 1 << 0;
constexpr uint8_t GP_MOD_SHIFT = 1 << 1;
constexpr uint8_t GP_MOD_ALT   = 1 << 2;
constexpr uint8_t GP_MOD_WIN   = 1 << 3;

constexpr uint32_t VK_GP_WHEEL_UP    = 0x1001;
constexpr uint32_t VK_GP_WHEEL_DOWN  = 0x1002;
constexpr uint32_t VK_GP_WHEEL_CLICK = 0x1003;

struct KeyCombo {
    uint32_t vk = 0;
    uint8_t mods = 0;
    bool modifierOnly = false;
    bool doubleTap = false;

    bool valid() const { return vk != 0 || modifierOnly; }

    UINT winModifiers() const {
        UINT m = 0;
        if (mods & GP_MOD_CTRL)  m |= MOD_CONTROL;
        if (mods & GP_MOD_SHIFT) m |= MOD_SHIFT;
        if (mods & GP_MOD_ALT)   m |= MOD_ALT;
        if (mods & GP_MOD_WIN)   m |= MOD_WIN;
        return m;
    }
};

inline uint32_t normalizeVk(uint32_t vk) {
    switch (vk) {
    case VK_LCONTROL:
    case VK_RCONTROL: return VK_CONTROL;
    case VK_LSHIFT:
    case VK_RSHIFT:   return VK_SHIFT;
    case VK_LMENU:
    case VK_RMENU:    return VK_MENU;
    case VK_LWIN:
    case VK_RWIN:     return VK_LWIN;
    default:          return vk;
    }
}

inline uint8_t modifierBitForVk(uint32_t vk) {
    switch (normalizeVk(vk)) {
    case VK_CONTROL: return GP_MOD_CTRL;
    case VK_SHIFT:   return GP_MOD_SHIFT;
    case VK_MENU:    return GP_MOD_ALT;
    case VK_LWIN:    return GP_MOD_WIN;
    default:         return 0;
    }
}

inline std::string toLowerAscii(std::string_view sv) {
    std::string r;
    r.reserve(sv.size());
    for (char c : sv) {
        r.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return r;
}

inline std::string trimAscii(std::string_view sv) {
    size_t a = 0;
    while (a < sv.size() && std::isspace(static_cast<unsigned char>(sv[a]))) ++a;
    size_t b = sv.size();
    while (b > a && std::isspace(static_cast<unsigned char>(sv[b - 1]))) --b;
    return std::string(sv.substr(a, b - a));
}

inline uint32_t parseSingleKeyToken(std::string_view raw) {
    std::string t = toLowerAscii(trimAscii(raw));
    if (t.empty()) return 0;

    if (t.size() == 1) {
        char c = t[0];
        if (c >= 'a' && c <= 'z') return static_cast<uint32_t>('A' + (c - 'a'));
        if (c >= '0' && c <= '9') return static_cast<uint32_t>(c);
        switch (c) {
        case '`': case '~': return VK_OEM_3;
        case '-': case '_': return VK_OEM_MINUS;
        case '=': case '+': return VK_OEM_PLUS;
        case '[': case '{': return VK_OEM_4;
        case ']': case '}': return VK_OEM_6;
        case '\\': case '|': return VK_OEM_5;
        case ';': case ':': return VK_OEM_1;
        case '\'': case '"': return VK_OEM_7;
        case ',': case '<': return VK_OEM_COMMA;
        case '.': case '>': return VK_OEM_PERIOD;
        case '/': case '?': return VK_OEM_2;
        default: break;
        }
    }

    if (t[0] == 'f' && t.size() >= 2 && t.size() <= 3) {
        bool digits = true;
        int n = 0;
        for (size_t i = 1; i < t.size(); ++i) {
            if (t[i] < '0' || t[i] > '9') { digits = false; break; }
            n = n * 10 + (t[i] - '0');
        }
        if (digits && n >= 1 && n <= 24) return static_cast<uint32_t>(VK_F1 + (n - 1));
    }

    if (t == "esc" || t == "escape") return VK_ESCAPE;
    if (t == "tab") return VK_TAB;
    if (t == "space" || t == "spc") return VK_SPACE;
    if (t == "enter" || t == "return") return VK_RETURN;
    if (t == "backspace" || t == "bs") return VK_BACK;
    if (t == "del" || t == "delete") return VK_DELETE;
    if (t == "ins" || t == "insert") return VK_INSERT;
    if (t == "home") return VK_HOME;
    if (t == "end") return VK_END;
    if (t == "pgup" || t == "pageup") return VK_PRIOR;
    if (t == "pgdn" || t == "pagedown") return VK_NEXT;
    if (t == "up") return VK_UP;
    if (t == "down") return VK_DOWN;
    if (t == "left") return VK_LEFT;
    if (t == "right") return VK_RIGHT;
    if (t == "capslock" || t == "caps") return VK_CAPITAL;
    if (t == "scrolllock") return VK_SCROLL;
    if (t == "numlock") return VK_NUMLOCK;
    if (t == "pause") return VK_PAUSE;
    if (t == "printscreen" || t == "prtsc") return VK_SNAPSHOT;
    if (t == "tilde" || t == "grave" || t == "backtick") return VK_OEM_3;
    if (t == "plus") return VK_OEM_PLUS;
    if (t == "minus") return VK_OEM_MINUS;

    if (t == "ctrl" || t == "control" || t == "lctrl" || t == "rctrl") return VK_CONTROL;
    if (t == "shift" || t == "lshift" || t == "rshift") return VK_SHIFT;
    if (t == "alt" || t == "menu" || t == "lalt" || t == "ralt") return VK_MENU;
    if (t == "win" || t == "super" || t == "lwin" || t == "rwin") return VK_LWIN;

    if (t == "wheelup" || t == "wheel_up" || t == "mwheelup") return VK_GP_WHEEL_UP;
    if (t == "wheeldown" || t == "wheel_down" || t == "mwheeldown") return VK_GP_WHEEL_DOWN;
    if (t == "wheelclick" || t == "wheel_click" || t == "mbutton" || t == "middleclick") return VK_GP_WHEEL_CLICK;

    if (t.rfind("num", 0) == 0 || t.rfind("numpad", 0) == 0) {
        size_t off = t.rfind("numpad", 0) == 0 ? 6 : 3;
        if (off + 1 == t.size() && t[off] >= '0' && t[off] <= '9') {
            return static_cast<uint32_t>(VK_NUMPAD0 + (t[off] - '0'));
        }
    }
    return 0;
}

inline KeyCombo parseKeyCombo(std::string_view spec) {
    KeyCombo result{};
    std::string trimmed = trimAscii(spec);
    if (trimmed.empty()) return result;

    // Special case: literal "+" key
    if (trimmed == "+") {
        result.vk = VK_OEM_PLUS;
        return result;
    }

    // Support "2xEsc" shorthand for double-tap
    std::string lowerAll = toLowerAscii(trimmed);
    if (lowerAll.size() > 2 && lowerAll[0] == '2' && lowerAll[1] == 'x') {
        uint32_t vk = parseSingleKeyToken(std::string_view(trimmed).substr(2));
        if (vk != 0) {
            result.vk = vk;
            result.doubleTap = true;
            return result;
        }
    }

    std::vector<std::string> parts;
    size_t start = 0;
    while (start <= trimmed.size()) {
        size_t plus = trimmed.find('+', start);
        if (plus == std::string::npos) {
            parts.push_back(trimAscii(std::string_view(trimmed).substr(start)));
            break;
        }
        // Handle trailing "+" like "Ctrl++"
        if (plus == start) {
            parts.push_back("+");
            start = plus + 1;
            continue;
        }
        parts.push_back(trimAscii(std::string_view(trimmed).substr(start, plus - start)));
        start = plus + 1;
    }

    // Support "Esc+Esc", "Ctrl+Ctrl", "Double+Esc" for double-tap
    if (parts.size() == 2 && !parts[0].empty() && !parts[1].empty()) {
        std::string p0 = toLowerAscii(parts[0]);
        std::string p1 = toLowerAscii(parts[1]);
        if (p0 == "double" || p0 == "2x" || p0 == p1) {
            uint32_t vk = parseSingleKeyToken(parts[1]);
            if (vk != 0) {
                result.vk = vk;
                result.doubleTap = true;
                return result;
            }
        }
    }

    for (size_t i = 0; i < parts.size(); ++i) {
        const std::string& part = parts[i];
        if (part.empty()) continue;
        std::string low = toLowerAscii(part);
        bool isLast = (i + 1 == parts.size());

        if (!isLast) {
            if (low == "ctrl" || low == "control") { result.mods |= GP_MOD_CTRL; continue; }
            if (low == "shift")                    { result.mods |= GP_MOD_SHIFT; continue; }
            if (low == "alt" || low == "menu")     { result.mods |= GP_MOD_ALT; continue; }
            if (low == "win" || low == "super")    { result.mods |= GP_MOD_WIN; continue; }
        }

        uint32_t vk = parseSingleKeyToken(part);
        if (vk == 0) return KeyCombo{};

        if (isLast && result.mods == 0) {
            uint8_t mb = modifierBitForVk(vk);
            if (mb != 0) {
                result.mods = mb;
                result.vk = vk;
                result.modifierOnly = true;
                return result;
            }
        }
        result.vk = vk;
    }
    return result;
}

inline uint8_t currentModifiers() {
    uint8_t m = 0;
    if (GetAsyncKeyState(VK_CONTROL) & 0x8000) m |= GP_MOD_CTRL;
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000)   m |= GP_MOD_SHIFT;
    if (GetAsyncKeyState(VK_MENU) & 0x8000)    m |= GP_MOD_ALT;
    if ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) m |= GP_MOD_WIN;
    return m;
}

} // namespace gp
