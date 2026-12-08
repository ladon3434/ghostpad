#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include "loader.h"
#include "renderer.h"
#include "version.h"

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <objbase.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

constexpr UINT WM_TRAY          = WM_APP + 1;
constexpr UINT WM_APP_KEY       = WM_APP + 2;
constexpr UINT WM_APP_FS_CHANGE = WM_APP + 3;
constexpr UINT WM_APP_FG_CHANGE = WM_APP + 4;
constexpr UINT WM_APP_TAP_RESET = WM_APP + 5;

constexpr int HOTKEY_TOGGLE = 1;
constexpr int HOTKEY_LAYER  = 2;

constexpr UINT_PTR TIMER_ANIM   = 1;
constexpr UINT_PTR TIMER_RELOAD = 2;

constexpr DWORD FLASH_DURATION_MS  = 280;
constexpr DWORD TAP_HOLD_MAX_MS    = 320;
constexpr DWORD DOUBLE_TAP_GAP_MS  = 380;

constexpr UINT ID_SHOW           = 1001;
constexpr UINT ID_UNLOCK         = 1002;
constexpr UINT ID_AUTOSWITCH     = 1003;
constexpr UINT ID_HIDE_UNMATCHED = 1004;
constexpr UINT ID_HIGHLIGHT      = 1005;
constexpr UINT ID_SHOW_IDS       = 1006;
constexpr UINT ID_SHOW_SECONDARY = 1007;
constexpr UINT ID_RELOAD         = 1008;
constexpr UINT ID_OPEN_FOLDER    = 1009;
constexpr UINT ID_RESET_POS      = 1010;
constexpr UINT ID_AUTOSTART      = 1011;
constexpr UINT ID_EXIT           = 1012;

constexpr UINT ID_PROFILE_BASE = 2000;
constexpr UINT ID_LAYER_BASE   = 3000;
constexpr UINT ID_OPACITY_BASE = 4000;

constexpr int OPACITY_PRESETS[] = {100, 90, 80, 70, 55, 40};

constexpr wchar_t REG_KEY[]      = L"Software\\GhostPad";
constexpr wchar_t RUN_KEY[]      = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t APPROVED_KEY[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run";
constexpr wchar_t APP_NAME[]     = L"GhostPad";

struct UiStrings {
    const wchar_t* showOverlay;
    const wchar_t* unlockPos;
    const wchar_t* profiles;
    const wchar_t* layers;
    const wchar_t* opacity;
    const wchar_t* autoSwitch;
    const wchar_t* hideUnmatched;
    const wchar_t* highlightKeys;
    const wchar_t* showKeyIds;
    const wchar_t* showSecondary;
    const wchar_t* reloadConfigs;
    const wchar_t* openFolder;
    const wchar_t* resetPosition;
    const wchar_t* autostart;
    const wchar_t* exit;
    const wchar_t* unlockHint;
};

constexpr UiStrings UI_EN = {
    L"Show Overlay",
    L"Unlock Position (Move / Scale)",
    L"Profiles",
    L"Layers",
    L"Opacity",
    L"Auto-switch by Active App",
    L"Hide on Unmatched Apps",
    L"Highlight Pressed Keys",
    L"Show Key Numbers",
    L"Show Hypershift on Keys",
    L"Reload Configs",
    L"Open Profiles Folder",
    L"Reset Position & Scale",
    L"Start with Windows",
    L"Exit",
    L"Drag to move \u00B7 Scroll to resize \u00B7 Right-click to lock",
};

constexpr UiStrings UI_RU = {
    L"Показать оверлей",
    L"Разблокировать позицию (двигать / масштаб)",
    L"Профили",
    L"Слои",
    L"Прозрачность",
    L"Автопереключение по окну",
    L"Скрывать в других программах",
    L"Подсветка нажатых клавиш",
    L"Показывать номера клавиш",
    L"Показывать Hypershift на клавишах",
    L"Перезагрузить конфиги",
    L"Открыть папку профилей",
    L"Сбросить позицию и масштаб",
    L"Запускать вместе с Windows",
    L"Выход",
    L"Тяните мышью \u00B7 Колесо — масштаб \u00B7 ПКМ — закрепить",
};

const UiStrings& uiText() {
    const WORD primary = PRIMARYLANGID(GetUserDefaultUILanguage());
    return (primary == LANG_RUSSIAN) ? UI_RU : UI_EN;
}

// Global app state
HWND g_wnd = nullptr;
HICON g_icon = nullptr;
UINT g_taskbarCreated = 0;

std::wstring g_rootDir;
std::wstring g_devicesDir;
std::wstring g_profilesDir;
std::wstring g_configPath;

gp::Config g_config;
std::unordered_map<std::string, gp::Device> g_devices;
std::vector<gp::Profile> g_profiles;

size_t g_activeProfile = 0;
size_t g_activeLayer = 0;
size_t g_baseLayer = 0;
int g_holdLayerIndex = -1;
uint32_t g_holdTriggerVk = 0;

bool g_userVisible = true;
bool g_matchedApp = true;
bool g_unlocked = false;

bool g_autoSwitch = true;
bool g_hideUnmatched = false;
bool g_highlightKeys = true;
bool g_showKeyIds = true;
bool g_showSecondaryLayer = true;
float g_opacity = 0.86f;
float g_scale = 1.0f;

POINT g_pos{-1, -1};
SIZE g_winSize{540, 360};
bool g_hasSavedPos = false;

bool g_dragging = false;
POINT g_dragStartCursor{};
POINT g_dragStartWin{};

gp::OverlayRenderer g_renderer;

std::unordered_set<uint32_t> g_downVks;
std::unordered_map<std::string, ULONGLONG> g_flashUntil;
std::unordered_map<std::string, ULONGLONG> g_secFlashUntil;
bool g_animRunning = false;

struct DoubleTapState {
    uint32_t downVk = 0;
    ULONGLONG downTime = 0;
    uint32_t lastTapVk = 0;
    ULONGLONG lastTapTime = 0;
};
DoubleTapState g_tapState;

HANDLE g_stopWatchEvent = nullptr;
HANDLE g_watchThread = nullptr;

// ---------- Registry & Autostart (same pattern as KeySwitcher) ----------

bool autostartRegistered() {
    return RegGetValueW(HKEY_CURRENT_USER, RUN_KEY, APP_NAME, RRF_RT_REG_SZ, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
}

bool autostartEnabled() {
    if (!autostartRegistered()) return false;
    BYTE state[12]{};
    DWORD size = sizeof(state);
    if (RegGetValueW(HKEY_CURRENT_USER, APPROVED_KEY, APP_NAME, RRF_RT_REG_BINARY, nullptr, state, &size) == ERROR_SUCCESS)
        return !(state[0] & 1);
    return true;
}

void setAutostart(bool enable) {
    RegDeleteKeyValueW(HKEY_CURRENT_USER, APPROVED_KEY, APP_NAME);
    if (!enable) {
        RegDeleteKeyValueW(HKEY_CURRENT_USER, RUN_KEY, APP_NAME);
        return;
    }
    wchar_t cmd[MAX_PATH + 4]{};
    cmd[0] = L'"';
    const DWORD len = GetModuleFileNameW(nullptr, cmd + 1, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return;
    cmd[len + 1] = L'"';
    cmd[len + 2] = 0;
    RegSetKeyValueW(HKEY_CURRENT_USER, RUN_KEY, APP_NAME, REG_SZ, cmd, (len + 3) * sizeof(wchar_t));
}

bool regReadDword(const wchar_t* name, DWORD& out) {
    DWORD size = sizeof(out);
    return RegGetValueW(HKEY_CURRENT_USER, REG_KEY, name, RRF_RT_REG_DWORD, nullptr, &out, &size) == ERROR_SUCCESS;
}

void regWriteDword(const wchar_t* name, DWORD value) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, REG_KEY, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value));
        RegCloseKey(key);
    }
}

