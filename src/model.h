#pragma once

#include "keys.h"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace gp {

struct Color {
    float r = 0.58f;
    float g = 0.64f;
    float b = 0.72f;
    float a = 1.0f;
    bool hasColor = false;
};

enum class KeyShape {
    Rect,
    Round,
    Pill,
    Paddle
};

struct KeyGeom {
    std::string id;
    std::wstring badge;
    float x = 0.0f;
    float y = 0.0f;
    float w = 1.0f;
    float h = 1.0f;
    KeyShape shape = KeyShape::Rect;
};

struct Device {
    std::string id;
    std::wstring name;
    float unit = 68.0f;
    float gap = 6.0f;
    float padding = 14.0f;
    std::vector<KeyGeom> keys;
};

struct KeyBind {
    std::wstring label;
    std::wstring sub;
    KeyCombo combo;
    Color color;
};

struct Layer {
    std::string id;
    std::wstring name;
    Color accent{0.22f, 0.74f, 0.97f, 1.0f, true};
    KeyCombo trigger;
    bool triggerHold = true; // true = hold, false = toggle
    std::unordered_map<std::string, KeyBind> keys;
};

struct Profile {
    std::string id; // filename stem
    std::wstring name;
    std::string deviceId;
    Device device; // resolved geometry (from devices/<id>.json or inline)
    std::vector<std::wstring> processes; // lowercase exe names, e.g. L"unrealeditor.exe"
    std::string defaultLayerId;
    std::vector<Layer> layers;
};

struct Config {
    std::string toggleHotkeyStr = "Esc+Esc";
    std::string layerHotkeyStr = "Alt+Alt";
    KeyCombo toggleHotkey;
    KeyCombo layerHotkey;
    std::wstring defaultProfile;

    bool hasOpacity = false;
    float opacity = 0.86f;

    bool hasScale = false;
    float scale = 1.0f;

    bool hasAutoSwitch = false;
    bool autoSwitch = true;

    bool hasHideWhenNoMatch = false;
    bool hideWhenNoMatch = false;

    bool hasHighlightKeys = false;
    bool highlightKeys = true;

    bool hasShowKeyIds = false;
    bool showKeyIds = true;

    bool hasShowSecondaryLayer = false;
    bool showSecondaryLayer = true;
};

} // namespace gp