void loadRegistrySettings() {
    DWORD v = 0;
    if (regReadDword(L"HasPos", v) && v == 1) {
        DWORD x = 0, y = 0;
        if (regReadDword(L"PosX", x) && regReadDword(L"PosY", y)) {
            g_pos.x = static_cast<LONG>(static_cast<int32_t>(x));
            g_pos.y = static_cast<LONG>(static_cast<int32_t>(y));
            g_hasSavedPos = true;
        }
    }
    if (regReadDword(L"Scale", v)) {
        g_scale = std::clamp(static_cast<float>(v) / 100.0f, 0.5f, 2.0f);
    }
    if (regReadDword(L"Opacity", v)) {
        g_opacity = std::clamp(static_cast<float>(v) / 100.0f, 0.25f, 1.0f);
    }
    if (regReadDword(L"AutoSwitch", v)) g_autoSwitch = (v != 0);
    if (regReadDword(L"HideUnmatched", v)) g_hideUnmatched = (v != 0);
    if (regReadDword(L"HighlightKeys", v)) g_highlightKeys = (v != 0);
    if (regReadDword(L"ShowKeyIds", v)) g_showKeyIds = (v != 0);
    if (regReadDword(L"ShowSecondary", v)) g_showSecondaryLayer = (v != 0);
}

void saveRegistrySettings() {
    regWriteDword(L"HasPos", g_hasSavedPos ? 1u : 0u);
    regWriteDword(L"PosX", static_cast<DWORD>(static_cast<int32_t>(g_pos.x)));
    regWriteDword(L"PosY", static_cast<DWORD>(static_cast<int32_t>(g_pos.y)));
    regWriteDword(L"Scale", static_cast<DWORD>(std::lround(g_scale * 100.0f)));
    regWriteDword(L"Opacity", static_cast<DWORD>(std::lround(g_opacity * 100.0f)));
    regWriteDword(L"AutoSwitch", g_autoSwitch ? 1u : 0u);
    regWriteDword(L"HideUnmatched", g_hideUnmatched ? 1u : 0u);
    regWriteDword(L"HighlightKeys", g_highlightKeys ? 1u : 0u);
    regWriteDword(L"ShowKeyIds", g_showKeyIds ? 1u : 0u);
    regWriteDword(L"ShowSecondary", g_showSecondaryLayer ? 1u : 0u);
}

// ---------- Path Helpers ----------

bool dirExists(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

void resolveAppDirs() {
    wchar_t exePath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    std::wstring dir(exePath);
    size_t slash = dir.rfind(L'\\');
    if (slash != std::wstring::npos) dir.resize(slash);

    // If running directly from build\ghostpad.exe during development, look one level up too
    if (!dirExists(dir + L"\\profiles")) {
        size_t parentSlash = dir.rfind(L'\\');
        if (parentSlash != std::wstring::npos) {
            std::wstring parent = dir.substr(0, parentSlash);
            if (dirExists(parent + L"\\profiles")) {
                dir = parent;
            }
        }
    }

    g_rootDir = dir;
    g_devicesDir = dir + L"\\devices";
    g_profilesDir = dir + L"\\profiles";
    g_configPath = dir + L"\\config.json";
}

// ---------- Overlay Visibility, Position & Rendering ----------

bool shouldOverlayBeVisible() {
    if (!g_userVisible) return false;
    if (g_autoSwitch && g_hideUnmatched && !g_matchedApp && !g_unlocked) return false;
    return true;
}

void clampPositionToVirtualScreen() {
    const int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 0 || vh <= 0) return;

    const int maxX = vx + vw - std::min<int>(g_winSize.cx, 80);
    const int maxY = vy + vh - std::min<int>(g_winSize.cy, 60);
    const int minX = vx - std::max<int>(0, g_winSize.cx - 80);
    const int minY = vy;
    g_pos.x = std::clamp<LONG>(g_pos.x, minX, maxX);
    g_pos.y = std::clamp<LONG>(g_pos.y, minY, maxY);
}

void placeAtDefaultCorner() {
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    const int margin = 24;
    g_pos.x = work.right - g_winSize.cx - margin;
    g_pos.y = work.bottom - g_winSize.cy - margin;
    clampPositionToVirtualScreen();
}

std::unordered_map<std::string, float> buildHighlights() {
    std::unordered_map<std::string, float> out;
    if (!g_highlightKeys || g_profiles.empty()) return out;

    const gp::Profile& prof = g_profiles[g_activeProfile];
    const gp::Layer& layer = prof.layers[g_activeLayer];
    const ULONGLONG now = GetTickCount64();

    // 1. Active flashes (combos / scroll wheel)
    for (auto it = g_flashUntil.begin(); it != g_flashUntil.end();) {
        if (it->second <= now) {
            it = g_flashUntil.erase(it);
        } else {
            float rem = static_cast<float>(it->second - now) / static_cast<float>(FLASH_DURATION_MS);
            out[it->first] = std::max(out[it->first], std::clamp(rem, 0.0f, 1.0f));
            ++it;
        }
    }

    // 2. Currently held keys & modifiers
    uint8_t heldMods = 0;
    for (uint32_t vk : g_downVks) {
        heldMods |= gp::modifierBitForVk(vk);
    }

    for (const auto& [kid, kb] : layer.keys) {
        if (!kb.combo.valid()) continue;
        if (kb.combo.modifierOnly) {
            if ((heldMods & kb.combo.mods) != 0) {
                out[kid] = 1.0f;
            }
        } else if (kb.combo.mods == 0) {
            if (g_downVks.count(kb.combo.vk)) {
                // Avoid lighting plain key if a modified combo with same VK is also matched
                bool exactModMatchExists = false;
                if (heldMods != 0) {
                    for (const auto& [otherId, otherBind] : layer.keys) {
                        if (!otherBind.combo.modifierOnly && otherBind.combo.vk == kb.combo.vk &&
                            otherBind.combo.mods == heldMods) {
                            exactModMatchExists = true;
                            break;
                        }
                    }
                }
                if (!exactModMatchExists) {
                    out[kid] = 1.0f;
                }
            }
        } else {
            if (g_downVks.count(kb.combo.vk) && heldMods == kb.combo.mods) {
                out[kid] = 1.0f;
            }
        }
    }
    return out;
}

std::unordered_map<std::string, float> buildSecondaryHighlights() {
    std::unordered_map<std::string, float> out;
    if (!g_highlightKeys || !g_showSecondaryLayer || g_profiles.empty()) return out;
    if (g_activeLayer != 0 || g_profiles[g_activeProfile].layers.size() < 2) return out;

    const ULONGLONG now = GetTickCount64();
    for (auto it = g_secFlashUntil.begin(); it != g_secFlashUntil.end();) {
        if (it->second <= now) {
            it = g_secFlashUntil.erase(it);
        } else {
            float rem = static_cast<float>(it->second - now) / static_cast<float>(FLASH_DURATION_MS);
            out[it->first] = std::max(out[it->first], std::clamp(rem, 0.0f, 1.0f));
            ++it;
        }
    }
    return out;
}

void updateOverlay(bool repositionDefaultIfUnset = false) {
    if (!g_wnd || g_profiles.empty()) return;

    const bool vis = shouldOverlayBeVisible();
    if (!vis) {
        if (IsWindowVisible(g_wnd)) ShowWindow(g_wnd, SW_HIDE);
        return;
    }

    const HMONITOR mon = g_hasSavedPos
                             ? MonitorFromPoint(g_pos, MONITOR_DEFAULTTONEAREST)
                             : MonitorFromWindow(g_wnd, MONITOR_DEFAULTTOPRIMARY);
    UINT dpi = GetDpiForWindow(g_wnd);
    if (dpi == 0) dpi = 96;
    (void)mon;

    auto highlights = buildHighlights();
    auto secHighlights = buildSecondaryHighlights();

    gp::RenderInput in{};
    in.profile = &g_profiles[g_activeProfile];
    in.activeLayer = g_activeLayer;
    in.scale = g_scale;
    in.opacity = g_opacity;
    in.dpi = dpi;
    in.showKeyIds = g_showKeyIds;
    in.showSecondaryLayer = g_showSecondaryLayer;
    in.unlocked = g_unlocked;
    in.unlockHint = uiText().unlockHint;
    in.highlights = &highlights;
    in.secondaryHighlights = &secHighlights;

    SIZE renderedSize{};
    POINT targetPos = g_hasSavedPos ? g_pos : POINT{0, 0};
    if (g_renderer.render(g_wnd, in, targetPos, &renderedSize)) {
        g_winSize = renderedSize;
        if (!g_hasSavedPos || repositionDefaultIfUnset) {
            placeAtDefaultCorner();
            g_renderer.render(g_wnd, in, g_pos, &g_winSize);
        }
    }

    if (!IsWindowVisible(g_wnd)) {
        ShowWindow(g_wnd, SW_SHOWNOACTIVATE);
    }
    SetWindowPos(g_wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

void setUnlocked(bool unlock) {
    if (g_unlocked == unlock) return;
    g_unlocked = unlock;
    if (!g_unlocked && g_dragging) {
        g_dragging = false;
        ReleaseCapture();
    }
    LONG_PTR ex = GetWindowLongPtrW(g_wnd, GWL_EXSTYLE);
    if (g_unlocked) {
        ex &= ~(WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
    } else {
        ex |= (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
    }
    SetWindowLongPtrW(g_wnd, GWL_EXSTYLE, ex);
    SetWindowPos(g_wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (g_unlocked) g_userVisible = true;
    updateOverlay();
}

// ---------- Profile & Layer Management ----------

size_t findDefaultLayerIndex(const gp::Profile& p) {
    for (size_t i = 0; i < p.layers.size(); ++i) {
        if (p.layers[i].id == p.defaultLayerId) return i;
    }
    return 0;
}

void selectProfile(size_t idx, bool resetLayer = true) {
    if (g_profiles.empty()) return;
    idx = std::min(idx, g_profiles.size() - 1);
    g_activeProfile = idx;
    if (resetLayer || g_activeLayer >= g_profiles[idx].layers.size()) {
        g_baseLayer = findDefaultLayerIndex(g_profiles[idx]);
        g_activeLayer = g_baseLayer;
        g_holdLayerIndex = -1;
        g_holdTriggerVk = 0;
    }
    g_flashUntil.clear();
    g_secFlashUntil.clear();
    updateOverlay();
}

void selectLayer(size_t layerIdx) {
    if (g_profiles.empty()) return;
    const auto& layers = g_profiles[g_activeProfile].layers;
    if (layers.empty()) return;
    g_activeLayer = layerIdx % layers.size();
    g_baseLayer = g_activeLayer;
    g_holdLayerIndex = -1;
    g_holdTriggerVk = 0;
    g_flashUntil.clear();
    g_secFlashUntil.clear();
    updateOverlay();
}

void cycleLayer() {
    if (g_profiles.empty()) return;
    const auto& layers = g_profiles[g_activeProfile].layers;
    if (layers.size() < 2) return;
    selectLayer((g_activeLayer + 1) % layers.size());
}

void registerHotkeys() {
    if (!g_wnd) return;
    UnregisterHotKey(g_wnd, HOTKEY_TOGGLE);
    UnregisterHotKey(g_wnd, HOTKEY_LAYER);
    if (g_config.toggleHotkey.valid() && !g_config.toggleHotkey.doubleTap &&
        !g_config.toggleHotkey.modifierOnly && g_config.toggleHotkey.vk < 0x1000) {
        RegisterHotKey(g_wnd, HOTKEY_TOGGLE, g_config.toggleHotkey.winModifiers() | MOD_NOREPEAT, g_config.toggleHotkey.vk);
    }
    if (g_config.layerHotkey.valid() && !g_config.layerHotkey.doubleTap &&
        !g_config.layerHotkey.modifierOnly && g_config.layerHotkey.vk < 0x1000) {
        RegisterHotKey(g_wnd, HOTKEY_LAYER, g_config.layerHotkey.winModifiers() | MOD_NOREPEAT, g_config.layerHotkey.vk);
    }
}

void reloadAll(bool applyConfigOverrides) {
    std::string prevProfileId = (!g_profiles.empty() && g_activeProfile < g_profiles.size())
                                    ? g_profiles[g_activeProfile].id
                                    : std::string{};
    std::string prevLayerId = (!g_profiles.empty() && g_activeProfile < g_profiles.size() &&
                               g_activeLayer < g_profiles[g_activeProfile].layers.size())
                                  ? g_profiles[g_activeProfile].layers[g_activeLayer].id
                                  : std::string{};

    g_config = gp::loadConfig(g_configPath);
    if (applyConfigOverrides) {
        if (g_config.hasOpacity) g_opacity = g_config.opacity;
        if (g_config.hasScale) g_scale = g_config.scale;
        if (g_config.hasAutoSwitch) g_autoSwitch = g_config.autoSwitch;
        if (g_config.hasHideWhenNoMatch) g_hideUnmatched = g_config.hideWhenNoMatch;
        if (g_config.hasHighlightKeys) g_highlightKeys = g_config.highlightKeys;
        if (g_config.hasShowKeyIds) g_showKeyIds = g_config.showKeyIds;
        if (g_config.hasShowSecondaryLayer) g_showSecondaryLayer = g_config.showSecondaryLayer;
    }

    g_devices = gp::loadDevices(g_devicesDir);
    if (g_devices.empty()) {
        gp::Device builtin = gp::makeBuiltinTartarusDevice();
        g_devices[builtin.id] = std::move(builtin);
    }

    g_profiles = gp::loadProfiles(g_profilesDir, g_devices);
    if (g_profiles.empty()) {
        gp::Profile fallback;
        fallback.id = "default";
        fallback.name = L"GhostPad (add profiles/*.json)";
        fallback.device = g_devices.begin()->second;
        gp::Layer mainLayer;
        mainLayer.id = "main";
        mainLayer.name = L"Main";
        fallback.layers.push_back(std::move(mainLayer));
        fallback.defaultLayerId = "main";
        g_profiles.push_back(std::move(fallback));
    }

    size_t targetProfile = 0;
    if (!prevProfileId.empty()) {
        for (size_t i = 0; i < g_profiles.size(); ++i) {
            if (g_profiles[i].id == prevProfileId) { targetProfile = i; break; }
        }
    } else if (!g_config.defaultProfile.empty()) {
        std::wstring want = gp::toLowerWide(g_config.defaultProfile);
        for (size_t i = 0; i < g_profiles.size(); ++i) {
            if (gp::toLowerWide(g_profiles[i].name) == want ||
                gp::toLowerWide(gp::utf8ToWide(g_profiles[i].id)) == want) {
                targetProfile = i;
                break;
            }
        }
    }

    g_activeProfile = targetProfile;
    g_baseLayer = findDefaultLayerIndex(g_profiles[g_activeProfile]);
    g_activeLayer = g_baseLayer;
    if (!prevLayerId.empty()) {
        for (size_t i = 0; i < g_profiles[g_activeProfile].layers.size(); ++i) {
            if (g_profiles[g_activeProfile].layers[i].id == prevLayerId) {
                g_activeLayer = i;
                g_baseLayer = i;
                break;
            }
        }
    }

    registerHotkeys();
    updateOverlay();
}

// ---------- Active Window Auto-Switch ----------

std::wstring getProcessExeName(HWND hwnd) {
    if (!hwnd) return {};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) return {};
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) return {};
    wchar_t buf[MAX_PATH]{};
    DWORD len = ARRAYSIZE(buf);
    std::wstring name;
    if (QueryFullProcessImageNameW(proc, 0, buf, &len)) {
        std::wstring full(buf, len);
        size_t slash = full.rfind(L'\\');
        name = (slash == std::wstring::npos) ? full : full.substr(slash + 1);
        name = gp::toLowerWide(name);
    }
    CloseHandle(proc);
    return name;
}

void onForegroundChanged(HWND fg) {
    if (!g_autoSwitch || g_profiles.empty()) return;
    std::wstring exe = getProcessExeName(fg);
    if (exe.empty()) return;

    for (size_t i = 0; i < g_profiles.size(); ++i) {
        for (const std::wstring& p : g_profiles[i].processes) {
            if (p == exe) {
                g_matchedApp = true;
                if (g_activeProfile != i) {
                    selectProfile(i, true);
                } else {
                    updateOverlay();
                }
                return;
            }
        }
    }

    g_matchedApp = false;
    updateOverlay();
}

void CALLBACK winEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND && g_wnd) {
        PostMessageW(g_wnd, WM_APP_FG_CHANGE, reinterpret_cast<WPARAM>(hwnd), 0);
    }
}

// ---------- Keypress Highlight & Layer Triggers ----------

void startAnimTimer() {
    if (!g_animRunning && g_wnd) {
        SetTimer(g_wnd, TIMER_ANIM, 33, nullptr);
        g_animRunning = true;
    }
}

void stopAnimTimer() {
    if (g_animRunning && g_wnd) {
        KillTimer(g_wnd, TIMER_ANIM);
        g_animRunning = false;
    }
}

void onKeyEvent(uint32_t rawVk, bool down) {
    if (g_profiles.empty()) return;

    const uint32_t vk = gp::normalizeVk(rawVk);
    const bool isWheelPulse = (vk == gp::VK_GP_WHEEL_UP || vk == gp::VK_GP_WHEEL_DOWN);
    const bool wasDown = g_downVks.count(vk) > 0;

    if (!isWheelPulse) {
        if (down) g_downVks.insert(vk);
        else g_downVks.erase(vk);
    }

    uint8_t mods = gp::currentModifiers();
    for (uint32_t k : g_downVks) mods |= gp::modifierBitForVk(k);

    const gp::Profile& prof = g_profiles[g_activeProfile];
    const ULONGLONG now = GetTickCount64();
    bool needRedraw = false;

    // 0. Check double-tap hotkeys (e.g. "Esc+Esc", "2xEsc", "Ctrl+Ctrl")
    if (!isWheelPulse) {
        if (down && !wasDown) {
            const uint8_t otherMods = static_cast<uint8_t>(mods & ~gp::modifierBitForVk(vk));
            if (otherMods != 0 || (g_tapState.downVk != 0 && g_tapState.downVk != vk)) {
                g_tapState = {};
            } else {
                if (g_tapState.lastTapVk != vk) g_tapState.lastTapVk = 0;
                g_tapState.downVk = vk;
                g_tapState.downTime = now;
            }
        } else if (!down && vk == g_tapState.downVk) {
            g_tapState.downVk = 0;
            if (now - g_tapState.downTime <= TAP_HOLD_MAX_MS) {
                if (g_tapState.lastTapVk == vk && now - g_tapState.lastTapTime <= DOUBLE_TAP_GAP_MS) {
                    g_tapState.lastTapVk = 0;
                    if (g_config.toggleHotkey.valid() && g_config.toggleHotkey.doubleTap &&
                        g_config.toggleHotkey.vk == vk) {
                        g_userVisible = !g_userVisible;
                        if (!g_userVisible && g_unlocked) setUnlocked(false);
                        needRedraw = true;
                    }
                    if (g_config.layerHotkey.valid() && g_config.layerHotkey.doubleTap &&
                        g_config.layerHotkey.vk == vk) {
                        cycleLayer();
                        return;
                    }
                    for (size_t i = 0; i < prof.layers.size(); ++i) {
                        const gp::Layer& l = prof.layers[i];
                        if (l.trigger.valid() && l.trigger.doubleTap && l.trigger.vk == vk) {
                            size_t defIdx = findDefaultLayerIndex(prof);
                            g_activeLayer = (g_activeLayer == i) ? defIdx : i;
                            g_baseLayer = g_activeLayer;
                            g_holdLayerIndex = -1;
                            g_holdTriggerVk = 0;
                            needRedraw = true;
                            break;
                        }
                    }
                } else {
                    g_tapState.lastTapVk = vk;
                    g_tapState.lastTapTime = now;
                }
            } else {
                g_tapState.lastTapVk = 0;
            }
        }
    }

    // 1. Check layer hold/toggle triggers
    if (!isWheelPulse) {
        if (!down && g_holdLayerIndex >= 0 && vk == g_holdTriggerVk) {
            g_activeLayer = g_baseLayer < prof.layers.size() ? g_baseLayer : 0;
            g_holdLayerIndex = -1;
            g_holdTriggerVk = 0;
            needRedraw = true;
        } else if (down && !wasDown) {
            for (size_t i = 0; i < prof.layers.size(); ++i) {
                const gp::Layer& l = prof.layers[i];
                if (!l.trigger.valid() || l.trigger.doubleTap) continue;
                bool matched = l.trigger.modifierOnly
                                   ? (l.trigger.vk == vk)
                                   : (l.trigger.vk == vk && (l.trigger.mods == 0 || l.trigger.mods == mods));
                if (!matched) continue;

                if (l.triggerHold) {
                    if (g_activeLayer != i) {
                        g_baseLayer = g_activeLayer;
                        g_activeLayer = i;
                        g_holdLayerIndex = static_cast<int>(i);
                        g_holdTriggerVk = vk;
                        needRedraw = true;
                    }
                } else {
                    size_t defIdx = findDefaultLayerIndex(prof);
                    g_activeLayer = (g_activeLayer == i) ? defIdx : i;
                    g_baseLayer = g_activeLayer;
                    g_holdLayerIndex = -1;
                    g_holdTriggerVk = 0;
                    needRedraw = true;
                }
                break;
            }
        }
    }

    // 2. Highlight pressed keys on active layer
    if (g_highlightKeys && shouldOverlayBeVisible()) {
        const gp::Layer& layer = prof.layers[g_activeLayer];

        if (down) {
            bool anyMatch = false;
            for (const auto& [kid, kb] : layer.keys) {
                if (!kb.combo.valid()) continue;
                if (isWheelPulse && kb.combo.vk == vk && (kb.combo.mods == 0 || kb.combo.mods == mods)) {
                    g_flashUntil[kid] = now + FLASH_DURATION_MS;
                    startAnimTimer();
                    anyMatch = true;
                } else if (!kb.combo.modifierOnly && kb.combo.mods != 0 &&
                           kb.combo.vk == vk && kb.combo.mods == mods) {
                    g_flashUntil[kid] = now + FLASH_DURATION_MS;
                    startAnimTimer();
                    anyMatch = true;
                } else if (kb.combo.vk == vk || (kb.combo.modifierOnly && (kb.combo.mods & gp::modifierBitForVk(vk)))) {
                    anyMatch = true;
                }
            }
            // Also flash secondary-layer (Hypershift) bindings in purple when viewing Main layer
            if (g_showSecondaryLayer && g_activeLayer == 0 && prof.layers.size() >= 2) {
                const gp::Layer& secLayer = prof.layers[1];
                for (const auto& [kid, kb] : secLayer.keys) {
                    if (!kb.combo.valid() || kb.combo.modifierOnly) continue;
                    // Skip binds identical to Main layer
                    auto mainIt = layer.keys.find(kid);
                    if (mainIt != layer.keys.end() &&
                        mainIt->second.combo.vk == kb.combo.vk &&
                        mainIt->second.combo.mods == kb.combo.mods) {
                        continue;
                    }
                    if (kb.combo.vk == vk && kb.combo.mods == mods) {
                        g_secFlashUntil[kid] = now + FLASH_DURATION_MS;
                        startAnimTimer();
                        anyMatch = true;
                    }
                }
            }
            if (anyMatch) needRedraw = true;
        } else {
            // Key up: redraw if any key on current layer references this VK/modifier
            for (const auto& [kid, kb] : layer.keys) {
                if (!kb.combo.valid()) continue;
                if (kb.combo.vk == vk || (kb.combo.modifierOnly && (kb.combo.mods & gp::modifierBitForVk(vk)))) {
                    needRedraw = true;
                    break;
                }
            }
        }
    }

    if (needRedraw) updateOverlay();
}

LRESULT CALLBACK keyboardProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && g_wnd) {
        const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        const bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);
        const bool up = (wp == WM_KEYUP || wp == WM_SYSKEYUP);
        if (down || up) {
            PostMessageW(g_wnd, WM_APP_KEY, static_cast<WPARAM>(k->vkCode), down ? 1 : 0);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

LRESULT CALLBACK mouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && g_wnd) {
        if (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN || wp == WM_MBUTTONDOWN || wp == WM_XBUTTONDOWN) {
            PostMessageW(g_wnd, WM_APP_TAP_RESET, 0, 0);
        }
        if (g_highlightKeys && !g_unlocked && shouldOverlayBeVisible()) {
            if (wp == WM_MOUSEWHEEL) {
                const auto* m = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
                short delta = GET_WHEEL_DELTA_WPARAM(m->mouseData);
                if (delta != 0) {
                    PostMessageW(g_wnd, WM_APP_KEY, delta > 0 ? gp::VK_GP_WHEEL_UP : gp::VK_GP_WHEEL_DOWN, 1);
                }
            } else if (wp == WM_MBUTTONDOWN || wp == WM_MBUTTONUP) {
                PostMessageW(g_wnd, WM_APP_KEY, gp::VK_GP_WHEEL_CLICK, wp == WM_MBUTTONDOWN ? 1 : 0);
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// ---------- Live Reload Directory Watcher ----------

DWORD WINAPI watchThreadProc(LPVOID) {
    std::vector<HANDLE> handles;
    handles.push_back(g_stopWatchEvent);

    const DWORD filter = FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE;
    auto addDir = [&](const std::wstring& dir) {
        if (!dirExists(dir)) return;
        HANDLE h = FindFirstChangeNotificationW(dir.c_str(), FALSE, filter);
        if (h != INVALID_HANDLE_VALUE) handles.push_back(h);
    };

    addDir(g_rootDir);
    addDir(g_devicesDir);
    addDir(g_profilesDir);

    while (handles.size() > 1) {
        DWORD res = WaitForMultipleObjects(static_cast<DWORD>(handles.size()), handles.data(), FALSE, INFINITE);
        if (res == WAIT_OBJECT_0 || res == WAIT_FAILED) break;
        DWORD idx = res - WAIT_OBJECT_0;
        if (idx >= 1 && idx < handles.size()) {
            if (g_wnd) PostMessageW(g_wnd, WM_APP_FS_CHANGE, 0, 0);
            if (!FindNextChangeNotification(handles[idx])) break;
        }
    }

    for (size_t i = 1; i < handles.size(); ++i) {
        FindCloseChangeNotification(handles[i]);
    }
    return 0;
}

// ---------- Tray Icon & Context Menu ----------

HICON loadAppIcon(HINSTANCE inst) {
    return static_cast<HICON>(LoadImageW(inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON,
                                         GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
}

void trayIcon(DWORD action) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_wnd;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_TRAY;
    nid.hIcon = g_icon;
    lstrcpynW(nid.szTip, L"GhostPad", ARRAYSIZE(nid.szTip));
    Shell_NotifyIconW(action, &nid);
}

void showTrayMenu() {
    const UiStrings& t = uiText();
    HMENU menu = CreatePopupMenu();

    std::wstring showLabel = t.showOverlay;
    if (!g_config.toggleHotkeyStr.empty()) {
        showLabel += L"\t" + gp::utf8ToWide(g_config.toggleHotkeyStr);
    }
    AppendMenuW(menu, MF_STRING | (g_userVisible ? MF_CHECKED : MF_UNCHECKED), ID_SHOW, showLabel.c_str());
    AppendMenuW(menu, MF_STRING | (g_unlocked ? MF_CHECKED : MF_UNCHECKED), ID_UNLOCK, t.unlockPos);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // Profiles submenu
    HMENU profMenu = CreatePopupMenu();
    for (size_t i = 0; i < g_profiles.size(); ++i) {
        AppendMenuW(profMenu, MF_STRING, ID_PROFILE_BASE + static_cast<UINT>(i), g_profiles[i].name.c_str());
    }
    if (!g_profiles.empty()) {
        CheckMenuRadioItem(profMenu, ID_PROFILE_BASE, ID_PROFILE_BASE + static_cast<UINT>(g_profiles.size() - 1),
                           ID_PROFILE_BASE + static_cast<UINT>(g_activeProfile), MF_BYCOMMAND);
    }
    AppendMenuW(profMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(profMenu, MF_STRING, ID_RELOAD, t.reloadConfigs);
    AppendMenuW(profMenu, MF_STRING, ID_OPEN_FOLDER, t.openFolder);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(profMenu), t.profiles);

    // Layers submenu
    if (!g_profiles.empty() && !g_profiles[g_activeProfile].layers.empty()) {
        const auto& layers = g_profiles[g_activeProfile].layers;
        HMENU layerMenu = CreatePopupMenu();
        for (size_t i = 0; i < layers.size(); ++i) {
            AppendMenuW(layerMenu, MF_STRING, ID_LAYER_BASE + static_cast<UINT>(i), layers[i].name.c_str());
        }
        CheckMenuRadioItem(layerMenu, ID_LAYER_BASE, ID_LAYER_BASE + static_cast<UINT>(layers.size() - 1),
                           ID_LAYER_BASE + static_cast<UINT>(g_activeLayer), MF_BYCOMMAND);
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(layerMenu), t.layers);
    }

    // Opacity submenu
    HMENU opMenu = CreatePopupMenu();
    int curPct = static_cast<int>(std::lround(g_opacity * 100.0f));
    UINT bestOpCmd = ID_OPACITY_BASE;
    int bestDiff = 999;
    for (size_t i = 0; i < ARRAYSIZE(OPACITY_PRESETS); ++i) {
        wchar_t buf[16]{};
        wsprintfW(buf, L"%d%%", OPACITY_PRESETS[i]);
        AppendMenuW(opMenu, MF_STRING, ID_OPACITY_BASE + static_cast<UINT>(i), buf);
        int diff = std::abs(OPACITY_PRESETS[i] - curPct);
        if (diff < bestDiff) { bestDiff = diff; bestOpCmd = ID_OPACITY_BASE + static_cast<UINT>(i); }
    }
    CheckMenuRadioItem(opMenu, ID_OPACITY_BASE, ID_OPACITY_BASE + ARRAYSIZE(OPACITY_PRESETS) - 1,
                       bestOpCmd, MF_BYCOMMAND);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opMenu), t.opacity);

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (g_autoSwitch ? MF_CHECKED : MF_UNCHECKED), ID_AUTOSWITCH, t.autoSwitch);
    AppendMenuW(menu, MF_STRING | (g_hideUnmatched ? MF_CHECKED : MF_UNCHECKED), ID_HIDE_UNMATCHED, t.hideUnmatched);
    AppendMenuW(menu, MF_STRING | (g_highlightKeys ? MF_CHECKED : MF_UNCHECKED), ID_HIGHLIGHT, t.highlightKeys);
    AppendMenuW(menu, MF_STRING | (g_showKeyIds ? MF_CHECKED : MF_UNCHECKED), ID_SHOW_IDS, t.showKeyIds);
    AppendMenuW(menu, MF_STRING | (g_showSecondaryLayer ? MF_CHECKED : MF_UNCHECKED), ID_SHOW_SECONDARY, t.showSecondary);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_RESET_POS, t.resetPosition);
    AppendMenuW(menu, MF_STRING | (autostartEnabled() ? MF_CHECKED : MF_UNCHECKED), ID_AUTOSTART, t.autostart);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_EXIT, t.exit);

    POINT pt{};
    GetCursorPos(&pt);
    SetForegroundWindow(g_wnd);
    const UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, pt.x, pt.y, 0, g_wnd, nullptr);
    PostMessageW(g_wnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (cmd == ID_SHOW) {
        g_userVisible = !g_userVisible;
        if (!g_userVisible && g_unlocked) setUnlocked(false);
        updateOverlay();
    } else if (cmd == ID_UNLOCK) {
        setUnlocked(!g_unlocked);
    } else if (cmd == ID_AUTOSWITCH) {
        g_autoSwitch = !g_autoSwitch;
        if (!g_autoSwitch) g_matchedApp = true;
        saveRegistrySettings();
        updateOverlay();
    } else if (cmd == ID_HIDE_UNMATCHED) {
        g_hideUnmatched = !g_hideUnmatched;
        saveRegistrySettings();
        updateOverlay();
    } else if (cmd == ID_HIGHLIGHT) {
        g_highlightKeys = !g_highlightKeys;
        g_flashUntil.clear();
        g_secFlashUntil.clear();
        saveRegistrySettings();
        updateOverlay();
    } else if (cmd == ID_SHOW_IDS) {
        g_showKeyIds = !g_showKeyIds;
        saveRegistrySettings();
        updateOverlay();
    } else if (cmd == ID_SHOW_SECONDARY) {
        g_showSecondaryLayer = !g_showSecondaryLayer;
        g_secFlashUntil.clear();
        saveRegistrySettings();
        updateOverlay();
    } else if (cmd == ID_RELOAD) {
        reloadAll(true);
    } else if (cmd == ID_OPEN_FOLDER) {
        const std::wstring& target = dirExists(g_profilesDir) ? g_profilesDir : g_rootDir;
        ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else if (cmd == ID_RESET_POS) {
        g_scale = 1.0f;
        g_hasSavedPos = false;
        updateOverlay(true);
        g_hasSavedPos = true;
        saveRegistrySettings();
    } else if (cmd == ID_AUTOSTART) {
        setAutostart(!autostartEnabled());
    } else if (cmd == ID_EXIT) {
        DestroyWindow(g_wnd);
    } else if (cmd >= ID_PROFILE_BASE && cmd < ID_PROFILE_BASE + g_profiles.size()) {
        g_matchedApp = true;
        g_userVisible = true;
        selectProfile(cmd - ID_PROFILE_BASE, true);
    } else if (cmd >= ID_LAYER_BASE && !g_profiles.empty() &&
               cmd < ID_LAYER_BASE + g_profiles[g_activeProfile].layers.size()) {
        selectLayer(cmd - ID_LAYER_BASE);
    } else if (cmd >= ID_OPACITY_BASE && cmd < ID_OPACITY_BASE + ARRAYSIZE(OPACITY_PRESETS)) {
        g_opacity = static_cast<float>(OPACITY_PRESETS[cmd - ID_OPACITY_BASE]) / 100.0f;
        saveRegistrySettings();
        updateOverlay();
    }
}

// ---------- Window Procedure ----------

LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_HOTKEY:
        if (wp == HOTKEY_TOGGLE) {
            g_userVisible = !g_userVisible;
            if (!g_userVisible && g_unlocked) setUnlocked(false);
            updateOverlay();
        } else if (wp == HOTKEY_LAYER) {
            cycleLayer();
        }
        return 0;

    case WM_APP_KEY:
        onKeyEvent(static_cast<uint32_t>(wp), lp != 0);
        return 0;

    case WM_APP_TAP_RESET:
        g_tapState = {};
        return 0;

    case WM_APP_FG_CHANGE:
        onForegroundChanged(reinterpret_cast<HWND>(wp));
        return 0;

    case WM_APP_FS_CHANGE:
        SetTimer(hwnd, TIMER_RELOAD, 180, nullptr);
        return 0;

    case WM_TIMER:
        if (wp == TIMER_RELOAD) {
            KillTimer(hwnd, TIMER_RELOAD);
            reloadAll(true);
        } else if (wp == TIMER_ANIM) {
            if (g_flashUntil.empty() && g_secFlashUntil.empty()) {
                stopAnimTimer();
            } else {
                updateOverlay();
                if (g_flashUntil.empty() && g_secFlashUntil.empty()) stopAnimTimer();
            }
        }
        return 0;

    case WM_TRAY:
        if (LOWORD(lp) == WM_RBUTTONUP) {
            showTrayMenu();
        } else if (LOWORD(lp) == WM_LBUTTONUP) {
            g_userVisible = !g_userVisible;
            if (!g_userVisible && g_unlocked) setUnlocked(false);
            updateOverlay();
        }
        return 0;

    case WM_LBUTTONDOWN:
        if (g_unlocked) {
            int hitLayer = g_renderer.hitTestLayerPill(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
            if (hitLayer >= 0) {
                selectLayer(static_cast<size_t>(hitLayer));
                return 0;
            }
            g_dragging = true;
            GetCursorPos(&g_dragStartCursor);
            g_dragStartWin = g_pos;
            SetCapture(hwnd);
            return 0;
        }
        break;

    case WM_MOUSEMOVE:
        if (g_unlocked && g_dragging) {
            POINT cur{};
            GetCursorPos(&cur);
            g_pos.x = g_dragStartWin.x + (cur.x - g_dragStartCursor.x);
            g_pos.y = g_dragStartWin.y + (cur.y - g_dragStartCursor.y);
            g_hasSavedPos = true;
            clampPositionToVirtualScreen();
            SetWindowPos(hwnd, HWND_TOPMOST, g_pos.x, g_pos.y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
            return 0;
        }
        break;

    case WM_LBUTTONUP:
        if (g_dragging) {
            g_dragging = false;
            ReleaseCapture();
            saveRegistrySettings();
            return 0;
        }
        break;

    case WM_RBUTTONUP:
        if (g_unlocked) {
            setUnlocked(false);
            saveRegistrySettings();
            return 0;
        }
        break;

    case WM_MOUSEWHEEL:
        if (g_unlocked) {
            short delta = GET_WHEEL_DELTA_WPARAM(wp);
            float step = (delta > 0) ? 0.05f : -0.05f;
            float nextScale = std::clamp(g_scale + step, 0.5f, 2.0f);
            if (std::fabs(nextScale - g_scale) > 0.001f) {
                g_scale = nextScale;
                g_hasSavedPos = true;
                updateOverlay();
                clampPositionToVirtualScreen();
                saveRegistrySettings();
            }
            return 0;
        }
        break;

    case WM_KEYDOWN:
        if (g_unlocked && wp == VK_ESCAPE) {
            setUnlocked(false);
            saveRegistrySettings();
            return 0;
        }
        break;

    case WM_DPICHANGED:
        updateOverlay();
        return 0;

    case WM_DISPLAYCHANGE:
        clampPositionToVirtualScreen();
        updateOverlay();
        return 0;

    case WM_DESTROY:
        UnregisterHotKey(hwnd, HOTKEY_TOGGLE);
        UnregisterHotKey(hwnd, HOTKEY_LAYER);
        stopAnimTimer();
        KillTimer(hwnd, TIMER_RELOAD);
        trayIcon(NIM_DELETE);
        PostQuitMessage(0);
        return 0;
    }

    if (msg == g_taskbarCreated && msg != 0) {
        trayIcon(NIM_ADD);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

} // namespace

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"GhostPad.SingleInstance");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (mutex) CloseHandle(mutex);
        return 0;
    }

    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    resolveAppDirs();
    loadRegistrySettings();
    if (autostartEnabled()) setAutostart(true);

    if (!g_renderer.init()) {
        if (SUCCEEDED(comHr)) CoUninitialize();
        if (mutex) CloseHandle(mutex);
        return 1;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = wndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_SIZEALL);
    wc.lpszClassName = L"GhostPadOverlayWnd";
    RegisterClassExW(&wc);

    const DWORD exStyle = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
    g_wnd = CreateWindowExW(exStyle, wc.lpszClassName, L"GhostPad", WS_POPUP,
                            0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
    if (!g_wnd) {
        g_renderer.shutdown();
        if (SUCCEEDED(comHr)) CoUninitialize();
        if (mutex) CloseHandle(mutex);
        return 1;
    }

    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_icon = loadAppIcon(inst);
    trayIcon(NIM_ADD);

    // Initial load: config.json sets defaults unless overridden by saved registry settings
    g_config = gp::loadConfig(g_configPath);
    DWORD dummy = 0;
    if (!regReadDword(L"Opacity", dummy) && g_config.hasOpacity) g_opacity = g_config.opacity;
    if (!regReadDword(L"Scale", dummy) && g_config.hasScale) g_scale = g_config.scale;
    if (!regReadDword(L"AutoSwitch", dummy) && g_config.hasAutoSwitch) g_autoSwitch = g_config.autoSwitch;
    if (!regReadDword(L"HideUnmatched", dummy) && g_config.hasHideWhenNoMatch) g_hideUnmatched = g_config.hideWhenNoMatch;
    if (!regReadDword(L"HighlightKeys", dummy) && g_config.hasHighlightKeys) g_highlightKeys = g_config.highlightKeys;
    if (!regReadDword(L"ShowKeyIds", dummy) && g_config.hasShowKeyIds) g_showKeyIds = g_config.showKeyIds;
    if (!regReadDword(L"ShowSecondary", dummy) && g_config.hasShowSecondaryLayer) g_showSecondaryLayer = g_config.showSecondaryLayer;

    reloadAll(false);
    if (!g_hasSavedPos) {
        updateOverlay(true);
        g_hasSavedPos = true;
    }
    onForegroundChanged(GetForegroundWindow());

    HHOOK kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, keyboardProc, inst, 0);
    HHOOK msHook = SetWindowsHookExW(WH_MOUSE_LL, mouseProc, inst, 0);
    HWINEVENTHOOK fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                           nullptr, winEventProc, 0, 0,
                                           WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    g_stopWatchEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopWatchEvent) {
        g_watchThread = CreateThread(nullptr, 0, watchThreadProc, nullptr, 0, nullptr);
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_stopWatchEvent) SetEvent(g_stopWatchEvent);
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, 1500);
        CloseHandle(g_watchThread);
    }
    if (g_stopWatchEvent) CloseHandle(g_stopWatchEvent);

    if (fgHook) UnhookWinEvent(fgHook);
    if (msHook) UnhookWindowsHookEx(msHook);
    if (kbHook) UnhookWindowsHookEx(kbHook);
    if (g_icon) DestroyIcon(g_icon);
    g_renderer.shutdown();
    if (SUCCEEDED(comHr)) CoUninitialize();
    if (mutex) CloseHandle(mutex);
    return 0;
}
