// ==WindhawkMod==
// @id              shell-font-manager
// @name            Shell Font Manager
// @description     分区调整系统界面字体、字重和字号，支持资源管理器和桌面图标
// @version         1.1.0
// @author          Alexinst
// @github          https://github.com/Alexinst
// @homepage        https://github.com/Alexinst/shell-font-manager
// @license         MIT
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         TextInputHost.exe
// @include         SystemSettings.exe
// @compilerOptions -lgdi32 -luxtheme -ldwrite
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Shell Font Manager

按区域调整 Windows 界面的字体、字重和字号。模块使用已安装的字体，不附带字体文件。

首次启用时，字体名留空，界面沿用原字体。请在设置中填写全局字体家族名，或只给一个区域指定字体。
使用其他字体替换工具时，请避免同时修改相同的界面。

- 分区字体留空时继承全局字体。两处都留空时该区不做替换，也不调整字重或字号。
- 分区字重填 -1 继承全局值，填 0 保留应用请求的字重。实际效果取决于字体提供的字重。
- 分区字号填 0 继承全局值，100 表示原始大小。经典列表与现代控件分别使用 GDI 和 DirectWrite。
- 网页内容、自绘文字以及部分图标和特殊文字可能不受影响。

保存后可新开窗口查看效果。若旧窗口或桌面仍保留原字号，先完成文件操作，再手动重启资源管理器。
禁用后重新打开相关窗口即可恢复。不要反复开关缩放，以免旧窗口重复使用已缩放的字体。

Based on [Change More Fonts 1.3.0](https://windhawk.net/mods/change-more-fonts) by xh1le
and [Shell Font Changer Plus 1.4.2](https://windhawk.net/mods/shell-font-changer-plus) by DavidHiFi.
Credits to Gabriela Cristei (Explorer Font Changer) and wodenwhel (Explorer Font Size Changer).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
  - FontFamily: ""
    $name: 全局字体家族
    $description: 填写已安装的字体家族名。全局和分区均留空的区域保持原样。
  - FontWeight: 0
    $name: 常规字重
    $description: 0 沿用应用字重，100 至 900 指定字重。实际效果取决于字体支持的字重。
  - TextSize: 100
    $name: 默认字号（%）
    $description: 100 保持原大小，可调范围 75 至 200。分区字号为 0 时继承这里的值。
  - ForceBaseWeight: false
    $name: 粗体也使用指定字重
    $description: 建议关闭，保留应用原有的标题和正文层次。
  $name: 全局默认值
- ExplorerClassic:
  - Enabled: true
    $name: 启用此区域
    $description: 适用于 explorer.exe 的传统 GDI 文字。可单独设置桌面图标和文件列表共用的字号。
  - FontFamily: ""
    $name: 字体家族
    $description: 留空继承全局字体。若指定字体不可用，保留原字体。
  - FontWeight: -1
    $name: 字重
    $description: -1 继承全局，0 沿用应用，100 至 900 指定字重。
  - TextSize: 0
    $name: 字号（%）
    $description: 0 继承全局，100 保留原字号，可调范围 75 至 200。字号过大可能截断。
  $name: 资源管理器列表、左侧导航与桌面图标
- ExplorerModern:
  - Enabled: true
    $name: 启用此区域
    $description: 适用于 explorer.exe 的 DirectWrite 文字，包括部分地址栏、工具栏和任务栏文字。
  - FontFamily: ""
    $name: 字体家族
    $description: 留空继承全局字体。若指定字体不可用，保留原字体。
  - FontWeight: -1
    $name: 字重
    $description: -1 继承全局，0 沿用应用，100 至 900 指定字重。
  - TextSize: 0
    $name: 字号（%）
    $description: 0 继承全局，100 保留原字号，可调范围 75 至 200。字号过大可能截断。
  $name: 资源管理器顶部与现代控件
- SettingsApp:
  - Enabled: true
    $name: 启用此区域
    $description: 适用于 SystemSettings.exe，包含设置页及侧栏。
  - FontFamily: ""
    $name: 字体家族
    $description: 留空继承全局字体。若指定字体不可用，保留原字体。
  - FontWeight: -1
    $name: 字重
    $description: -1 继承全局，0 沿用应用，100 至 900 指定字重。
  - TextSize: 0
    $name: 字号（%）
    $description: 0 继承全局，100 保留原字号，可调范围 75 至 200。字号过大可能截断。
  $name: Windows 设置
- StartMenu:
  - Enabled: true
    $name: 启用此区域
    $description: 适用于 StartMenuExperienceHost.exe。
  - FontFamily: ""
    $name: 字体家族
    $description: 留空继承全局字体。若指定字体不可用，保留原字体。
  - FontWeight: -1
    $name: 字重
    $description: -1 继承全局，0 沿用应用，100 至 900 指定字重。
  - TextSize: 0
    $name: 字号（%）
    $description: 0 继承全局，100 保留原字号，可调范围 75 至 200。字号过大可能截断。
  $name: 开始菜单
- OtherShell:
  - Enabled: true
    $name: 启用此区域
    $description: 适用于 SearchHost、ShellExperienceHost、ShellHost 和 TextInputHost。网页内容可能不变。
  - FontFamily: ""
    $name: 字体家族
    $description: 留空继承全局字体。若指定字体不可用，保留原字体。
  - FontWeight: -1
    $name: 字重
    $description: -1 继承全局，0 沿用应用，100 至 900 指定字重。
  - TextSize: 0
    $name: 字号（%）
    $description: 0 继承全局，100 保留原字号，可调范围 75 至 200。字号过大可能截断。
  $name: 搜索、通知与输入界面
- Rendering:
  - RefreshWindows: true
    $name: 保存后通知窗口更新字体
    $description: 仅通知现有控件更新，不自动重启进程。
  $name: 刷新
*/
// ==/WindhawkModSettings==

/*
MIT License
Copyright (c) xh1le (Change More Fonts)
Copyright (c) DavidHiFi (Shell Font Changer Plus)
Copyright (c) 2026 Alex

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <uxtheme.h>
#include <cmath>
#include <dwrite.h>
#include <dwrite_2.h>
#include <dwrite_3.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Microsoft::WRL::ComPtr;

constexpr int kGdiSampleWeights[] = {100, 200, 300, 350, 400, 500,
                                     600, 700, 800, 900, 1000};

constexpr const wchar_t* kDefaultReplaceFamilies[] = {
    // Windows shell font families.
    L"Segoe UI",
    L"Segoe UI Variable",
    L"Segoe UI VF",
    L"Segoe UI Variable Text",
    L"Segoe UI Variable Display",
    L"Segoe UI Variable Small",
    L"Segoe UI Variable Text Semibold",
    L"Segoe UI Variable Display Semibold",
    L"Segoe UI Variable Small Semibold",
    L"Segoe UI Variable Text Light",
    L"Segoe UI Variable Display Light",
    L"Segoe UI Variable Text Semilight",
    L"Segoe UI Variable Display Semilight",
    L"Segoe UI Semibold",
    L"Segoe UI Semilight",
    L"Segoe UI Light",
    L"Segoe UI Bold",
    L"Segoe UI Black",
    // Classic Win32 UI faces.
    L"Tahoma",
    L"Microsoft Sans Serif",
    L"MS Shell Dlg",
    L"MS Shell Dlg 2",
    L"MS Sans Serif",
    // Japanese UI faces (document faces are intentionally excluded).
    L"Yu Gothic UI",
    L"Meiryo UI",
    L"MS UI Gothic",
};

constexpr const wchar_t* kProtectedScriptFamilies[] = {
    // Japanese document faces.
    L"Yu Gothic",
    L"Yu Mincho",
    L"Meiryo",
    L"MS Gothic",
    L"MS Mincho",
    L"MS PGothic",
    L"MS PMincho",
    // CJK faces with distinct glyph coverage.
    L"Microsoft YaHei",
    L"Microsoft YaHei UI",
    L"Microsoft JhengHei",
    L"SimSun",
    L"NSimSun",
    L"SimHei",
    L"KaiTi",
    L"FangSong",
    L"MingLiU",
    L"PMingLiU",
    L"Malgun Gothic",
    L"Gulim",
    L"Batang",
    L"Dotum",
    L"Leelawadee",
    L"Leelawadee UI",
    // Fonts used for particular writing systems.
    L"Nirmala UI",
    L"Mangal",
    L"Kokila",
    L"Utsaah",
    L"Aparajita",
    L"Sangam MN",
    L"Gautami",
    L"Vrinda",
    L"Shonar Bangla",
    L"Bangla UI",
    L"Iskoola Pota",
    L"Kartika",
    L"Raavi",
    L"Latha",
    L"Tunga",
    L"Shruti",
    L"Kalinga",
    L"Myanmar Text",
    L"Myanmar UI",
    L"Khmer UI",
    L"Lao UI",
    L"DokChampa",
    L"Ebrima",
    L"Gadugi",
    L"Microsoft Himalaya",
    // Arabic and Hebrew faces.
    L"Arabic Typesetting",
    L"Traditional Arabic",
    L"Simplified Arabic",
    L"Sakkal Majalla",
    L"Aldhabi",
    L"Urdu Typesetting",
    L"Andalus",
    L"Arabic Transparent",
    L"David",
    L"Narkisim",
    L"FrankRuehl",
    L"Miriam",
    L"Miriam Fixed",
    L"Rod",
    L"Arial Hebrew",
    L"Arial Unicode MS",
};

struct Settings {
    bool explorer = false;
    int classicScale = 100;
    int classicWeight = -1;
    std::wstring classicFamily;
    std::wstring fontFamily;
    std::wstring processFontFamily;
    // Used in classic dialogs instead of fontFamily when it isn't empty.
    std::wstring dialogFontFamily;
    int fontWeight = 0;
    // Percentage applied to text that switches to a replacement family.
    int fontScale = 100;
    bool forceBaseWeight = false;
    bool refreshWindows = true;
    bool disableMod = false;
    bool disableGdi = false;
    bool disableGdiDrawing = false;
    bool disableDirectWrite = false;
    bool replaceAllFonts = false;
    bool replaceListedOnly = false;
    bool replaceMonospace = false;
    std::vector<std::wstring> additionalFamilies;
    std::vector<std::wstring> extraExcludedFamilies;
};

struct ReplacementFont {
    std::wstring family;
    std::wstring dwFamily;
    std::array<std::wstring, std::size(kGdiSampleWeights)> gdiFaces;
};

struct FontReplacementRule {
    std::wstring source;
    ReplacementFont replacement;
};

struct Runtime {
    Settings settings;
    ReplacementFont defaultFont;
    // GDI faces for classic dialogs. Empty when they use the default font.
    ReplacementFont dialogFont;
    std::vector<FontReplacementRule> fontRules;
    // Configured families an enabled renderer couldn't find. A font installed
    // for one user can become available after the shell has started.
    std::vector<std::wstring> missingGdiFamilies;
    std::vector<std::wstring> missingDwFamilies;
    // Neither renderer found one of the families, so it isn't installed yet.
    bool awaitingInstall = false;
    bool dwValid = false;
    bool gdiValid = false;
    std::vector<std::wstring> replaceFamilies;
    std::vector<std::wstring> excludedFamilies;
    // The system collection used to resolve the families above. Fallback
    // hooks map text against it when the caller's collection lacks the
    // replacement, so they never touch the factory from a hook.
    ComPtr<IDWriteFontCollection> dwCollection;
};

std::shared_ptr<const Runtime> g_runtime;
SRWLOCK g_runtimeLock = SRWLOCK_INIT;
std::atomic<bool> g_runtimeAvailable{false};
thread_local bool t_internal = false;

// Declared early because GDI face verification uses it before the hook
// section below.
using CreateFontIndirectW_t = decltype(&CreateFontIndirectW);
CreateFontIndirectW_t g_origCreateFontIndirectW = nullptr;

struct InternalScope {
    bool previous;
    InternalScope() : previous(t_internal) { t_internal = true; }
    ~InternalScope() { t_internal = previous; }
    InternalScope(const InternalScope&) = delete;
    InternalScope& operator=(const InternalScope&) = delete;
};

std::shared_ptr<const Runtime> GetRuntimeSnapshot() {
    if (!g_runtimeAvailable.load(std::memory_order_acquire)) {
        return nullptr;
    }
    AcquireSRWLockShared(&g_runtimeLock);
    auto runtime = g_runtime;
    ReleaseSRWLockShared(&g_runtimeLock);
    return runtime;
}

void PublishRuntime(std::shared_ptr<const Runtime> runtime) noexcept {
    AcquireSRWLockExclusive(&g_runtimeLock);
    g_runtime.swap(runtime);
    g_runtimeAvailable.store(g_runtime != nullptr, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_runtimeLock);
}

// ---------------------------------------------------------------------------
// String helpers
// ---------------------------------------------------------------------------

std::wstring ReadStringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(L"%s", name).get();
}

std::wstring Trim(std::wstring value) {
    size_t begin = 0;
    while (begin < value.size() && iswspace(value[begin])) {
        begin++;
    }
    size_t end = value.size();
    while (end > begin && iswspace(value[end - 1])) {
        end--;
    }
    return value.substr(begin, end - begin);
}

std::wstring ToLower(std::wstring value) {
    for (auto& ch : value) {
        ch = static_cast<wchar_t>(towlower(ch));
    }
    return value;
}

bool EqualsCI(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        if (towlower(a[i]) != towlower(b[i])) {
            return false;
        }
    }
    return true;
}

bool StartsWithCI(std::wstring_view text, std::wstring_view prefix) {
    if (text.size() < prefix.size()) {
        return false;
    }
    return EqualsCI(text.substr(0, prefix.size()), prefix);
}

bool ContainsCI(std::wstring_view text, std::wstring_view needle) {
    if (needle.empty() || text.size() < needle.size()) {
        return false;
    }
    for (size_t i = 0; i + needle.size() <= text.size(); i++) {
        if (EqualsCI(text.substr(i, needle.size()), needle)) {
            return true;
        }
    }
    return false;
}

std::vector<std::wstring> SplitList(std::wstring_view text) {
    std::vector<std::wstring> result;
    std::wstring current;
    for (wchar_t ch : text) {
        if (ch == L',' || ch == L';' || ch == L'\r' || ch == L'\n') {
            auto item = Trim(current);
            if (!item.empty()) {
                result.push_back(std::move(item));
            }
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    auto item = Trim(current);
    if (!item.empty()) {
        result.push_back(std::move(item));
    }
    return result;
}

void AddUnique(std::vector<std::wstring>& list, std::wstring value) {
    value = ToLower(Trim(std::move(value)));
    if (value.empty()) {
        return;
    }
    if (std::find(list.begin(), list.end(), value) == list.end()) {
        list.push_back(std::move(value));
    }
}

std::wstring GetProcessPath() {
    std::vector<wchar_t> path(32768);
    DWORD length = GetModuleFileNameW(nullptr, path.data(),
                                      static_cast<DWORD>(path.size()));
    if (!length || length >= path.size()) {
        return {};
    }
    return std::wstring(path.data(), length);
}

std::wstring GetProcessBaseName() {
    auto path = GetProcessPath();
    size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        path = path.substr(slash + 1);
    }
    return ToLower(path);
}

// ---------------------------------------------------------------------------
// Process scope
// ---------------------------------------------------------------------------

// Process eligibility is independent of the per-area switches.
constexpr const wchar_t* kShellProcesses[] = {
    L"explorer.exe",       L"startmenuexperiencehost.exe",
    L"searchhost.exe",     L"shellexperiencehost.exe",
    L"shellhost.exe",      L"textinputhost.exe",
    L"systemsettings.exe",
};

bool IsSupportedShellProcess(std::wstring_view name) {
    for (auto target : kShellProcesses) {
        if (EqualsCI(name, target)) return true;
    }
    return false;
}

// Font classification
// ---------------------------------------------------------------------------

bool IsMonospaceName(std::wstring_view lowerName) {
    static constexpr const wchar_t* kExact[] = {
        L"consolas",
        L"courier",
        L"courier new",
        L"lucida console",
        L"lucida sans typewriter",
        L"cascadia mono",
        L"cascadia code",
        L"fira code",
        L"fira mono",
        L"source code pro",
        L"inconsolata",
        L"anonymous pro",
        L"hack",
        L"iosevka",
        L"cousine",
        L"terminal",
        L"fixedsys",
        L"ms gothic",
        L"ms mincho",
        L"nsimsun",
        L"simsun",
        L"mingliu",
        L"pmingliu",
        L"batang",
        L"gulim",
        L"dotum",
    };
    for (auto exact : kExact) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    // "Monotype" is a vendor prefix, not a monospace marker. Keep the common
    // proportional Monotype faces out of the false-positive set before the
    // broad "mono" substring check below.
    if (ContainsCI(lowerName, L"monotype") &&
        !ContainsCI(lowerName, L"mono ") && !ContainsCI(lowerName, L" mono")) {
        return false;
    }
    static constexpr const wchar_t* kParts[] = {
        L"mono", L"console", L"courier", L"fixed", L"terminal",
    };
    for (auto part : kParts) {
        if (ContainsCI(lowerName, part)) {
            return true;
        }
    }
    return false;
}

bool IsSymbolName(std::wstring_view lowerName) {
    static constexpr const wchar_t* kExact[] = {
        L"symbol",
        L"marlett",
        L"wingdings",
        L"wingdings 2",
        L"wingdings 3",
        L"webdings",
        L"segoe ui symbol",
        L"segoe ui emoji",
        L"segoe ui historic",
        L"segoe fluent icons",
        L"segoe mdl2 assets",
        L"cambria math",
    };
    for (auto exact : kExact) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    static constexpr const wchar_t* kParts[] = {
        L"symbol",  L"emoji",     L"mdl2",     L"fluent icons",
        L"marlett", L"wingdings", L"webdings",
    };
    for (auto part : kParts) {
        if (ContainsCI(lowerName, part)) {
            return true;
        }
    }
    return false;
}

bool IsProtectedScriptName(std::wstring_view lowerName) {
    for (auto exact : kProtectedScriptFamilies) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    static constexpr const wchar_t* kPrefixes[] = {
        L"microsoft yahei", L"microsoft jhenghei", L"malgun gothic",
        L"noto sans cjk",   L"noto serif cjk",     L"source han",
        L"dengxian",
    };
    for (auto prefix : kPrefixes) {
        if (StartsWithCI(lowerName, prefix)) {
            return true;
        }
    }
    return false;
}

bool IsUnsupportedCharset(BYTE charset) {
    switch (charset) {
        case SYMBOL_CHARSET:
        case OEM_CHARSET:
        case MAC_CHARSET:
        case THAI_CHARSET:
        case HEBREW_CHARSET:
        case ARABIC_CHARSET:
        case VIETNAMESE_CHARSET:
        case GB2312_CHARSET:
        case CHINESEBIG5_CHARSET:
        case HANGEUL_CHARSET:
        case JOHAB_CHARSET:
            return true;
        default:
            return false;
    }
}

// A family pattern is an exact name, or a prefix followed by a single '*'
// such as "Segoe UI Variable*".
bool IsFamilyPattern(std::wstring_view pattern) {
    return pattern.size() > 1 && pattern.back() == L'*';
}

bool MatchesFamilyPattern(std::wstring_view family, std::wstring_view pattern) {
    if (IsFamilyPattern(pattern)) {
        return StartsWithCI(family, pattern.substr(0, pattern.size() - 1));
    }
    return EqualsCI(family, pattern);
}

// Rejects patterns that would match every family, such as "*".
bool IsUsableFamilyPattern(std::wstring_view pattern) {
    return pattern.find_first_not_of(L"* \t") != std::wstring_view::npos;
}

bool IsExcludedFamily(const std::wstring& lowerName, const Runtime& rt) {
    for (const auto& excluded : rt.excludedFamilies) {
        if (MatchesFamilyPattern(lowerName, excluded)) {
            return true;
        }
    }
    return false;
}

bool IsProtectedFamily(const std::wstring& lowerName, BYTE charset,
                       bool fixedPitch, const Runtime& rt, bool explicitRule) {
    return lowerName.empty() || lowerName[0] == L'@' ||
           IsUnsupportedCharset(charset) ||
           (!explicitRule && !rt.settings.replaceMonospace &&
            (fixedPitch || IsMonospaceName(lowerName))) ||
           IsSymbolName(lowerName) || IsProtectedScriptName(lowerName) ||
           IsExcludedFamily(lowerName, rt);
}

bool IsTargetFamily(std::wstring_view name, const ReplacementFont& font) {
    return !name.empty() &&
           (EqualsCI(name, font.family) ||
            EqualsCI(name, font.dwFamily) ||
            std::any_of(font.gdiFaces.begin(), font.gdiFaces.end(),
                        [name](const auto& face) { return EqualsCI(name, face); }));
}

const ReplacementFont* FindRuleReplacement(std::wstring_view family,
                                           const Runtime& rt) {
    for (const auto& rule : rt.fontRules) {
        if (MatchesFamilyPattern(family, rule.source)) {
            return &rule.replacement;
        }
    }
    return nullptr;
}

bool IsListedSourceFamily(std::wstring_view family, const Runtime& rt) {
    return std::any_of(rt.replaceFamilies.begin(), rt.replaceFamilies.end(),
                       [family](const auto& name) {
                           return MatchesFamilyPattern(family, name);
                       });
}

const ReplacementFont* SelectReplacement(std::wstring_view family,
                                         const Runtime& rt, bool latePass) {
    // Apps can create another font from a LOGFONT that already has the
    // replacement face. Keep rule destinations on creation and draw paths.
    for (const auto& rule : rt.fontRules) {
        if (IsTargetFamily(family, rule.replacement)) {
            return nullptr;
        }
    }
    bool isDefaultFont = IsTargetFamily(family, rt.defaultFont);
    if (const auto* ruleFont = FindRuleReplacement(family, rt)) {
        return latePass && isDefaultFont ? nullptr : ruleFont;
    }
    if (IsListedSourceFamily(family, rt) ||
        (!rt.settings.replaceListedOnly && (rt.settings.replaceAllFonts || isDefaultFont))) {
        return &rt.defaultFont;
    }
    return nullptr;
}

const std::wstring& GdiFaceForWeight(const ReplacementFont& font, int weight) {
    weight = weight == FW_DONTCARE ? FW_NORMAL : std::clamp(weight, 100, 1000);
    auto begin = std::begin(kGdiSampleWeights);
    auto above = std::lower_bound(begin, std::end(kGdiSampleWeights), weight);
    if (above != begin && weight - above[-1] < *above - weight) {
        above--;
    }
    return font.gdiFaces[above - begin];
}

struct FamilySuffix {
    std::wstring_view text;
    int weight;
};

const FamilySuffix* FindFamilySuffix(std::wstring_view family) {
    static constexpr FamilySuffix suffixes[] = {
        {L" extra light", 200}, {L" extralight", 200},
        {L" ultra light", 200}, {L" ultralight", 200},
        {L" semi light", 350},  {L" semilight", 350},
        {L" semi bold", 600},   {L" semibold", 600},
        {L" demi bold", 600},   {L" demibold", 600},
        {L" extra bold", 800},  {L" extrabold", 800},
        {L" ultra bold", 800},  {L" ultrabold", 800},
        {L" extra black", 950}, {L" extrablack", 950},
        {L" thin", 100},        {L" light", 300},
        {L" regular", 400},     {L" normal", 400},
        {L" book", 400},        {L" medium", 500},
        {L" bold", 700},        {L" black", 900},
        {L" heavy", 900},       {L" italic", 0},
        {L" oblique", 0},
    };
    for (const auto& suffix : suffixes) {
        if (family.size() > suffix.text.size() && family.ends_with(suffix.text)) {
            return &suffix;
        }
    }
    return nullptr;
}

int NamedFontWeight(std::wstring_view lowerFamily) {
    const auto* suffix = FindFamilySuffix(lowerFamily);
    return suffix ? suffix->weight : 0;
}

int SourceWeight(int namedWeight, int requestedWeight) {
    if (namedWeight && (requestedWeight == FW_DONTCARE || requestedWeight == FW_NORMAL)) {
        return namedWeight;
    }
    return requestedWeight;
}

int ChooseGdiWeight(int originalWeight, const Runtime& rt) {
    if (rt.settings.fontWeight == 0 ||
        (originalWeight >= 600 && !rt.settings.forceBaseWeight)) {
        return originalWeight;
    }
    return rt.settings.fontWeight;
}

DWRITE_FONT_WEIGHT ChooseDWriteWeight(DWRITE_FONT_WEIGHT originalWeight,
                                      int namedWeight,
                                      const Runtime& rt) {
    return static_cast<DWRITE_FONT_WEIGHT>(
        ChooseGdiWeight(SourceWeight(namedWeight, originalWeight), rt));
}

// ---------------------------------------------------------------------------
// Logging
// ---------------------------------------------------------------------------

void LogInitInfo(const Runtime& rt, const std::wstring& processName) {
    Wh_Log(L"Shell Font Manager in %s", processName.c_str());
    Wh_Log(L"Main area family='%s' weight=%d forceBaseWeight=%d size=%d%%",
           rt.defaultFont.family.c_str(), rt.settings.fontWeight,
           rt.settings.forceBaseWeight ? 1 : 0, rt.settings.fontScale);
    Wh_Log(L"DirectWrite family='%s' active=%d", rt.defaultFont.dwFamily.c_str(),
           rt.dwValid && !rt.settings.disableMod && !rt.settings.disableDirectWrite);
    Wh_Log(L"GDI regular face='%s' bold face='%s' active=%d",
           GdiFaceForWeight(rt.defaultFont, FW_NORMAL).c_str(),
           GdiFaceForWeight(rt.defaultFont, FW_BOLD).c_str(),
           rt.gdiValid && !rt.settings.disableMod && !rt.settings.disableGdi);
    if (!GdiFaceForWeight(rt.dialogFont, FW_NORMAL).empty()) {
        Wh_Log(L"Classic dialog face='%s'",
               GdiFaceForWeight(rt.dialogFont, FW_NORMAL).c_str());
    }
    for (const auto& rule : rt.fontRules) {
        Wh_Log(L"Rule '%s' -> '%s' (GDI='%s', DirectWrite='%s')",
               rule.source.c_str(), rule.replacement.family.c_str(),
               GdiFaceForWeight(rule.replacement, FW_NORMAL).c_str(),
               rule.replacement.dwFamily.c_str());
    }
    Wh_Log(
        L"Known limits: WebView2 content and layout ranges with custom font "
        L"collections lacking the target family. DWM title bars are outside this module.");
}

// ---------------------------------------------------------------------------
// GDI face resolution
// ---------------------------------------------------------------------------

struct GdiCandidate {
    std::wstring name;
    std::wstring base;
    bool italic;
};

struct GdiFontCatalog {
    HDC dc;
    std::unordered_map<std::wstring, GdiCandidate> candidates;
    bool failed = false;

    explicit GdiFontCatalog(bool enabled)
        : dc(enabled ? CreateCompatibleDC(nullptr) : nullptr) {}
    ~GdiFontCatalog() {
        if (dc) {
            DeleteDC(dc);
        }
    }
    GdiFontCatalog(const GdiFontCatalog&) = delete;
    GdiFontCatalog& operator=(const GdiFontCatalog&) = delete;
};

int CALLBACK GdiEnumProc(const LOGFONTW* logFont,
                         const TEXTMETRICW*, DWORD, LPARAM lParam) {
    auto& catalog = *reinterpret_cast<GdiFontCatalog*>(lParam);
    try {
        std::wstring name(logFont->lfFaceName,
                          wcsnlen(logFont->lfFaceName, LF_FACESIZE));
        if (name.empty() || name[0] == L'@') {
            return 1;
        }
        auto lower = ToLower(name);
        auto [entry, inserted] = catalog.candidates.try_emplace(lower);
        if (inserted) {
            auto* suffix = FindFamilySuffix(lower);
            entry->second = {std::move(name),
                             suffix ? lower.substr(0, lower.size() - suffix->text.size())
                                    : std::wstring(),
                             logFont->lfItalic != 0};
        } else if (!logFont->lfItalic) {
            entry->second.italic = false;
        }
        return 1;
    } catch (...) {
        catalog.failed = true;
        return 0;
    }
}

void EnumerateGdiFonts(GdiFontCatalog& catalog) {
    LOGFONTW filter{};
    filter.lfCharSet = DEFAULT_CHARSET;
    int result = EnumFontFamiliesExW(catalog.dc, &filter, GdiEnumProc,
                                     reinterpret_cast<LPARAM>(&catalog), 0);
    if (!result || catalog.failed) {
        catalog.failed = true;
        Wh_Log(L"GDI font enumeration did not complete");
    }
}

int GetRealizedGdiWeight(HDC dc, const std::wstring& face, int weight) {
    LOGFONTW logFont = {};
    logFont.lfHeight = -16;
    logFont.lfWeight = weight;
    logFont.lfCharSet = DEFAULT_CHARSET;
    wcsncpy_s(logFont.lfFaceName, face.c_str(), _TRUNCATE);

    HFONT font = nullptr;
    if (g_origCreateFontIndirectW) {
        font = g_origCreateFontIndirectW(&logFont);
    } else {
        font = CreateFontIndirectW(&logFont);
    }
    if (!font) {
        return -1;
    }

    int realizedWeight = -1;
    HGDIOBJ old = SelectObject(dc, font);
    if (old && old != HGDI_ERROR) {
        wchar_t selected[LF_FACESIZE] = {};
        TEXTMETRICW metrics{};
        if (GetTextFaceW(dc, LF_FACESIZE, selected) > 0 &&
            EqualsCI(selected, face) && GetTextMetricsW(dc, &metrics)) {
            realizedWeight = metrics.tmWeight;
        }
        SelectObject(dc, old);
    }
    DeleteObject(font);
    return realizedWeight;
}

std::wstring ChooseGdiFace(HDC dc, const std::vector<const GdiCandidate*>& candidates,
                           int targetWeight, const std::wstring& family) {
    int weight = GetRealizedGdiWeight(dc, family, targetWeight);
    std::wstring best = weight >= 0 ? family : L"";
    int bestDistance = weight >= 0 ? std::abs(weight - targetWeight) : INT_MAX;
    for (const auto& candidate : candidates) {
        if (!bestDistance) {
            break;
        }
        if (candidate->italic || EqualsCI(candidate->name, family)) {
            continue;
        }
        weight = GetRealizedGdiWeight(dc, candidate->name, targetWeight);
        if (weight >= 0 && std::abs(weight - targetWeight) < bestDistance) {
            best = candidate->name;
            bestDistance = std::abs(weight - targetWeight);
        }
    }
    return best;
}

bool ResolveGdiFaces(ReplacementFont& font, const GdiFontCatalog& catalog) {
    if (font.family.size() >= LF_FACESIZE) {
        Wh_Log(L"Font family '%s' is too long for GDI (maximum %d characters)",
               font.family.c_str(), LF_FACESIZE - 1);
        return false;
    }
    if (!catalog.dc || catalog.failed) {
        return false;
    }

    auto lower = ToLower(font.family);
    std::vector<const GdiCandidate*> candidates;
    for (const auto& [name, candidate] : catalog.candidates) {
        if (name == lower || candidate.base == lower) {
            candidates.push_back(&candidate);
        }
    }
    if (candidates.empty()) {
        Wh_Log(L"No GDI face matching '%s' was found", font.family.c_str());
        return false;
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const auto* a, const auto* b) { return a->name < b->name; });

    auto regular = ChooseGdiFace(catalog.dc, candidates, FW_NORMAL, font.family);
    if (regular.empty()) {
        Wh_Log(L"Could not verify a GDI face for '%s'", font.family.c_str());
        return false;
    }

    for (size_t i = 0; i < font.gdiFaces.size(); i++) {
        int weight = kGdiSampleWeights[i];
        auto face = weight == FW_NORMAL
                        ? regular
                        : ChooseGdiFace(catalog.dc, candidates, weight, font.family);
        font.gdiFaces[i] = face.empty() ? regular : std::move(face);
    }
    return true;
}

// ---------------------------------------------------------------------------
// DirectWrite helpers
// ---------------------------------------------------------------------------

IDWriteFactory* g_dwFactory = nullptr;
HMODULE g_dwModule = nullptr;
bool g_gdiHooksInstalled = false;
bool g_dwHooksInstalled = false;

std::wstring GetLocalizedFamilyName(IDWriteLocalizedStrings* names) {
    if (!names) {
        return {};
    }
    UINT32 index = 0;
    BOOL exists = FALSE;
    names->FindLocaleName(L"en-us", &index, &exists);
    if (!exists) {
        index = 0;
    }
    UINT32 length = 0;
    if (FAILED(names->GetStringLength(index, &length)) || length == 0 ||
        length > 256) {
        return {};
    }
    std::wstring result(length + 1, L'\0');
    if (FAILED(names->GetString(index, result.data(), length + 1))) {
        return {};
    }
    result.resize(length);
    return result;
}

std::wstring GetFamilyName(IDWriteFontFamily* family) {
    ComPtr<IDWriteLocalizedStrings> names;
    if (!family || FAILED(family->GetFamilyNames(names.GetAddressOf()))) {
        return {};
    }
    return GetLocalizedFamilyName(names.Get());
}

bool FindDWriteFamilyExact(IDWriteFontCollection* collection,
                           const std::wstring& name,
                           std::wstring* result) {
    if (!collection || name.empty()) {
        return false;
    }
    UINT32 index = 0;
    BOOL exists = FALSE;
    if (FAILED(collection->FindFamilyName(name.c_str(), &index, &exists)) ||
        !exists) {
        return false;
    }
    IDWriteFontFamily* family = nullptr;
    if (FAILED(collection->GetFontFamily(index, &family)) || !family) {
        return false;
    }
    auto actual = GetFamilyName(family);
    family->Release();
    if (actual.empty()) {
        actual = name;
    }
    *result = std::move(actual);
    return true;
}

std::wstring StripWeightSuffix(const std::wstring& name) {
    auto lower = ToLower(name);
    auto* suffix = FindFamilySuffix(lower);
    return suffix ? Trim(name.substr(0, name.size() - suffix->text.size())) : name;
}

// Finds a family by name, or by name without a weight suffix such as Medium.
bool FindDWriteFamily(IDWriteFontCollection* collection, const std::wstring& name,
                      std::wstring* result) {
    if (FindDWriteFamilyExact(collection, name, result)) {
        return true;
    }
    auto stripped = StripWeightSuffix(name);
    return !EqualsCI(stripped, name) &&
           FindDWriteFamilyExact(collection, stripped, result);
}

bool ResolveDWriteFamily(ReplacementFont& target, IDWriteFontCollection* collection,
                         int fontWeight) {
    if (!collection) {
        return false;
    }

    std::wstring resolved;
    if (!FindDWriteFamily(collection, target.family, &resolved)) {
        Wh_Log(L"DirectWrite family '%s' was not found", target.family.c_str());
        return false;
    }

    int baseWeight = fontWeight ? fontWeight : FW_NORMAL;
    IDWriteTextFormat* testFormat = nullptr;
    HRESULT hr = g_dwFactory->CreateTextFormat(
        resolved.c_str(), nullptr, static_cast<DWRITE_FONT_WEIGHT>(baseWeight),
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"en-us",
        &testFormat);
    if (FAILED(hr) || !testFormat) {
        hr = g_dwFactory->CreateTextFormat(
            resolved.c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f,
            L"en-us", &testFormat);
    }
    if (FAILED(hr) || !testFormat) {
        Wh_Log(L"DirectWrite CreateTextFormat failed for '%s' (hr=0x%08X)",
               resolved.c_str(), static_cast<unsigned>(hr));
        return false;
    }
    testFormat->Release();

    UINT32 familyIndex = 0;
    BOOL exists = FALSE;
    if (SUCCEEDED(collection->FindFamilyName(resolved.c_str(), &familyIndex,
                                             &exists)) &&
        exists) {
        IDWriteFontFamily* family = nullptr;
        if (SUCCEEDED(collection->GetFontFamily(familyIndex, &family)) &&
            family) {
            std::vector<int> weights;
            UINT32 fontCount = family->GetFontCount();
            for (UINT32 i = 0; i < fontCount && i < 32; i++) {
                IDWriteFont* font = nullptr;
                if (SUCCEEDED(family->GetFont(i, &font)) && font) {
                    int weight = static_cast<int>(font->GetWeight());
                    if (std::find(weights.begin(), weights.end(), weight) ==
                        weights.end()) {
                        weights.push_back(weight);
                    }
                    font->Release();
                }
            }
            family->Release();
            std::wstring weightList;
            for (int weight : weights) {
                if (!weightList.empty()) {
                    weightList += L",";
                }
                weightList += std::to_wstring(weight);
            }
            Wh_Log(L"DirectWrite family '%s' weights=[%s]", resolved.c_str(),
                   weightList.c_str());
        }
    }

    target.dwFamily = std::move(resolved);
    return true;
}

// ---------------------------------------------------------------------------
// Family name suggestions
// ---------------------------------------------------------------------------

// Case-insensitive edit distance, capped to keep the search cheap.
size_t FamilyNameDistance(std::wstring_view a, std::wstring_view b, size_t limit) {
    if ((a.size() > b.size() ? a.size() - b.size() : b.size() - a.size()) > limit) {
        return limit + 1;
    }
    std::vector<size_t> previous(b.size() + 1), current(b.size() + 1);
    for (size_t j = 0; j <= b.size(); j++) {
        previous[j] = j;
    }
    for (size_t i = 1; i <= a.size(); i++) {
        current[0] = i;
        size_t rowMin = current[0];
        for (size_t j = 1; j <= b.size(); j++) {
            size_t cost = towlower(a[i - 1]) == towlower(b[j - 1]) ? 0 : 1;
            current[j] = std::min({previous[j] + 1, current[j - 1] + 1,
                                   previous[j - 1] + cost});
            rowMin = std::min(rowMin, current[j]);
        }
        if (rowMin > limit) {
            return limit + 1;
        }
        std::swap(previous, current);
    }
    return previous[b.size()];
}

// Finds the installed family closest to a name that didn't resolve, such as
// "Zen Maru Gothic" for "zen maru gothik" or "Cascadia Code" for "Cascadia".
std::wstring SuggestFamily(const std::wstring& requested, const GdiFontCatalog& catalog,
                           IDWriteFontCollection* collection) {
    std::vector<std::wstring> names;
    for (const auto& [lower, candidate] : catalog.candidates) {
        names.push_back(candidate.name);
    }
    if (collection) {
        UINT32 count = collection->GetFontFamilyCount();
        for (UINT32 i = 0; i < count; i++) {
            ComPtr<IDWriteFontFamily> family;
            if (SUCCEEDED(collection->GetFontFamily(i, family.GetAddressOf()))) {
                auto name = GetFamilyName(family.Get());
                if (!name.empty()) {
                    names.push_back(std::move(name));
                }
            }
        }
    }
    const size_t limit = std::max<size_t>(2, requested.size() / 4);
    std::wstring best;
    size_t bestScore = SIZE_MAX;
    for (const auto& name : names) {
        // Prefer a family that starts with the request, then the shortest.
        size_t score = requested.size() >= 3 && StartsWithCI(name, requested)
                           ? name.size() - requested.size()
                           : (FamilyNameDistance(requested, name, limit) + 1) * 100;
        if (score <= limit * 100 + 100 && score < bestScore) {
            best = name;
            bestScore = score;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// Settings and runtime construction
// ---------------------------------------------------------------------------

std::wstring FirstFontFamily(std::wstring_view value) {
    auto parts = SplitList(value);
    // If a fallback list was pasted, use its first family.
    return parts.empty() ? L"" : std::move(parts.front());
}

int NormalizeFontWeight(int weight) {
    return weight == 0 ? 0 : std::clamp(weight, 100, 900);
}

int NormalizeFontScale(int scale) {
    return scale <= 0 ? 100 : std::clamp(scale, 50, 200);
}

struct AreaStyle {
    bool enabled;
    std::wstring family;
    int weight;
    int scale;
};

// Keep setting parsing testable without writing live Windhawk preferences.
template <class Number, class Text>
Settings ReadShellSettings(std::wstring_view processName, Number number, Text text) {
    Settings settings;
    settings.explorer = EqualsCI(processName, L"explorer.exe");
    const auto family = FirstFontFamily(text(L"General.FontFamily"));
    const int weight = NormalizeFontWeight(number(L"General.FontWeight"));
    const int scale = std::clamp(NormalizeFontScale(number(L"General.TextSize")), 75, 200);
    settings.forceBaseWeight = number(L"General.ForceBaseWeight") != 0;
    settings.refreshWindows = number(L"Rendering.RefreshWindows") != 0;

    auto readArea = [&](std::wstring prefix) {
        auto local = FirstFontFamily(text((prefix + L".FontFamily").c_str()));
        const int w = number((prefix + L".FontWeight").c_str());
        const int p = number((prefix + L".TextSize").c_str());
        return AreaStyle{
            number((prefix + L".Enabled").c_str()) != 0,
            local.empty() ? family : local,
            w < 0 ? weight : NormalizeFontWeight(w),
            p <= 0 ? scale : std::clamp(p, 75, 200)
        };
    };
    const auto mainArea = readArea(settings.explorer ? L"ExplorerModern" :
        EqualsCI(processName, L"SystemSettings.exe") ? L"SettingsApp" :
        EqualsCI(processName, L"StartMenuExperienceHost.exe") ? L"StartMenu" : L"OtherShell");
    settings.fontFamily = mainArea.family;
    settings.fontWeight = mainArea.weight;
    settings.fontScale = mainArea.scale;
    // A blank resolved family leaves that renderer untouched, including scaling.
    settings.disableDirectWrite = !mainArea.enabled || mainArea.family.empty();
    settings.disableGdi = settings.disableDirectWrite;
    if (settings.explorer) {
        const auto classic = readArea(L"ExplorerClassic");
        settings.disableGdi = !classic.enabled || classic.family.empty();
        settings.classicScale = classic.scale;
        settings.classicFamily = classic.family;
        settings.classicWeight = classic.weight;
    }
    settings.disableMod = settings.disableDirectWrite && settings.disableGdi;
    return settings;
}

Settings LoadSettings(std::wstring_view name) {
    return ReadShellSettings(name,
        [](PCWSTR key) { return Wh_GetIntSetting(key); },
        [](PCWSTR key) { return ReadStringSetting(key); });
}

std::shared_ptr<Runtime> BuildRuntime(Settings settings, bool refreshFonts) {
    InternalScope internalScope;

    auto runtime = std::make_shared<Runtime>();
    runtime->settings = std::move(settings);

    if (!runtime->settings.replaceListedOnly) {
        for (auto family : kDefaultReplaceFamilies) {
            AddUnique(runtime->replaceFamilies, family);
        }
    }
    auto addPatterns = [](std::vector<std::wstring>& list,
                          const std::vector<std::wstring>& patterns) {
        for (const auto& pattern : patterns) {
            if (IsUsableFamilyPattern(pattern)) {
                AddUnique(list, pattern);
            } else {
                Wh_Log(L"Ignored font pattern '%s' because it matches every family",
                       pattern.c_str());
            }
        }
    };
    addPatterns(runtime->replaceFamilies, runtime->settings.additionalFamilies);
    addPatterns(runtime->excludedFamilies, runtime->settings.extraExcludedFamilies);

    ComPtr<IDWriteFontCollection>& collection = runtime->dwCollection;
    if (!runtime->settings.disableDirectWrite && g_dwFactory &&
        FAILED(g_dwFactory->GetSystemFontCollection(
                           collection.GetAddressOf(), refreshFonts))) {
        Wh_Log(L"Could not read the DirectWrite system font collection");
    }
    GdiFontCatalog catalog(!runtime->settings.disableGdi);
    if (catalog.dc) {
        EnumerateGdiFonts(catalog);
    } else if (!runtime->settings.disableGdi) {
        Wh_Log(L"Could not create a device context for GDI font resolution");
    }
    // There is one default font per renderer. Explorer can choose independent
    // classic and modern families. Do not test a GDI-only family in DirectWrite.
    auto& font = runtime->defaultFont;
    const auto& cfg = runtime->settings;
    font.family = cfg.fontFamily;
    if (!cfg.disableDirectWrite) {
        runtime->dwValid = ResolveDWriteFamily(font, collection.Get(), cfg.fontWeight);
        if (!runtime->dwValid) runtime->missingDwFamilies.push_back(font.family);
    }
    if (!cfg.disableGdi) {
        ReplacementFont classic;
        classic.family = cfg.explorer && !cfg.classicFamily.empty() ? cfg.classicFamily : cfg.fontFamily;
        runtime->gdiValid = ResolveGdiFaces(classic, catalog);
        if (runtime->gdiValid) {
            font.gdiFaces = std::move(classic.gdiFaces);
        } else {
            runtime->missingGdiFamilies.push_back(classic.family);
        }
    }
    runtime->awaitingInstall = !runtime->gdiValid && !runtime->dwValid;
    return runtime;
}

// ---------------------------------------------------------------------------
// GDI hooks
// ---------------------------------------------------------------------------

using CreateFontIndirectA_t = decltype(&CreateFontIndirectA);
using CreateFontIndirectExW_t = decltype(&CreateFontIndirectExW);
using CreateFontIndirectExA_t = decltype(&CreateFontIndirectExA);
using CreateFontW_t = decltype(&CreateFontW);
using CreateFontA_t = decltype(&CreateFontA);
using DrawTextW_t = decltype(&DrawTextW);
using DrawTextExW_t = decltype(&DrawTextExW);

CreateFontIndirectA_t g_origCreateFontIndirectA = nullptr;
CreateFontIndirectExW_t g_origCreateFontIndirectExW = nullptr;
CreateFontIndirectExA_t g_origCreateFontIndirectExA = nullptr;
CreateFontW_t g_origCreateFontW = nullptr;
CreateFontA_t g_origCreateFontA = nullptr;
DrawTextW_t g_origDrawTextW = nullptr;
DrawTextExW_t g_origDrawTextExW = nullptr;

// Scales a GDI height or width, keeping its sign and a nonzero result.
int ScaleFontDimension(int value, int scale) {
    if (!value || scale == 100) {
        return value;
    }
    int scaled = MulDiv(value, scale, 100);
    return scaled ? scaled : (value > 0 ? 1 : -1);
}

// Some apps copy tmPitchAndFamily into a font request. Its low bits mean other
// things there, and proportional TrueType fonts set both, so only an exact
// FIXED_PITCH counts.
bool IsFixedPitch(DWORD pitchAndFamily) {
    return (pitchAndFamily & 3) == FIXED_PITCH;
}

// Where a GDI font request comes from.
enum class GdiFontUse {
    create,  // An app creates a font.
    dialog,  // user32 creates the font of a classic dialog.
    draw,    // Text is drawn with a font that already exists.
};

const ReplacementFont* SelectGdiReplacement(std::wstring_view family,
                                            const Runtime& rt, GdiFontUse use) {
    const bool listed = IsListedSourceFamily(family, rt);
    if (!GdiFaceForWeight(rt.dialogFont, FW_NORMAL).empty()) {
        const bool ruled = FindRuleReplacement(family, rt) != nullptr;
        if (use == GdiFontUse::dialog &&
            (listed || ruled ||
             (rt.settings.replaceAllFonts && !rt.settings.replaceListedOnly))) {
            return &rt.dialogFont;
        }
        // Keep the dialog font when an app derives a bold or underlined font
        // from it, unless the family is also one the user replaces elsewhere.
        if (!listed && !ruled && IsTargetFamily(family, rt.dialogFont)) {
            return nullptr;
        }
    }
    return SelectReplacement(family, rt, use == GdiFontUse::draw);
}

void ApplyGdiFaceDecision(const Runtime& rt,
                          const std::wstring& face,
                          BYTE charset,
                          bool fixedPitch,
                          int& weight,
                          int& height,
                          int& width,
                          std::wstring& newFace,
                          bool& changed,
                          GdiFontUse use = GdiFontUse::create) {
    changed = false;
    std::wstring lower = ToLower(Trim(face));
    const auto* font = SelectGdiReplacement(lower, rt, use);
    if (!font || IsProtectedFamily(lower, charset, fixedPitch, rt,
                                   font != &rt.defaultFont && font != &rt.dialogFont)) {
        return;
    }

    // Listed sources can also be faces of the chosen replacement, as with
    // Segoe UI Semibold when the user has selected the classic Segoe UI family.
    int namedWeight = !IsTargetFamily(lower, *font) || IsListedSourceFamily(lower, rt)
                          ? NamedFontWeight(lower)
                          : 0;
    int newWeight = ChooseGdiWeight(SourceWeight(namedWeight, weight), rt);
    const auto& replacement = GdiFaceForWeight(*font, newWeight);
    if (replacement.empty()) {
        return;
    }
    if (!EqualsCI(replacement, face)) {
        newFace = replacement;
        changed = true;
    }
    if (weight != newWeight) {
        weight = newWeight;
        changed = true;
    }
    // Size applies when a font is created from another family. A font
    // derived from an existing replacement already has the scaled size, and
    // fonts selected before the mod loaded keep theirs while drawing.
    // A dialog always asks for its own font, so its size isn't scaled yet.
    if (use != GdiFontUse::draw && rt.settings.fontScale != 100 &&
        (use == GdiFontUse::dialog || !IsTargetFamily(lower, *font))) {
        int newHeight = ScaleFontDimension(height, rt.settings.fontScale);
        int newWidth = ScaleFontDimension(width, rt.settings.fontScale);
        if (newHeight != height || newWidth != width) {
            height = newHeight;
            width = newWidth;
            changed = true;
        }
    }
}

bool ApplyToLogFontW(const Runtime& rt, LOGFONTW* logFont,
                     GdiFontUse use = GdiFontUse::create) {
    if (!logFont) {
        return false;
    }
    std::wstring face(logFont->lfFaceName,
                      wcsnlen(logFont->lfFaceName, LF_FACESIZE));
    int weight = logFont->lfWeight;
    int height = logFont->lfHeight;
    int width = logFont->lfWidth;
    std::wstring newFace;
    bool changed = false;
    ApplyGdiFaceDecision(rt, face, logFont->lfCharSet,
                         IsFixedPitch(logFont->lfPitchAndFamily), weight,
                         height, width, newFace, changed, use);
    if (!changed) {
        return false;
    }
    if (!newFace.empty()) {
        wcsncpy_s(logFont->lfFaceName, newFace.c_str(), _TRUNCATE);
    }
    logFont->lfWeight = weight;
    logFont->lfHeight = height;
    logFont->lfWidth = width;
    return true;
}

// ---------------------------------------------------------------------------
// Classic dialog fonts
// ---------------------------------------------------------------------------

// user32 creates the font of a dialog template with CreateFontIndirectW, then
// calls GetTextFaceAliasW to check that it got the family it asked for. If the
// names differ, it drops the font and the dialog uses the bold System bitmap
// font. The hooks remember the last dialog font on the thread and answer that
// check with the requested name.
using GetTextFaceAliasW_t = int(WINAPI*)(HDC, int, LPWSTR);
GetTextFaceAliasW_t g_origGetTextFaceAliasW = nullptr;

struct DialogFontRequest {
    HFONT font;
    wchar_t face[LF_FACESIZE];
};
thread_local DialogFontRequest t_dialogFont = {};

uintptr_t g_user32Begin = 0;
uintptr_t g_user32End = 0;

void SetUser32Range(HMODULE user32) {
    if (!user32) {
        return;
    }
    auto* base = reinterpret_cast<const BYTE*>(user32);
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    g_user32Begin = reinterpret_cast<uintptr_t>(base);
    g_user32End = g_user32Begin + nt->OptionalHeader.SizeOfImage;
}

bool IsUser32Address(void* address) {
    const auto value = reinterpret_cast<uintptr_t>(address);
    return value >= g_user32Begin && value < g_user32End;
}

// Dialogs that use their own font are drawn through the same DrawText calls as
// other text. Remember their fonts so drawing doesn't replace them again.
SRWLOCK g_dialogFontsLock = SRWLOCK_INIT;
std::unordered_set<HFONT> g_dialogFonts;
std::atomic<bool> g_haveDialogFonts{false};

void TrackDialogFont(HFONT font, bool isDialogFont) {
    if (!font || (!isDialogFont && !g_haveDialogFonts.load(std::memory_order_acquire))) {
        return;
    }
    AcquireSRWLockExclusive(&g_dialogFontsLock);
    try {
        if (isDialogFont) {
            g_dialogFonts.insert(font);
            g_haveDialogFonts.store(true, std::memory_order_release);
        } else {
            // Windows reused the handle of a deleted dialog font.
            g_dialogFonts.erase(font);
        }
    } catch (...) {
        // Out of memory. The dialog may be drawn in the default font.
    }
    ReleaseSRWLockExclusive(&g_dialogFontsLock);
}

bool IsTrackedDialogFont(HGDIOBJ font) {
    if (!g_haveDialogFonts.load(std::memory_order_acquire)) {
        return false;
    }
    AcquireSRWLockShared(&g_dialogFontsLock);
    const bool found = g_dialogFonts.contains(static_cast<HFONT>(font));
    ReleaseSRWLockShared(&g_dialogFontsLock);
    return found;
}

int WINAPI GetTextFaceAliasW_Hook(HDC dc, int count, LPWSTR face) {
    const auto& request = t_dialogFont;
    if (request.font && GetRuntimeSnapshot() &&
        GetCurrentObject(dc, OBJ_FONT) == request.font) {
        const int length = static_cast<int>(wcsnlen(request.face, LF_FACESIZE)) + 1;
        if (!face) {
            return length;
        }
        if (count >= length) {
            wmemcpy(face, request.face, length);
            return length;
        }
    }
    return g_origGetTextFaceAliasW(dc, count, face);
}

// Explorer can paint with an HFONT cached before the mod was loaded or
// created inside a system component that bypassed the public creation APIs.
std::shared_ptr<const Runtime> GetGdiDrawRuntime() {
    if (t_internal) {
        return nullptr;
    }
    auto rt = GetRuntimeSnapshot();
    if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
        rt->settings.disableGdiDrawing || !rt->gdiValid) {
        return nullptr;
    }
    return rt;
}

class ScopedDrawFont {
   public:
    ScopedDrawFont(HDC dc, const Runtime& rt) : dc_(dc) {
        if (GetDeviceCaps(dc, TECHNOLOGY) != DT_RASDISPLAY) {
            return;
        }

        LOGFONTW logFont = {};
        HGDIOBJ selected = GetCurrentObject(dc, OBJ_FONT);
        if (IsTrackedDialogFont(selected)) {
            return;
        }
        if (GetObjectW(selected, sizeof(logFont), &logFont) != sizeof(logFont)) {
            return;
        }
        try {
            if (!ApplyToLogFontW(rt, &logFont, GdiFontUse::draw)) {
                return;
            }
        } catch (...) {
            return;
        }
        font_ = CreateFontIndirectW(&logFont);
        if (font_) {
            original_ = SelectObject(dc, font_);
        }
    }

    ~ScopedDrawFont() {
        if (original_ && original_ != HGDI_ERROR) {
            SelectObject(dc_, original_);
        }
        if (font_) {
            DeleteObject(font_);
        }
    }

    ScopedDrawFont(const ScopedDrawFont&) = delete;
    ScopedDrawFont& operator=(const ScopedDrawFont&) = delete;

   private:
    HDC dc_;
    HFONT font_ = nullptr;
    HGDIOBJ original_ = nullptr;
};

int WINAPI DrawTextW_Hook(HDC dc, LPCWSTR text, int count, LPRECT rect,
                         UINT format) {
    auto rt = GetGdiDrawRuntime();
    if (!rt) {
        return g_origDrawTextW(dc, text, count, rect, format);
    }
    InternalScope scope;
    ScopedDrawFont drawFont(dc, *rt);
    return g_origDrawTextW(dc, text, count, rect, format);
}

int WINAPI DrawTextExW_Hook(HDC dc, LPWSTR text, int count, LPRECT rect,
                           UINT format, LPDRAWTEXTPARAMS params) {
    auto rt = GetGdiDrawRuntime();
    if (!rt) {
        return g_origDrawTextExW(dc, text, count, rect, format, params);
    }
    InternalScope scope;
    ScopedDrawFont drawFont(dc, *rt);
    return g_origDrawTextExW(dc, text, count, rect, format, params);
}

bool ConvertGdiFaceToAnsi(PCWSTR face, char (&result)[LF_FACESIZE]) {
    wchar_t roundTrip[LF_FACESIZE] = {};
    return WideCharToMultiByte(CP_ACP, 0, face, -1, result, LF_FACESIZE,
                               nullptr, nullptr) &&
           MultiByteToWideChar(CP_ACP, 0, result, -1, roundTrip, LF_FACESIZE) &&
           wcscmp(roundTrip, face) == 0;
}

void ApplyToLogFontA(const Runtime& rt, LOGFONTA* logFont) {
    if (!logFont || strnlen(logFont->lfFaceName, LF_FACESIZE) == LF_FACESIZE) {
        return;
    }
    LOGFONTW wide = {};
    wide.lfHeight = logFont->lfHeight;
    wide.lfWidth = logFont->lfWidth;
    wide.lfEscapement = logFont->lfEscapement;
    wide.lfOrientation = logFont->lfOrientation;
    wide.lfWeight = logFont->lfWeight;
    wide.lfItalic = logFont->lfItalic;
    wide.lfUnderline = logFont->lfUnderline;
    wide.lfStrikeOut = logFont->lfStrikeOut;
    wide.lfCharSet = logFont->lfCharSet;
    wide.lfOutPrecision = logFont->lfOutPrecision;
    wide.lfClipPrecision = logFont->lfClipPrecision;
    wide.lfQuality = logFont->lfQuality;
    wide.lfPitchAndFamily = logFont->lfPitchAndFamily;
    wchar_t originalWide[LF_FACESIZE] = {};
    if (!MultiByteToWideChar(CP_ACP, 0, logFont->lfFaceName, -1, originalWide,
                            LF_FACESIZE)) {
        return;
    }
    wcscpy_s(wide.lfFaceName, originalWide);
    if (!ApplyToLogFontW(rt, &wide)) {
        return;
    }
    if (!EqualsCI(wide.lfFaceName, originalWide)) {
        char face[LF_FACESIZE] = {};
        if (!ConvertGdiFaceToAnsi(wide.lfFaceName, face)) {
            return;
        }
        strncpy_s(logFont->lfFaceName, face, _TRUNCATE);
    }
    logFont->lfWeight = wide.lfWeight;
    logFont->lfHeight = wide.lfHeight;
    logFont->lfWidth = wide.lfWidth;
}

HFONT WINAPI CreateFontIndirectW_Hook(const LOGFONTW* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectW(logFont);
    }
    const bool fromDialog = IsUser32Address(__builtin_return_address(0));
    t_dialogFont.font = nullptr;
    if (fromDialog && !g_origGetTextFaceAliasW) {
        // user32 would reject a changed font and use the System bitmap font.
        return g_origCreateFontIndirectW(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectW(logFont);
        }
        LOGFONTW copy = *logFont;
        InternalScope scope;
        const bool changed = ApplyToLogFontW(
            *rt, &copy, fromDialog ? GdiFontUse::dialog : GdiFontUse::create);
        HFONT font = g_origCreateFontIndirectW(&copy);
        if (fromDialog && changed && font) {
            t_dialogFont.font = font;
            wcsncpy_s(t_dialogFont.face, logFont->lfFaceName, _TRUNCATE);
        }
        TrackDialogFont(font, fromDialog &&
                                  !GdiFaceForWeight(rt->dialogFont, FW_NORMAL).empty());
        return font;
    } catch (...) {
        return g_origCreateFontIndirectW(logFont);
    }
}

HFONT WINAPI CreateFontIndirectA_Hook(const LOGFONTA* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectA(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectA(logFont);
        }
        LOGFONTA copy = *logFont;
        InternalScope scope;
        ApplyToLogFontA(*rt, &copy);
        return g_origCreateFontIndirectA(&copy);
    } catch (...) {
        return g_origCreateFontIndirectA(logFont);
    }
}

template <typename T>
bool CopyExtendedLogFont(const T& original, T& copy) {
    const DWORD axes = original.elfDesignVector.dvNumAxes;
    if (axes > MM_MAX_NUMAXES) {
        return false;
    }
    const size_t size = offsetof(T, elfDesignVector) +
                        offsetof(DESIGNVECTOR, dvValues) + axes * sizeof(LONG);
    memcpy(&copy, &original, size);
    return true;
}

HFONT WINAPI CreateFontIndirectExW_Hook(const ENUMLOGFONTEXDVW* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectExW(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectExW(logFont);
        }
        ENUMLOGFONTEXDVW copy = {};
        if (!CopyExtendedLogFont(*logFont, copy)) {
            return g_origCreateFontIndirectExW(logFont);
        }
        InternalScope scope;
        ApplyToLogFontW(*rt, &copy.elfEnumLogfontEx.elfLogFont);
        return g_origCreateFontIndirectExW(&copy);
    } catch (...) {
        return g_origCreateFontIndirectExW(logFont);
    }
}

HFONT WINAPI CreateFontIndirectExA_Hook(const ENUMLOGFONTEXDVA* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectExA(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectExA(logFont);
        }
        ENUMLOGFONTEXDVA copy = {};
        if (!CopyExtendedLogFont(*logFont, copy)) {
            return g_origCreateFontIndirectExA(logFont);
        }
        InternalScope scope;
        ApplyToLogFontA(*rt, &copy.elfEnumLogfontEx.elfLogFont);
        return g_origCreateFontIndirectExA(&copy);
    } catch (...) {
        return g_origCreateFontIndirectExA(logFont);
    }
}

HFONT WINAPI CreateFontW_Hook(int height,
                              int width,
                              int escapement,
                              int orientation,
                              int weight,
                              DWORD italic,
                              DWORD underline,
                              DWORD strikeOut,
                              DWORD charset,
                              DWORD outPrecision,
                              DWORD clipPrecision,
                              DWORD quality,
                              DWORD pitchAndFamily,
                              LPCWSTR faceName) {
    if (t_internal) {
        return g_origCreateFontW(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !faceName) {
            return g_origCreateFontW(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        std::wstring face = faceName;
        std::wstring newFace;
        int newWeight = weight;
        int newHeight = height;
        int newWidth = width;
        bool changed = false;
        InternalScope scope;
        ApplyGdiFaceDecision(*rt, face, static_cast<BYTE>(charset),
                             IsFixedPitch(pitchAndFamily), newWeight,
                             newHeight, newWidth, newFace, changed);
        if (!changed) {
            return g_origCreateFontW(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }
        return g_origCreateFontW(
            newHeight, newWidth, escapement, orientation, newWeight, italic,
            underline, strikeOut, charset, outPrecision, clipPrecision, quality,
            pitchAndFamily, newFace.empty() ? faceName : newFace.c_str());
    } catch (...) {
        return g_origCreateFontW(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
}

HFONT WINAPI CreateFontA_Hook(int height,
                              int width,
                              int escapement,
                              int orientation,
                              int weight,
                              DWORD italic,
                              DWORD underline,
                              DWORD strikeOut,
                              DWORD charset,
                              DWORD outPrecision,
                              DWORD clipPrecision,
                              DWORD quality,
                              DWORD pitchAndFamily,
                              LPCSTR faceName) {
    if (t_internal) {
        return g_origCreateFontA(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !faceName) {
            return g_origCreateFontA(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        std::wstring face;
        {
            wchar_t wide[LF_FACESIZE] = {};
            if (!MultiByteToWideChar(CP_ACP, 0, faceName, -1, wide,
                                     LF_FACESIZE)) {
                return g_origCreateFontA(height, width, escapement, orientation,
                                         weight, italic, underline, strikeOut,
                                         charset, outPrecision, clipPrecision,
                                         quality, pitchAndFamily, faceName);
            }
            face = wide;
        }

        std::wstring newFace;
        int newWeight = weight;
        int newHeight = height;
        int newWidth = width;
        bool changed = false;
        InternalScope scope;
        ApplyGdiFaceDecision(*rt, face, static_cast<BYTE>(charset),
                             IsFixedPitch(pitchAndFamily), newWeight,
                             newHeight, newWidth, newFace, changed);
        char ansiFace[LF_FACESIZE] = {};
        if (!changed || (!newFace.empty() &&
                         !ConvertGdiFaceToAnsi(newFace.c_str(), ansiFace))) {
            return g_origCreateFontA(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        return g_origCreateFontA(
            newHeight, newWidth, escapement, orientation, newWeight, italic,
            underline, strikeOut, charset, outPrecision, clipPrecision, quality,
            pitchAndFamily, newFace.empty() ? faceName : ansiFace);
    } catch (...) {
        return g_origCreateFontA(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
}

// ---------------------------------------------------------------------------
// DirectWrite hooks
// ---------------------------------------------------------------------------

using CreateTextFormat_t = HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory*,
                                                       const WCHAR*,
                                                       IDWriteFontCollection*,
                                                       DWRITE_FONT_WEIGHT,
                                                       DWRITE_FONT_STYLE,
                                                       DWRITE_FONT_STRETCH,
                                                       FLOAT,
                                                       const WCHAR*,
                                                       IDWriteTextFormat**);

using CreateTextFormat6_t =
    HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory6*,
                                const WCHAR*,
                                IDWriteFontCollection*,
                                const DWRITE_FONT_AXIS_VALUE*,
                                UINT32,
                                FLOAT,
                                const WCHAR*,
                                IDWriteTextFormat3**);

using MapCharacters_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteFontFallback*, IDWriteTextAnalysisSource*, UINT32, UINT32,
    IDWriteFontCollection*, const WCHAR*, DWRITE_FONT_WEIGHT,
    DWRITE_FONT_STYLE, DWRITE_FONT_STRETCH, UINT32*, IDWriteFont**, FLOAT*);

using MapCharacters1_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteFontFallback1*, IDWriteTextAnalysisSource*, UINT32, UINT32,
    IDWriteFontCollection*, const WCHAR*, const DWRITE_FONT_AXIS_VALUE*,
    UINT32, UINT32*, FLOAT*, IDWriteFontFace5**);

using SetFontFamilyName_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteTextLayout*, const WCHAR*, DWRITE_TEXT_RANGE);

CreateTextFormat_t g_origCreateTextFormat = nullptr;
CreateTextFormat6_t g_origCreateTextFormat6 = nullptr;
MapCharacters_t g_origMapCharacters = nullptr;
MapCharacters1_t g_origMapCharacters1 = nullptr;
SetFontFamilyName_t g_origSetFontFamilyName = nullptr;

struct DWriteReplacement {
    const ReplacementFont* font = nullptr;
    int namedWeight = 0;
    // Size factor for text switching from another family. A request that
    // already names the replacement keeps its size, so derived formats and
    // fallback for replaced formats aren't scaled twice.
    float scale = 1.0f;
};

DWriteReplacement SelectDWriteReplacement(std::wstring_view family,
                                           const Runtime& rt,
                                           bool latePass = false) {
    std::wstring lower;
    if (family.find_first_of(L",;\r\n") == std::wstring_view::npos) {
        // Most requests name one family. Skip the list split on this hot path.
        lower = ToLower(Trim(std::wstring(family)));
    } else {
        auto segments = SplitList(family);
        if (segments.empty()) {
            return {};
        }
        // Keep the whole fallback list when a later entry is protected or kept.
        for (size_t i = 1; i < segments.size(); i++) {
            const auto segment = ToLower(segments[i]);
            if (IsSymbolName(segment) || IsProtectedScriptName(segment) ||
                IsExcludedFamily(segment, rt)) {
                return {};
            }
        }
        lower = ToLower(std::move(segments.front()));
    }
    if (lower.empty()) {
        return {};
    }
    const auto* font = SelectReplacement(lower, rt, latePass);
    if (!font || font->dwFamily.empty() ||
        IsProtectedFamily(lower, DEFAULT_CHARSET, false, rt,
                          font != &rt.defaultFont)) {
        return {};
    }
    float scale = rt.settings.fontScale != 100 && !IsTargetFamily(lower, *font)
                      ? rt.settings.fontScale / 100.0f
                      : 1.0f;
    return {font, NamedFontWeight(lower), scale};
}

std::shared_ptr<const Runtime> GetDirectWriteRuntime(PCWSTR family) {
    if (t_internal || !family || !*family) {
        return nullptr;
    }
    auto rt = GetRuntimeSnapshot();
    if (!rt || rt->settings.disableMod || rt->settings.disableDirectWrite ||
        !rt->dwValid) {
        return nullptr;
    }
    return rt;
}

std::atomic<bool> g_loggedDwSuccess{false};
std::atomic<bool> g_loggedDwMapping{false};
std::atomic<bool> g_loggedDwLayout{false};

std::vector<DWRITE_FONT_AXIS_VALUE> ChooseDWriteAxes(
    const DWRITE_FONT_AXIS_VALUE* axisValues, UINT32 axisCount,
    int namedWeight, const Runtime& rt) {
    std::vector<DWRITE_FONT_AXIS_VALUE> axes;
    if (axisCount) {
        axes.assign(axisValues, axisValues + axisCount);
    }
    if (rt.settings.fontWeight == 0 && !namedWeight) {
        return axes;
    }
    auto weightAxis = std::find_if(axes.begin(), axes.end(), [](const auto& axis) {
        return axis.axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT;
    });
    if (weightAxis == axes.end()) {
        axes.push_back({DWRITE_FONT_AXIS_TAG_WEIGHT, static_cast<float>(
                            ChooseGdiWeight(SourceWeight(namedWeight, FW_NORMAL), rt))});
    } else {
        if (namedWeight && (weightAxis->value == 0.0f || weightAxis->value == 400.0f)) {
            weightAxis->value = static_cast<float>(namedWeight);
        }
        if (rt.settings.fontWeight &&
            (rt.settings.forceBaseWeight || weightAxis->value < 600.0f)) {
            weightAxis->value = static_cast<float>(rt.settings.fontWeight);
        }
    }
    return axes;
}

IDWriteFontCollection* SelectDWriteCollection(IDWriteFontCollection* collection,
                                             const wchar_t* family) {
    if (collection) {
        UINT32 index = 0;
        BOOL exists = FALSE;
        if (SUCCEEDED(collection->FindFamilyName(family, &index, &exists)) &&
            exists) {
            return collection;
        }
    }
    // DirectWrite accepts a name even when the supplied collection cannot
    // resolve it. Let the factory use its system collection in that case.
    return nullptr;
}

HRESULT STDMETHODCALLTYPE
CreateTextFormat_Hook(IDWriteFactory* self,
                      const WCHAR* familyName,
                      IDWriteFontCollection* collection,
                      DWRITE_FONT_WEIGHT weight,
                      DWRITE_FONT_STYLE style,
                      DWRITE_FONT_STRETCH stretch,
                      FLOAT size,
                      const WCHAR* locale,
                      IDWriteTextFormat** textFormat) {
    if (t_internal || !familyName) {
        return g_origCreateTextFormat(self, familyName, collection, weight,
                                      style, stretch, size, locale, textFormat);
    }
    try {
        auto rt = GetDirectWriteRuntime(familyName);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(familyName, *rt) : DWriteReplacement{};
        if (!font) {
            return g_origCreateTextFormat(self, familyName, collection, weight,
                                          style, stretch, size, locale,
                                          textFormat);
        }

        InternalScope scope;
        DWRITE_FONT_WEIGHT newWeight = ChooseDWriteWeight(weight, namedWeight, *rt);
        auto* targetCollection =
            SelectDWriteCollection(collection, font->dwFamily.c_str());
        HRESULT hr = g_origCreateTextFormat(self, font->dwFamily.c_str(),
                                            targetCollection, newWeight, style,
                                            stretch, size * scale, locale, textFormat);
        if (SUCCEEDED(hr)) {
            if (!g_loggedDwSuccess) {
                g_loggedDwSuccess = true;
                Wh_Log(L"DirectWrite created a format for '%s' as '%s' (weight %d -> %d)",
                       familyName, font->dwFamily.c_str(),
                       static_cast<int>(weight), static_cast<int>(newWeight));
            }
            return hr;
        }

        // Keep the caller's original format if creating the substitute fails.
        HRESULT retryHr =
            g_origCreateTextFormat(self, familyName, collection, weight, style,
                                   stretch, size, locale, textFormat);
        if (SUCCEEDED(retryHr)) {
            Wh_Log(L"DirectWrite fallback to original family '%s' (hr=0x%08X)",
                   familyName, static_cast<unsigned>(hr));
            return retryHr;
        }
        return hr;
    } catch (...) {
        return g_origCreateTextFormat(self, familyName, collection, weight,
                                      style, stretch, size, locale, textFormat);
    }
}

HRESULT STDMETHODCALLTYPE
CreateTextFormat6_Hook(IDWriteFactory6* self,
                       const WCHAR* familyName,
                       IDWriteFontCollection* collection,
                       const DWRITE_FONT_AXIS_VALUE* axisValues,
                       UINT32 axisCount,
                       FLOAT size,
                       const WCHAR* locale,
                       IDWriteTextFormat3** textFormat) {
    if (t_internal || !familyName || (axisCount && !axisValues)) {
        return g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                       axisCount, size, locale, textFormat);
    }
    try {
        auto rt = GetDirectWriteRuntime(familyName);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(familyName, *rt) : DWriteReplacement{};
        if (!font) {
            return g_origCreateTextFormat6(self, familyName, collection,
                                           axisValues, axisCount, size, locale,
                                           textFormat);
        }

        InternalScope scope;
        auto axes = ChooseDWriteAxes(axisValues, axisCount, namedWeight, *rt);

        auto* targetCollection =
            SelectDWriteCollection(collection, font->dwFamily.c_str());
        HRESULT hr = g_origCreateTextFormat6(
            self, font->dwFamily.c_str(), targetCollection, axes.data(),
            static_cast<UINT32>(axes.size()), size * scale, locale, textFormat);
        if (SUCCEEDED(hr)) {
            return hr;
        }

        HRESULT retryHr =
            g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                    axisCount, size, locale, textFormat);
        if (SUCCEEDED(retryHr)) {
            Wh_Log(L"DirectWrite6 fallback to original family '%s'",
                   familyName);
            return retryHr;
        }
        return hr;
    } catch (...) {
        return g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                       axisCount, size, locale, textFormat);
    }
}

// XAML can create a default text format, then select the face for each
// actual text run through font fallback without using the format's family.
IDWriteFontCollection* GetMappingCollection(IDWriteFontCollection* collection,
                                            const ReplacementFont& font,
                                            const Runtime& rt) {
    if (auto* result = SelectDWriteCollection(collection, font.dwFamily.c_str())) {
        return result;
    }
    return rt.dwCollection.Get();
}

void LogMappedFamily(PCWSTR family, const std::wstring& mappedFamily) {
    if (!g_loggedDwMapping.exchange(true, std::memory_order_relaxed)) {
        Wh_Log(L"DirectWrite selected '%s' to render text requested in '%s'",
               mappedFamily.c_str(), family);
    }
}

HRESULT STDMETHODCALLTYPE MapCharacters_Hook(
    IDWriteFontFallback* self, IDWriteTextAnalysisSource* source,
    UINT32 position, UINT32 length, IDWriteFontCollection* collection,
    const WCHAR* family, DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
    DWRITE_FONT_STRETCH stretch, UINT32* mappedLength, IDWriteFont** mappedFont,
    FLOAT* scale) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, sizeScale] =
            rt ? SelectDWriteReplacement(family, *rt, true) : DWriteReplacement{};
        if (font && length && mappedLength && mappedFont && scale) {
            InternalScope scope;
            auto* target = GetMappingCollection(collection, *font, *rt);
            ComPtr<IDWriteFont> candidate;
            UINT32 candidateLength = 0;
            FLOAT candidateScale = 1.0f;
            if (target && SUCCEEDED(g_origMapCharacters(
                              self, source, position, length, target,
                              font->dwFamily.c_str(),
                              ChooseDWriteWeight(weight, namedWeight, *rt),
                              style, stretch, &candidateLength,
                              candidate.GetAddressOf(), &candidateScale)) &&
                candidate && candidateLength) {
                ComPtr<IDWriteFontFamily> actual;
                if (SUCCEEDED(candidate->GetFontFamily(actual.GetAddressOf()))) {
                    auto name = GetFamilyName(actual.Get());
                    if (IsTargetFamily(name, *font)) {
                        LogMappedFamily(family, name);
                        *mappedLength = candidateLength;
                        // DirectWrite applies this factor to the run's size,
                        // which also covers XAML text that only uses fallback.
                        *scale = candidateScale * sizeScale;
                        *mappedFont = candidate.Detach();
                        return S_OK;
                    }
                }
            }
        }
    } catch (...) {
        // Preserve the original mapping if the substitute is unavailable.
    }
    return g_origMapCharacters(self, source, position, length, collection,
                                family, weight, style, stretch, mappedLength,
                                mappedFont, scale);
}

HRESULT STDMETHODCALLTYPE MapCharacters1_Hook(
    IDWriteFontFallback1* self, IDWriteTextAnalysisSource* source,
    UINT32 position, UINT32 length, IDWriteFontCollection* collection,
    const WCHAR* family, const DWRITE_FONT_AXIS_VALUE* axisValues,
    UINT32 axisCount, UINT32* mappedLength, FLOAT* scale,
    IDWriteFontFace5** mappedFace) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, sizeScale] =
            rt ? SelectDWriteReplacement(family, *rt, true) : DWriteReplacement{};
        if (font && length && (!axisCount || axisValues) && mappedLength &&
            mappedFace && scale) {
            InternalScope scope;
            auto* target = GetMappingCollection(collection, *font, *rt);
            auto axes = ChooseDWriteAxes(axisValues, axisCount, namedWeight, *rt);
            ComPtr<IDWriteFontFace5> candidate;
            UINT32 candidateLength = 0;
            FLOAT candidateScale = 1.0f;
            if (target && SUCCEEDED(g_origMapCharacters1(
                              self, source, position, length, target,
                              font->dwFamily.c_str(), axes.data(),
                              static_cast<UINT32>(axes.size()), &candidateLength,
                              &candidateScale, candidate.GetAddressOf())) &&
                candidate && candidateLength) {
                ComPtr<IDWriteLocalizedStrings> names;
                if (SUCCEEDED(candidate->GetFamilyNames(names.GetAddressOf()))) {
                    auto name = GetLocalizedFamilyName(names.Get());
                    if (IsTargetFamily(name, *font)) {
                        LogMappedFamily(family, name);
                        *mappedLength = candidateLength;
                        // DirectWrite applies this factor to the run's size,
                        // which also covers XAML text that only uses fallback.
                        *scale = candidateScale * sizeScale;
                        *mappedFace = candidate.Detach();
                        return S_OK;
                    }
                }
            }
        }
    } catch (...) {
        // Preserve the original mapping if the substitute is unavailable.
    }
    return g_origMapCharacters1(self, source, position, length, collection,
                                 family, axisValues, axisCount, mappedLength,
                                 scale, mappedFace);
}

// Applies the implied weight of a named source and the configured weight to
// each weight run in the range, using the same rules as text formats.
void ApplyLayoutWeight(IDWriteTextLayout* layout, DWRITE_TEXT_RANGE range,
                       int namedWeight, const Runtime& rt) {
    if (!rt.settings.fontWeight && (!namedWeight || namedWeight == FW_NORMAL)) {
        return;
    }
    const UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
    for (UINT64 position = range.startPosition; position < end;) {
        DWRITE_FONT_WEIGHT current{};
        DWRITE_TEXT_RANGE run{};
        const auto start = static_cast<UINT32>(position);
        if (FAILED(layout->GetFontWeight(start, &current, &run))) {
            return;
        }
        UINT64 next = std::min(end, static_cast<UINT64>(run.startPosition) + run.length);
        if (next <= position) {
            return;
        }
        const auto weight = ChooseDWriteWeight(current, namedWeight, rt);
        if (weight != current &&
            FAILED(layout->SetFontWeight(
                weight, {start, static_cast<UINT32>(next - position)}))) {
            return;
        }
        position = next;
    }
}

struct LayoutSizeRun {
    DWRITE_TEXT_RANGE range;
    FLOAT size;
};

// Returns the scaled size of each run in the range whose family isn't
// already a replacement. Read before the family changes.
std::vector<LayoutSizeRun> CollectLayoutSizes(IDWriteTextLayout* layout,
                                              DWRITE_TEXT_RANGE range,
                                              const ReplacementFont& font,
                                              float scale) {
    std::vector<LayoutSizeRun> runs;
    if (scale == 1.0f) {
        return runs;
    }
    const UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
    std::wstring name;
    for (UINT64 position = range.startPosition; position < end;) {
        const auto start = static_cast<UINT32>(position);
        FLOAT size = 0.0f;
        UINT32 nameLength = 0;
        DWRITE_TEXT_RANGE sizeRun{};
        DWRITE_TEXT_RANGE familyRun{};
        if (FAILED(layout->GetFontSize(start, &size, &sizeRun)) ||
            FAILED(layout->GetFontFamilyNameLength(start, &nameLength, &familyRun))) {
            return {};
        }
        name.assign(nameLength + 1, L'\0');
        if (FAILED(layout->GetFontFamilyName(start, name.data(), nameLength + 1))) {
            return {};
        }
        name.resize(nameLength);
        UINT64 next = std::min({end,
                                static_cast<UINT64>(sizeRun.startPosition) + sizeRun.length,
                                static_cast<UINT64>(familyRun.startPosition) + familyRun.length});
        if (next <= position) {
            return {};
        }
        if (!IsTargetFamily(name, font)) {
            runs.push_back({{start, static_cast<UINT32>(next - position)}, size * scale});
        }
        position = next;
    }
    return runs;
}

HRESULT STDMETHODCALLTYPE SetFontFamilyName_Hook(
    IDWriteTextLayout* self, const WCHAR* family, DWRITE_TEXT_RANGE range) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(family, *rt) : DWriteReplacement{};
        if (font && range.length) {
            // Check every collection used by the affected text range before
            // replacing a family name, since a custom collection may lack it.
            UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
            UINT64 position = range.startPosition;
            while (position < end && position < UINT32_MAX) {
                ComPtr<IDWriteFontCollection> collection;
                DWRITE_TEXT_RANGE collectionRange{};
                if (FAILED(self->GetFontCollection(
                        static_cast<UINT32>(position), collection.GetAddressOf(),
                        &collectionRange)) ||
                    !SelectDWriteCollection(collection.Get(), font->dwFamily.c_str())) {
                    break;
                }
                UINT64 next = static_cast<UINT64>(collectionRange.startPosition) +
                              collectionRange.length;
                if (next <= position) {
                    break;
                }
                position = next;
            }
            if (position >= end) {
                InternalScope scope;
                auto sizes = CollectLayoutSizes(self, range, *font, scale);
                HRESULT hr = g_origSetFontFamilyName(self, font->dwFamily.c_str(), range);
                if (SUCCEEDED(hr)) {
                    for (const auto& run : sizes) {
                        self->SetFontSize(run.size, run.range);
                    }
                    ApplyLayoutWeight(self, range, namedWeight, *rt);
                    if (!g_loggedDwLayout.exchange(true, std::memory_order_relaxed)) {
                        Wh_Log(L"DirectWrite set a layout range from '%s' to '%s'",
                               family, font->dwFamily.c_str());
                    }
                    return hr;
                }
            }
        }
    } catch (...) {
        // Fall back to the family's original value.
    }
    return g_origSetFontFamilyName(self, family, range);
}

// ---------------------------------------------------------------------------
// Hook installation
// ---------------------------------------------------------------------------

template <typename T>
bool InstallFunctionHook(HMODULE module,
                         const char* name,
                         T hook,
                         T* original) {
    if (!module || !name || !hook || !original) {
        return false;
    }
    auto target = reinterpret_cast<T>(GetProcAddress(module, name));
    if (!target) {
        Wh_Log(L"GetProcAddress failed for %S", name);
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(target, hook, original)) {
        Wh_Log(L"SetFunctionHook failed for %S", name);
        return false;
    }
    return true;
}

template <typename T>
bool InstallVtableHook(void** vtable, size_t index, T hook, T* original) {
    if (!vtable || !hook || !original) {
        return false;
    }
    auto target = reinterpret_cast<T>(vtable[index]);
    if (!target) {
        Wh_Log(L"Vtable entry %zu is null", index);
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(target, hook, original)) {
        Wh_Log(L"SetFunctionHook failed for vtable entry %zu", index);
        return false;
    }
    return true;
}

namespace explorer_gdi {
namespace policy {
bool protectedFace(const wchar_t* face, BYTE charset = DEFAULT_CHARSET) {
    if (charset == SYMBOL_CHARSET) return true;
    std::wstring name = face ? face : L"";
    std::transform(name.begin(), name.end(), name.begin(), towlower);
    for (const auto* word : {L"symbol", L"icons", L"mdl2", L"emoji", L"wingdings", L"webdings", L"marlett", L"fontawesome", L"font awesome"}) {
        if (name.find(word) != std::wstring::npos) return true;
    }
    return false;
}

bool protectedText(const wchar_t* text, UINT length) {
    if (!text) return true;
    for (UINT i = 0; i < length; ++i) {
        unsigned c = text[i];
        // PUA and surrogate pairs can encode shell icons, emoji or scripts.
        // Keep the complete original run rather than interpreting glyph IDs.
        if ((c >= 0xE000 && c <= 0xF8FF) || (c >= 0xD800 && c <= 0xDFFF)) return true;
    }
    return false;
}
UINT textLength(const wchar_t* text, int length) {
    return !text ? 0 : length < 0 ? static_cast<UINT>(wcslen(text)) : static_cast<UINT>(length);
}
// GDI draws these format controls as nothing when a face lacks them, so they
// must not force a fallback. Explorer wraps every formatted date in U+200E.
bool invisibleControl(unsigned c) {
    return c < L' ' || c == 0x061C || (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) ||
           (c >= 0x2061 && c <= 0x2064) || (c >= 0x206A && c <= 0x206F) || (c >= 0xFE00 && c <= 0xFE0F) ||
           c == 0xFEFF;
}
int nameWeight(const wchar_t* face) {
    std::wstring name = face ? face : L"";
    std::transform(name.begin(), name.end(), name.begin(), towlower);
    // Longer names first, so " semibold" is not read as " bold".
    const std::pair<const wchar_t*, int> suffixes[] = {
        {L" extrabold", 800}, {L" ultrabold", 800}, {L" semibold", 600}, {L" demibold", 600},
        {L" black", 900}, {L" heavy", 900}, {L" bold", 700}, {L" medium", 500}};
    for (const auto& [suffix, weight] : suffixes) {
        size_t size = wcslen(suffix);
        if (name.size() > size && name.compare(name.size() - size, size, suffix) == 0) return weight;
    }
    return 0;
}

// Round the original height by the fit scale, keeping its sign so a
// character-cell height stays a character-cell height and a cell of at
// least one pixel remains.
LONG fitHeight(LONG height, double scale) {
    if (!height) return height;
    LONG scaled = static_cast<LONG>(std::lround(std::fabs(static_cast<double>(height)) * scale));
    if (scaled < 1) scaled = 1;
    return height < 0 ? -scaled : scaled;
}
}

// Text size. Each font is scaled once, where it is created, so Explorer
// measures and lays out with the new size. The caller's height already holds
// the monitor's DPI and the text's role, so it is scaled rather than replaced.
namespace sizing {
int percentage() {
    if (t_internal) return 100;
    auto rt = GetRuntimeSnapshot();
    if (!rt || !rt->settings.explorer || !rt->gdiValid || rt->settings.disableGdi)
        return 100;
    return rt->settings.classicScale;
}

// Above zero inside a creation hook, so a nested CreateFont* call, and the
// replacement fonts FontScope builds from already scaled fonts, pass through.
thread_local int depth = 0;
struct Guard {
    Guard() { ++depth; }
    ~Guard() { --depth; }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};

struct Original {
    LONG height;
    LONG width;
};
// Fonts this mod scaled, with the size the caller asked for. GetObjectW
// reports that size, so a font derived from a read-back is scaled once, not
// twice. Handles leave the map in DeleteObject.
SRWLOCK lock = SRWLOCK_INIT;
std::unordered_map<HFONT, Original> scaled;

decltype(&GetObjectW) getObjectOriginal;
decltype(&DeleteObject) deleteObjectOriginal;
decltype(&CreateFontIndirectW) createIndirectOriginal;
decltype(&CreateFontIndirectExW) createIndirectExOriginal;
decltype(&CreateFontW) createOriginal;

// The font as GDI holds it, past the GetObjectW hook.
int realObject(HGDIOBJ object, int size, LPVOID buffer) {
    return getObjectOriginal ? getObjectOriginal(object, size, buffer) : GetObjectW(object, size, buffer);
}

bool wanted(const LOGFONTW& font, int p) {
    return p != 100 && depth == 0 && font.lfHeight != 0 && font.lfFaceName[0] != L'@' &&
           !policy::protectedFace(font.lfFaceName, font.lfCharSet);
}
void apply(LOGFONTW& font, int p) {
    font.lfHeight = MulDiv(font.lfHeight, p, 100);
    font.lfWidth = MulDiv(font.lfWidth, p, 100);
}
void remember(HFONT font, const LOGFONTW& requested) {
    if (!font) return;
    AcquireSRWLockExclusive(&lock);
    scaled[font] = {requested.lfHeight, requested.lfWidth};
    ReleaseSRWLockExclusive(&lock);
}

HFONT WINAPI createIndirectHook(const LOGFONTW* font) {
    const int p = percentage();
    if (!font || !wanted(*font, p)) return createIndirectOriginal(font);
    Guard guard;
    LOGFONTW copy = *font;
    apply(copy, p);
    HFONT result = createIndirectOriginal(&copy);
    remember(result, *font);
    return result;
}
HFONT WINAPI createIndirectExHook(const ENUMLOGFONTEXDVW* font) {
    const int p = percentage();
    if (!font || !wanted(font->elfEnumLogfontEx.elfLogFont, p)) return createIndirectExOriginal(font);
    // GDI reads only dvNumAxes design values, so the caller's buffer may end there.
    const DWORD axes = font->elfDesignVector.dvNumAxes;
    if (axes > MM_MAX_NUMAXES) return createIndirectExOriginal(font);
    Guard guard;
    ENUMLOGFONTEXDVW copy{};
    memcpy(&copy, font, offsetof(ENUMLOGFONTEXDVW, elfDesignVector) + offsetof(DESIGNVECTOR, dvValues) + axes * sizeof(LONG));
    apply(copy.elfEnumLogfontEx.elfLogFont, p);
    HFONT result = createIndirectExOriginal(&copy);
    remember(result, font->elfEnumLogfontEx.elfLogFont);
    return result;
}
HFONT WINAPI createHook(int height, int width, int escapement, int orientation, int weight, DWORD italic,
                        DWORD underline, DWORD strikeOut, DWORD charset, DWORD precision, DWORD clip,
                        DWORD quality, DWORD pitch, LPCWSTR face) {
    LOGFONTW requested{};
    requested.lfHeight = height;
    requested.lfWidth = width;
    requested.lfCharSet = static_cast<BYTE>(charset);
    if (face) wcsncpy_s(requested.lfFaceName, face, _TRUNCATE);
    const int p = percentage();
    if (!wanted(requested, p))
        return createOriginal(height, width, escapement, orientation, weight, italic, underline, strikeOut,
                              charset, precision, clip, quality, pitch, face);
    Guard guard;
    LOGFONTW copy = requested;
    apply(copy, p);
    HFONT result = createOriginal(copy.lfHeight, copy.lfWidth, escapement, orientation, weight, italic, underline,
                                  strikeOut, charset, precision, clip, quality, pitch, face);
    remember(result, requested);
    return result;
}
int WINAPI getObjectHook(HANDLE object, int size, LPVOID buffer) {
    const int result = getObjectOriginal(object, size, buffer);
    if (!buffer || result < static_cast<int>(sizeof(LOGFONTW)) || GetObjectType(object) != OBJ_FONT) return result;
    AcquireSRWLockShared(&lock);
    if (auto it = scaled.find(static_cast<HFONT>(object)); it != scaled.end()) {
        auto* font = static_cast<LOGFONTW*>(buffer);
        font->lfHeight = it->second.height;
        font->lfWidth = it->second.width;
    }
    ReleaseSRWLockShared(&lock);
    return result;
}
BOOL WINAPI deleteObjectHook(HGDIOBJ object) {
    if (object && GetObjectType(object) == OBJ_FONT) {
        AcquireSRWLockExclusive(&lock);
        scaled.erase(static_cast<HFONT>(object));
        ReleaseSRWLockExclusive(&lock);
    }
    return deleteObjectOriginal(object);
}
}

// Scope the selected font to one call. Restoring it before DeleteObject is
// required even for DT_CALCRECT, nested drawing calls and failed draws.
class FontScope {
    HDC dc = nullptr;
    HFONT replacement = nullptr;
    HGDIOBJ previous = nullptr;
    LOGFONTW font{};  // target face at the original height
    wchar_t face[LF_FACESIZE]{};
    double scale = 1.0;
    LONG naturalWidth = 0;

    HFONT build() const {
        LOGFONTW scaled = font;
        scaled.lfHeight = policy::fitHeight(font.lfHeight, scale);
        // The source font already has the text size; do not scale it again.
        sizing::Guard guard;
        return CreateFontIndirectW(&scaled);
    }
public:
    FontScope(HDC hdc, const wchar_t* text, UINT length, bool glyphIndices = false) {
        if (!hdc || glyphIndices || t_internal || !length || policy::protectedText(text, length)) return;
        auto rt = GetRuntimeSnapshot();
        if (!rt || !rt->settings.explorer || !rt->gdiValid || rt->settings.disableGdi) return;
        LOGFONTW current{};
        // The real height, text size included, so the target face matches it.
        if (sizing::realObject(GetCurrentObject(hdc, OBJ_FONT), sizeof(current), &current) != sizeof(current)) return;
        // '@' faces are vertical CJK layouts; a horizontal face would rotate them.
        if (current.lfFaceName[0] == L'@' || policy::protectedFace(current.lfFaceName, current.lfCharSet)) return;
        // Face names such as "Segoe UI Black" carry their weight in the name.
        TEXTMETRICW metrics{};
        if (GetTextMetricsW(hdc, &metrics) && metrics.tmWeight > current.lfWeight) current.lfWeight = metrics.tmWeight;
        current.lfWeight = std::max<LONG>(current.lfWeight, policy::nameWeight(current.lfFaceName));
        const int weight = rt->settings.classicWeight < 0 ? rt->settings.fontWeight : rt->settings.classicWeight;
        if (weight > 0 && (current.lfWeight < 600 || rt->settings.forceBaseWeight))
            current.lfWeight = weight;
        const auto& selected = GdiFaceForWeight(rt->defaultFont, current.lfWeight);
        if (selected.empty() || selected.size() >= LF_FACESIZE ||
            policy::protectedFace(selected.c_str()) || EqualsCI(current.lfFaceName, selected)) return;
        wcscpy_s(face, selected.c_str());
        // A script charset the target lacks would make the mapper pick another face.
        current.lfCharSet = DEFAULT_CHARSET;
        // A stretched or raster average width belongs to the original face.
        current.lfWidth = 0;
        wcscpy_s(current.lfFaceName, face);
        font = current;
        replacement = build();
        if (!replacement) return;
        previous = SelectObject(hdc, replacement);
        if (!previous || previous == HGDI_ERROR) {
            DeleteObject(replacement);
            replacement = nullptr;
            return;
        }
        dc = hdc;
        TEXTMETRICW natural{};
        if (GetTextMetricsW(dc, &natural)) naturalWidth = natural.tmAveCharWidth;
        wchar_t realized[LF_FACESIZE]{};
        // DirectWrite family names are not always GDI face names. Never let
        // the mapper substitute a third font for a name GDI does not know.
        bool missing = !GetTextFaceW(dc, LF_FACESIZE, realized) || _wcsicmp(realized, face) != 0;
        if (!missing && length) {
            std::vector<WORD> glyphs(length);
            missing = GetGlyphIndicesW(dc, text, length, glyphs.data(), GGI_MARK_NONEXISTING_GLYPHS) == GDI_ERROR;
            for (UINT i = 0; !missing && i < length; ++i) {
                if (glyphs[i] == 0xffff && !policy::invisibleControl(text[i])) missing = true;
            }
        }
        // GDI font linking varies by family. Preserve the original run
        // when the replacement lacks a character instead of drawing tofu.
        if (missing) {
            SelectObject(dc, previous);
            DeleteObject(replacement);
            replacement = nullptr;
            dc = nullptr;
        }
    }
    ~FontScope() {
        if (dc) SelectObject(dc, previous);
        if (replacement) DeleteObject(replacement);
    }
    FontScope(const FontScope&) = delete;
    FontScope& operator=(const FontScope&) = delete;

    static constexpr double kMinWidth = 0.8;
    static constexpr double kMinScale = 0.85;
    bool active() const { return dc != nullptr; }
    // Give the run back to the original font. Its metrics are what the
    // control was laid out for, so it fits where the target cannot.
    void revert() {
        if (!dc) return;
        SelectObject(dc, previous);
        DeleteObject(replacement);
        replacement = nullptr;
        dc = nullptr;
    }
    double currentScale() const { return scale; }
    // Rebuild the replacement at a smaller scale. Returns false when the
    // requested scale is not smaller or the rebuild fails, so the caller
    // stops shrinking; on failure the previous font stays selected.
    bool condense(double ratio) {
        if (!dc || ratio >= 1.0 || ratio <= 0) return false;
        TEXTMETRICW metrics{};
        if (!GetTextMetricsW(dc, &metrics)) return false;
        LONG width = std::max<LONG>(1, static_cast<LONG>(std::floor(metrics.tmAveCharWidth * ratio)));
        // Narrower than this is unreadable; the caller falls back to the original face.
        width = std::max<LONG>(width, static_cast<LONG>(std::ceil(naturalWidth * kMinWidth)));
        if (width >= metrics.tmAveCharWidth) return false;
        const LONG saved = font.lfWidth;
        font.lfWidth = width;
        HFONT rebuilt = build();
        if (!rebuilt) {
            font.lfWidth = saved;
            return false;
        }
        HGDIOBJ outgoing = SelectObject(dc, rebuilt);
        if (!outgoing || outgoing == HGDI_ERROR) {
            DeleteObject(rebuilt);
            font.lfWidth = saved;
            return false;
        }
        if (outgoing != previous) DeleteObject(outgoing);
        replacement = rebuilt;
        return true;
    }
    bool rescale(double next) {
        if (!dc || !(next < scale) || next < kMinScale) return false;
        double prior = scale;
        scale = next;
        HFONT rebuilt = build();
        if (!rebuilt) {
            scale = prior;
            return false;
        }
        HGDIOBJ outgoing = SelectObject(dc, rebuilt);
        if (!outgoing || outgoing == HGDI_ERROR) {
            DeleteObject(rebuilt);
            scale = prior;
            return false;
        }
        // `outgoing` is the previous replacement; the original font is
        // still owned by `previous` and is restored by the destructor.
        if (outgoing != previous) DeleteObject(outgoing);
        replacement = rebuilt;
        return true;
    }
};

decltype(&DrawTextW) drawTextOriginal;
decltype(&DrawTextExW) drawTextExOriginal;
decltype(&GetTextExtentPoint32W) extentOriginal;

// Shrink a substituted font, within readable limits, until the block fits
// the box the application gave it, else hand it back to the original font.
// Fixed-size boxes are designed around the original font, so this guard is
// what stops buttons, labels and static text from clipping.
void fitBox(FontScope& scope, HDC dc, LPCWSTR text, UINT length, const RECT* rect, UINT flags,
            LPDRAWTEXTPARAMS params, bool probeHeight) {
    if (!scope.active() || !rect || !length) return;
    // Measuring calls and ellipsis draws report or truncate rather than clip.
    if (flags & (DT_CALCRECT | DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS)) return;
    // Some controls (the Properties checkboxes) pass a box wider than the
    // window they draw in; anything past the window's client edge is clipped.
    RECT visible = *rect;
    RECT client{};
    bool bounded = false;
    if (HWND window = WindowFromDC(dc); window && GetClientRect(window, &client))
        bounded = true;
    // Themed controls draw into a buffered-paint bitmap the size of the
    // control; its clip box is that size. Skip the 1x1 stock bitmap.
    else if (GetObjectType(dc) == OBJ_MEMDC && GetClipBox(dc, &client) != ERROR && client.right - client.left > 1)
        bounded = true;
    if (bounded) {
        const LONG left = std::max(visible.left, client.left), right = std::min(visible.right, client.right);
        if (flags & DT_CENTER) {
            // Centred text grows from the box's centre, so the nearer edge limits both sides.
            const LONG centre = (visible.left + visible.right) / 2;
            const LONG half = std::min(centre - left, right - centre);
            if (half > 0) { visible.left = centre - half; visible.right = centre + half; }
        } else if (right > left) {
            visible.left = left;
            visible.right = right;
        }
    }
    rect = &visible;
    const int boxWidth = rect->right - rect->left - (params ? params->iLeftMargin + params->iRightMargin : 0);
    const int boxHeight = rect->bottom - rect->top;
    if (boxWidth <= 0 || boxHeight <= 0) return;
    const bool singleLine = (flags & DT_SINGLELINE) != 0;
    for (int tries = 0; tries < 16 && scope.active(); ++tries) {
        if (singleLine) {
            SIZE size{};
            if (extentOriginal && extentOriginal(dc, text, static_cast<int>(length), &size) && size.cx > boxWidth) {
                if (scope.condense(static_cast<double>(boxWidth) / size.cx)) continue;
                scope.revert();
                break;
            }
            TEXTMETRICW metrics{};
            if (GetTextMetricsW(dc, &metrics)) {
                const int line = metrics.tmHeight;
                if (line > boxHeight) {
                    if (scope.rescale(scope.currentScale() * static_cast<double>(boxHeight) / line * 0.98)) continue;
                    scope.revert();
                    break;
                }
            }
            break;
        }
        if (!probeHeight || !(drawTextOriginal || (params && drawTextExOriginal))) break;
        // Wrapped text re-flows inside the width, so only the block height
        // can still overrun the box. DT_CALCRECT measures without drawing.
        RECT probe = *rect;
        const UINT probeFlags = (flags | DT_CALCRECT) & ~DT_MODIFYSTRING;
        if (params && drawTextExOriginal) {
            DRAWTEXTPARAMS probeParams = *params;
            drawTextExOriginal(dc, const_cast<LPWSTR>(text), static_cast<int>(length), &probe, probeFlags, &probeParams);
        } else {
            drawTextOriginal(dc, text, static_cast<int>(length), &probe, probeFlags);
        }
        const int needed = probe.bottom - probe.top;
        double ratio = 1.0;
        if (needed > boxHeight) ratio = std::min(ratio, static_cast<double>(boxHeight) / needed);
        const int neededWidth = probe.right - probe.left;
        if (neededWidth > rect->right - rect->left)
            ratio = std::min(ratio, static_cast<double>(rect->right - rect->left) / neededWidth);
        if (ratio < 1.0) {
            if (scope.condense(ratio)) continue;
            if (scope.rescale(scope.currentScale() * ratio * 0.98)) continue;
            scope.revert();
        }
        break;
    }
}

int WINAPI drawTextHook(HDC dc, LPCWSTR text, int length, LPRECT rect, UINT flags) {
    FontScope font(dc, text, policy::textLength(text, length));
    fitBox(font, dc, text, policy::textLength(text, length), rect, flags, nullptr, true);
    return drawTextOriginal(dc, text, length, rect, flags);
}
int WINAPI drawTextExHook(HDC dc, LPWSTR text, int length, LPRECT rect, UINT flags, LPDRAWTEXTPARAMS params) {
    FontScope font(dc, text, policy::textLength(text, length));
    fitBox(font, dc, text, policy::textLength(text, length), rect, flags, params, true);
    return drawTextExOriginal(dc, text, length, rect, flags, params);
}
decltype(&TextOutW) textOutOriginal;
BOOL WINAPI textOutHook(HDC dc, int x, int y, LPCWSTR text, int length) {
    FontScope font(dc, text, length < 0 ? 0 : length);
    return textOutOriginal(dc, x, y, text, length);
}
decltype(&ExtTextOutW) extTextOutOriginal;
BOOL WINAPI extTextOutHook(HDC dc, int x, int y, UINT flags, const RECT* rect, LPCWSTR text, UINT length, const INT* widths) {
    // Pre-shaped glyph indices belong to the original face, not the new face.
    FontScope font(dc, text, length, (flags & ETO_GLYPH_INDEX) != 0 || widths != nullptr);
    return extTextOutOriginal(dc, x, y, flags, rect, text, length, widths);
}
BOOL WINAPI extentHook(HDC dc, LPCWSTR text, int length, LPSIZE size) {
    FontScope font(dc, text, length < 0 ? 0 : length);
    return extentOriginal(dc, text, length, size);
}
decltype(&GetTextExtentExPointW) extentExOriginal;
BOOL WINAPI extentExHook(HDC dc, LPCWSTR text, int length, int maxExtent, LPINT fit, LPINT widths, LPSIZE size) {
    FontScope font(dc, text, length < 0 ? 0 : length);
    return extentExOriginal(dc, text, length, maxExtent, fit, widths, size);
}
decltype(&DrawThemeText) themeOriginal;
HRESULT WINAPI themeHook(HTHEME theme, HDC dc, int part, int state, LPCWSTR text, int length, DWORD flags, DWORD flags2, const RECT* rect) {
    FontScope font(dc, text, policy::textLength(text, length));
    fitBox(font, dc, text, policy::textLength(text, length), rect, flags, nullptr, true);
    return themeOriginal(theme, dc, part, state, text, length, flags, flags2, rect);
}
decltype(&DrawThemeTextEx) themeExOriginal;
HRESULT WINAPI themeExHook(HTHEME theme, HDC dc, int part, int state, LPCWSTR text, int length, DWORD flags, LPRECT rect, const DTTOPTS* opts) {
    FontScope font(dc, text, policy::textLength(text, length));
    // A measuring call has no final box yet, so it is not fitted.
    if (!(opts && (opts->dwFlags & DTT_CALCRECT))) {
        fitBox(font, dc, text, policy::textLength(text, length), rect, flags, nullptr, true);
    }
    return themeExOriginal(theme, dc, part, state, text, length, flags, rect, opts);
}


bool Install() {
    auto user = GetModuleHandleW(L"user32.dll");
    auto gdi = GetModuleHandleW(L"gdi32.dll");
    auto theme = GetModuleHandleW(L"uxtheme.dll");
    if (!theme) theme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!user || !gdi || !theme) return false;
    bool ok = true;
    ok &= InstallFunctionHook(user, "DrawTextW", drawTextHook, &drawTextOriginal);
    ok &= InstallFunctionHook(user, "DrawTextExW", drawTextExHook, &drawTextExOriginal);
    ok &= InstallFunctionHook(gdi, "TextOutW", textOutHook, &textOutOriginal);
    ok &= InstallFunctionHook(gdi, "ExtTextOutW", extTextOutHook, &extTextOutOriginal);
    ok &= InstallFunctionHook(gdi, "GetTextExtentPoint32W", extentHook, &extentOriginal);
    ok &= InstallFunctionHook(gdi, "GetTextExtentExPointW", extentExHook, &extentExOriginal);
    ok &= InstallFunctionHook(theme, "DrawThemeText", themeHook, &themeOriginal);
    ok &= InstallFunctionHook(theme, "DrawThemeTextEx", themeExHook, &themeExOriginal);
    ok &= InstallFunctionHook(gdi, "CreateFontIndirectW", sizing::createIndirectHook, &sizing::createIndirectOriginal);
    ok &= InstallFunctionHook(gdi, "CreateFontIndirectExW", sizing::createIndirectExHook, &sizing::createIndirectExOriginal);
    ok &= InstallFunctionHook(gdi, "CreateFontW", sizing::createHook, &sizing::createOriginal);
    ok &= InstallFunctionHook(gdi, "GetObjectW", sizing::getObjectHook, &sizing::getObjectOriginal);
    ok &= InstallFunctionHook(gdi, "DeleteObject", sizing::deleteObjectHook, &sizing::deleteObjectOriginal);
    return ok;
}
} // namespace explorer_gdi

void InstallGdiHooks(const Runtime& rt) {
    if (rt.settings.disableGdi || g_gdiHooksInstalled) {
        return;
    }
    if (!rt.gdiValid) {
        Wh_Log(L"GDI replacement disabled: no verified GDI face");
        return;
    }

    if (rt.settings.explorer) {
        g_gdiHooksInstalled = explorer_gdi::Install();
        Wh_Log(L"Explorer classic area GDI=%d, size=%d%%",
               g_gdiHooksInstalled, rt.settings.classicScale);
        return;
    }
    HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll");
    // Windhawk can load the mod before an app loads
    // user32.dll. Load it so the drawing hooks have a target. The reference
    // is kept for the life of the process, since user32 doesn't support
    // being unloaded.
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        user32 = LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    SetUser32Range(user32);
    InstallFunctionHook(gdi32, "GetTextFaceAliasW", GetTextFaceAliasW_Hook,
                        &g_origGetTextFaceAliasW);
    InstallFunctionHook(gdi32, "CreateFontIndirectW", CreateFontIndirectW_Hook,
                        &g_origCreateFontIndirectW);
    InstallFunctionHook(gdi32, "CreateFontIndirectA", CreateFontIndirectA_Hook,
                        &g_origCreateFontIndirectA);
    InstallFunctionHook(gdi32, "CreateFontIndirectExW",
                        CreateFontIndirectExW_Hook,
                        &g_origCreateFontIndirectExW);
    InstallFunctionHook(gdi32, "CreateFontIndirectExA",
                        CreateFontIndirectExA_Hook,
                        &g_origCreateFontIndirectExA);
    InstallFunctionHook(gdi32, "CreateFontW", CreateFontW_Hook,
                        &g_origCreateFontW);
    InstallFunctionHook(gdi32, "CreateFontA", CreateFontA_Hook,
                        &g_origCreateFontA);
    InstallFunctionHook(user32, "DrawTextW", DrawTextW_Hook, &g_origDrawTextW);
    InstallFunctionHook(user32, "DrawTextExW", DrawTextExW_Hook,
                        &g_origDrawTextExW);

    g_gdiHooksInstalled = true;
}

void InstallDirectWriteHooks(const Runtime& rt) {
    if (rt.settings.disableDirectWrite || g_dwHooksInstalled) {
        return;
    }
    if (!rt.dwValid || !g_dwFactory) {
        Wh_Log(L"DirectWrite replacement disabled: no verified family");
        return;
    }

    void** vtable = *reinterpret_cast<void***>(g_dwFactory);
    if (!InstallVtableHook(vtable, 15, CreateTextFormat_Hook,
                           &g_origCreateTextFormat)) {
        Wh_Log(L"Failed to hook IDWriteFactory::CreateTextFormat");
    }

    ComPtr<IDWriteTextFormat> testFormat;
    ComPtr<IDWriteTextLayout> testLayout;
    const auto* testFamily = &rt.defaultFont.dwFamily;
    if (testFamily->empty()) {
        for (const auto& rule : rt.fontRules) {
            if (!rule.replacement.dwFamily.empty()) {
                testFamily = &rule.replacement.dwFamily;
                break;
            }
        }
    }
    if (SUCCEEDED(g_dwFactory->CreateTextFormat(
            testFamily->c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f,
            L"en-us", testFormat.GetAddressOf())) &&
        SUCCEEDED(g_dwFactory->CreateTextLayout(
            L"x", 1, testFormat.Get(), 100.0f, 100.0f, testLayout.GetAddressOf()))) {
        auto** layoutVtable = *reinterpret_cast<void***>(testLayout.Get());
        InstallVtableHook(layoutVtable, 31, SetFontFamilyName_Hook,
                          &g_origSetFontFamilyName);
    } else {
        Wh_Log(L"Could not create a DirectWrite layout to install font hooks");
    }

    IDWriteFactory6* factory6 = nullptr;
    if (SUCCEEDED(g_dwFactory->QueryInterface(
            __uuidof(IDWriteFactory6), reinterpret_cast<void**>(&factory6))) &&
        factory6) {
        void** vtable6 = *reinterpret_cast<void***>(factory6);
        // IDWriteFactory6::CreateTextFormat (variable-axis overload).
        if (!InstallVtableHook(vtable6, 54, CreateTextFormat6_Hook,
                               &g_origCreateTextFormat6)) {
            Wh_Log(L"Failed to hook IDWriteFactory6::CreateTextFormat");
        }
        factory6->Release();
    } else {
        Wh_Log(
            L"IDWriteFactory6 is unavailable; variable-axis formats are not "
            L"hooked");
    }

    ComPtr<IDWriteFactory2> factory2;
    ComPtr<IDWriteFontFallback> fallback;
    if (SUCCEEDED(g_dwFactory->QueryInterface(IID_PPV_ARGS(factory2.GetAddressOf()))) &&
        SUCCEEDED(factory2->GetSystemFontFallback(fallback.GetAddressOf())) &&
        fallback) {
        auto** fallbackVtable = *reinterpret_cast<void***>(fallback.Get());
        InstallVtableHook(fallbackVtable, 3, MapCharacters_Hook,
                          &g_origMapCharacters);
        ComPtr<IDWriteFontFallback1> fallback1;
        if (SUCCEEDED(fallback.As(&fallback1))) {
            auto** fallback1Vtable = *reinterpret_cast<void***>(fallback1.Get());
            InstallVtableHook(fallback1Vtable, 4, MapCharacters1_Hook,
                              &g_origMapCharacters1);
        }
    } else {
        Wh_Log(L"Could not get the DirectWrite system font fallback");
    }

    g_dwHooksInstalled = true;
}

bool CreateDWriteFactory() {
    if (!g_dwModule) {
        g_dwModule =
            LoadLibraryExW(L"dwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!g_dwModule) {
        Wh_Log(L"Failed to load dwrite.dll");
        return false;
    }
    using DWriteCreateFactory_t =
        HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID, IUnknown**);
    auto createFactory = reinterpret_cast<DWriteCreateFactory_t>(
        GetProcAddress(g_dwModule, "DWriteCreateFactory"));
    if (!createFactory) {
        Wh_Log(L"DWriteCreateFactory was not found");
        return false;
    }
    HRESULT hr =
        createFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                      reinterpret_cast<IUnknown**>(&g_dwFactory));
    if (FAILED(hr) || !g_dwFactory) {
        if (g_dwFactory) {
            g_dwFactory->Release();
            g_dwFactory = nullptr;
        }
        Wh_Log(L"DWriteCreateFactory failed (hr=0x%08X)",
               static_cast<unsigned>(hr));
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Refreshing open windows
// ---------------------------------------------------------------------------

std::atomic<bool> g_refreshWindows{false};

using GetWindowThreadProcessId_t = decltype(&GetWindowThreadProcessId);

struct WindowCollector {
    DWORD processId;
    GetWindowThreadProcessId_t getWindowProcess;
    std::vector<HWND> windows;
};

BOOL CALLBACK CollectProcessWindow(HWND window, LPARAM param) {
    auto& collector = *reinterpret_cast<WindowCollector*>(param);
    DWORD owner = 0;
    collector.getWindowProcess(window, &owner);
    if (owner == collector.processId) {
        collector.windows.push_back(window);
    }
    return TRUE;
}

// The thread that finishes startup later, and the event that stops it.
HANDLE g_followUpThread = nullptr;
HANDLE g_followUpStop = nullptr;

bool IsFollowUpStopping() {
    return g_followUpStop && WaitForSingleObject(g_followUpStop, 0) == WAIT_OBJECT_0;
}

struct WindowRefresher {
    decltype(&EnumWindows) enumWindows = nullptr;
    GetWindowThreadProcessId_t getWindowProcess = nullptr;
    decltype(&SendMessageTimeoutW) sendTimeout = nullptr;
    decltype(&SendNotifyMessageW) sendNotify = nullptr;

    // user32 functions are looked up here, keeping user32.dll out of processes
    // the mod skips.
    bool Load() {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (!user32) {
            return false;
        }
        enumWindows = reinterpret_cast<decltype(enumWindows)>(
            GetProcAddress(user32, "EnumWindows"));
        getWindowProcess = reinterpret_cast<GetWindowThreadProcessId_t>(
            GetProcAddress(user32, "GetWindowThreadProcessId"));
        sendTimeout = reinterpret_cast<decltype(sendTimeout)>(
            GetProcAddress(user32, "SendMessageTimeoutW"));
        sendNotify = reinterpret_cast<decltype(sendNotify)>(
            GetProcAddress(user32, "SendNotifyMessageW"));
        return enumWindows && getWindowProcess && sendTimeout && sendNotify;
    }

    bool OwnsWindow(HWND window) const {
        DWORD owner = 0;
        getWindowProcess(window, &owner);
        return owner == GetCurrentProcessId();
    }

    // Sends the notifications Windows sends when the user changes text
    // metrics, so the window creates its fonts again through the hooks.
    // Windows drops WM_SETTINGCHANGE unless it is sent synchronously, so it
    // goes out with a short timeout that skips hung windows; WM_FONTCHANGE is
    // sent without waiting. Returns false if the window was too busy.
    bool Refresh(HWND window) const {
        constexpr UINT kSendFlags = SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT;
        constexpr UINT kSendTimeoutMs = 200;
        // SystemParametersInfo names the changed section in lParam, and some
        // apps ignore the message without it. The windows belong to this
        // process, so the pointer stays valid for the synchronous send.
        const auto section = reinterpret_cast<LPARAM>(L"WindowMetrics");
        for (WPARAM change : {SPI_SETNONCLIENTMETRICS, SPI_SETICONTITLELOGFONT}) {
            DWORD_PTR result = 0;
            if (!sendTimeout(window, WM_SETTINGCHANGE, change, section, kSendFlags,
                             kSendTimeoutMs, &result)) {
                return !OwnsWindow(window);
            }
        }
        sendNotify(window, WM_FONTCHANGE, 0, 0);
        return true;
    }
};

// Asks this process's windows to reload their fonts and returns the ones that
// were too busy to answer.
std::vector<HWND> RefreshOpenWindows() {
    std::vector<HWND> busy;
    WindowRefresher refresher;
    if (!refresher.Load()) {
        return busy;
    }
    try {
        WindowCollector collector{GetCurrentProcessId(), refresher.getWindowProcess, {}};
        refresher.enumWindows(CollectProcessWindow, reinterpret_cast<LPARAM>(&collector));
        for (HWND window : collector.windows) {
            if (IsFollowUpStopping()) {
                return {};
            }
            if (!refresher.Refresh(window)) {
                busy.push_back(window);
            }
        }
        if (!collector.windows.empty()) {
            Wh_Log(L"Asked %zu open windows to reload their fonts (%zu busy)",
                   collector.windows.size(), busy.size());
        }
    } catch (...) {
        // A refresh is a convenience. Skip it if memory runs out.
    }
    return busy;
}

// ---------------------------------------------------------------------------
// Finishing startup later
// ---------------------------------------------------------------------------

// Right after sign-in, a font installed for one user may not be available yet,
// and shell windows can be too busy to answer a refresh. A thread finishes both
// jobs. It only runs while there is something left to do.

void ApplyRuntime(std::shared_ptr<const Runtime> runtime,
                  const std::wstring& processName) {
    PublishRuntime(runtime);
    LogInitInfo(*runtime, processName);
    const bool hadGdiHooks = g_gdiHooksInstalled;
    const bool hadDwHooks = g_dwHooksInstalled;
    InstallGdiHooks(*runtime);
    InstallDirectWriteHooks(*runtime);
    if ((g_gdiHooksInstalled != hadGdiHooks || g_dwHooksInstalled != hadDwHooks) &&
        !Wh_ApplyHookOperations()) {
        Wh_Log(L"Failed to apply newly installed font hooks");
    }
}

bool HasMissingFonts(const Runtime& rt) {
    return !rt.missingGdiFamilies.empty() || !rt.missingDwFamilies.empty();
}

// Checks whether a family that was missing can be found now.
bool MissingFontAppeared(const Runtime& rt) {
    InternalScope internalScope;
    if (!rt.missingGdiFamilies.empty()) {
        GdiFontCatalog catalog(true);
        if (catalog.dc) {
            EnumerateGdiFonts(catalog);
            for (const auto& family : rt.missingGdiFamilies) {
                const auto lower = ToLower(family);
                for (const auto& [name, candidate] : catalog.candidates) {
                    if (name == lower || candidate.base == lower) {
                        return true;
                    }
                }
            }
        }
    }
    if (!rt.missingDwFamilies.empty() && (g_dwFactory || CreateDWriteFactory())) {
        ComPtr<IDWriteFontCollection> collection;
        if (SUCCEEDED(g_dwFactory->GetSystemFontCollection(collection.GetAddressOf(),
                                                           TRUE))) {
            std::wstring resolved;
            for (const auto& family : rt.missingDwFamilies) {
                if (FindDWriteFamily(collection.Get(), family, &resolved)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Signals an event when a font is installed. Windows lists installed fonts in
// the registry, per computer and per user. The mod only reads these keys.
class FontListWatcher {
public:
    explicit FontListWatcher(HKEY root) : m_root(root) {}
    FontListWatcher(const FontListWatcher&) = delete;
    FontListWatcher& operator=(const FontListWatcher&) = delete;
    ~FontListWatcher() {
        // Closing the key signals the event, so close the event last.
        CloseKey();
        if (m_event) {
            CloseHandle(m_event);
        }
    }

    // Starts watching for the next change. Returns null when it can't.
    HANDLE Watch() {
        if (!m_event) {
            m_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (!m_event) {
                return nullptr;
            }
        }
        if (!m_isFontsKey) {
            CloseKey();
            m_isFontsKey = Open(L"Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts");
            // Windows creates the user's key with their first font. Until then,
            // watch for new keys next to it.
            if (!m_isFontsKey && !Open(L"Software\\Microsoft\\Windows NT\\CurrentVersion")) {
                return nullptr;
            }
        }
        const DWORD filter =
            REG_NOTIFY_CHANGE_NAME | (m_isFontsKey ? REG_NOTIFY_CHANGE_LAST_SET : 0);
        if (RegNotifyChangeKeyValue(m_key, FALSE, filter, m_event, TRUE) != ERROR_SUCCESS) {
            CloseKey();
            return nullptr;
        }
        // Closing a watched key signals the event too.
        ResetEvent(m_event);
        return m_event;
    }

private:
    bool Open(PCWSTR path) {
        if (RegOpenKeyExW(m_root, path, 0, KEY_NOTIFY, &m_key) != ERROR_SUCCESS) {
            m_key = nullptr;
        }
        return m_key != nullptr;
    }

    void CloseKey() {
        if (m_key) {
            RegCloseKey(m_key);
            m_key = nullptr;
        }
        m_isFontsKey = false;
    }

    HKEY m_root;
    HKEY m_key = nullptr;
    bool m_isFontsKey = false;
    HANDLE m_event = nullptr;
};

DWORD WINAPI FollowUpThread(void* param) {
    std::unique_ptr<std::vector<HWND>> windows(static_cast<std::vector<HWND>*>(param));
    constexpr DWORD kDelaysMs[] = {2000, 3000, 5000, 10000, 20000, 30000, 60000};
    size_t attempt = 0;
    FontListWatcher watchers[] = {FontListWatcher(HKEY_CURRENT_USER),
                                  FontListWatcher(HKEY_LOCAL_MACHINE)};
    HANDLE fontListChanged[std::size(watchers)] = {};
    try {
        while (true) {
            auto rt = GetRuntimeSnapshot();
            const bool fontsMissing = rt && HasMissingFonts(*rt);
            if (!fontsMissing && windows->empty()) {
                break;
            }

            HANDLE handles[1 + std::size(watchers)] = {g_followUpStop};
            DWORD handleCount = 1;
            if (fontsMissing) {
                for (size_t i = 0; i < std::size(watchers); ++i) {
                    if (!fontListChanged[i]) {
                        fontListChanged[i] = watchers[i].Watch();
                    }
                    if (fontListChanged[i]) {
                        handles[handleCount++] = fontListChanged[i];
                    }
                }
            }
            const bool attemptsLeft = attempt < std::size(kDelaysMs);
            // Some installed fonts only ever work in one renderer, such as
            // bitmap fonts in GDI. Don't keep waiting for the other one.
            if (!attemptsLeft && (handleCount == 1 || !rt->awaitingInstall)) {
                break;
            }
            const DWORD wait = WaitForMultipleObjects(
                handleCount, handles, FALSE, attemptsLeft ? kDelaysMs[attempt] : INFINITE);
            if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
                break;
            }
            if (wait != WAIT_TIMEOUT) {
                // The font is listed just before it can be used, and several
                // are often installed together, so start the delays again.
                for (auto& changed : fontListChanged) {
                    if (changed == handles[wait - WAIT_OBJECT_0]) {
                        changed = nullptr;
                    }
                }
                attempt = 0;
                continue;
            }
            ++attempt;

            if (fontsMissing && MissingFontAppeared(*rt)) {
                auto processName = GetProcessBaseName();
                Wh_Log(L"A missing font is available now; applying it");
                std::shared_ptr<const Runtime> updated =
                    BuildRuntime(LoadSettings(processName), true);
                ApplyRuntime(updated, processName);
                if (updated->missingGdiFamilies.size() + updated->missingDwFamilies.size() <
                    rt->missingGdiFamilies.size() + rt->missingDwFamilies.size()) {
                    // Keep looking for the rest.
                    attempt = 0;
                }
                if (g_refreshWindows) {
                    *windows = RefreshOpenWindows();
                }
                continue;
            }
            WindowRefresher refresher;
            if (!refresher.Load()) {
                windows->clear();
            }
            std::erase_if(*windows, [&](HWND window) {
                if (IsFollowUpStopping()) {
                    return false;
                }
                if (!refresher.OwnsWindow(window)) {
                    return true;
                }
                if (!refresher.Refresh(window)) {
                    return false;
                }
                Wh_Log(L"A window that was busy has reloaded its fonts");
                return true;
            });
            if (attempt == std::size(kDelaysMs)) {
                windows->clear();
            }
        }
    } catch (...) {
        Wh_Log(L"Stopped waiting for fonts after an exception");
    }
    return 0;
}

// Waits for the thread, so call it before changing or removing anything the
// thread uses.
void StopFollowUp() {
    if (g_followUpThread) {
        SetEvent(g_followUpStop);
        WaitForSingleObject(g_followUpThread, INFINITE);
        CloseHandle(g_followUpThread);
        g_followUpThread = nullptr;
    }
    if (g_followUpStop) {
        CloseHandle(g_followUpStop);
        g_followUpStop = nullptr;
    }
}

void StartFollowUp(std::vector<HWND> busyWindows) {
    auto rt = GetRuntimeSnapshot();
    if (!rt || (busyWindows.empty() && !HasMissingFonts(*rt))) {
        return;
    }
    try {
        auto windows = std::make_unique<std::vector<HWND>>(std::move(busyWindows));
        g_followUpStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_followUpStop) {
            return;
        }
        g_followUpThread = CreateThread(nullptr, 0, FollowUpThread, windows.get(), 0, nullptr);
        if (g_followUpThread) {
            windows.release();
        }
    } catch (...) {
        // Without the thread, changing a setting still tries again.
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk callbacks
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    std::wstring processName;
    try {
        processName = GetProcessBaseName();
        if (!IsSupportedShellProcess(processName)) {
            return FALSE;
        }
    } catch (...) {
        return FALSE;
    }

    std::shared_ptr<const Runtime> runtime;
    try {
        auto settings = LoadSettings(processName);
        if (settings.disableMod) {
            Wh_Log(L"Font replacement is off in '%s'", processName.c_str());
            return FALSE;
        }
        g_refreshWindows = settings.refreshWindows;
        if (!settings.disableDirectWrite) {
            CreateDWriteFactory();
        }
        runtime = BuildRuntime(std::move(settings), false);
    } catch (...) {
        Wh_Log(L"Exception while resolving fonts; mod will stay pass-through");
        return TRUE;
    }
    PublishRuntime(runtime);
    LogInitInfo(*runtime, processName);

    if (runtime->gdiValid || runtime->dwValid) {
        InstallGdiHooks(*runtime);
        if (runtime->settings.explorer && runtime->gdiValid && !g_gdiHooksInstalled)
            return FALSE;
        InstallDirectWriteHooks(*runtime);
    } else if (!runtime->settings.disableGdi || !runtime->settings.disableDirectWrite) {
        // Stay loaded. The follow-up thread applies the font once Windows
        // reports it.
        Wh_Log(
            L"Check that the selected font families are installed. "
            L"The mod will retry when fonts become available.");
    }

    Wh_Log(L"Initialization complete (GDI=%d DirectWrite=%d)",
           runtime->gdiValid ? 1 : 0, runtime->dwValid ? 1 : 0);
    return TRUE;
}

// Runs once the hooks are active. A process that was already running when
// the mod was turned on gets its open windows refreshed; a new process has
// none yet.
void Wh_ModAfterInit() {
    if (!GetRuntimeSnapshot()) {
        return;
    }
    StartFollowUp(g_refreshWindows ? RefreshOpenWindows() : std::vector<HWND>());
}

// The follow-up thread can install hooks, which isn't allowed after this.
void Wh_ModBeforeUninit() {
    StopFollowUp();
}

// Returning FALSE unloads the mod from this process until the settings change
// again. Wh_ModUninit then refreshes open windows after the hooks are gone, and
// Wh_ModInit decides afresh on the next change.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = FALSE;
    Wh_Log(L"Settings changed; rebuilding runtime");
    StopFollowUp();
    auto processName = GetProcessBaseName();
    g_refreshWindows = Wh_GetIntSetting(L"Rendering.RefreshWindows") != 0;
    std::shared_ptr<Runtime> runtime;
    try {
        if (!IsSupportedShellProcess(processName)) {
            PublishRuntime(nullptr);
            Wh_Log(L"'%s' is outside the mod's apps; unloading",
                   processName.c_str());
            return FALSE;
        }
        auto settings = LoadSettings(processName);
        if (settings.disableMod) {
            PublishRuntime(nullptr);
            Wh_Log(L"Font replacement is off in '%s'; unloading", processName.c_str());
            return FALSE;
        }
        if (!settings.disableDirectWrite && !g_dwFactory) {
            CreateDWriteFactory();
        }
        runtime = BuildRuntime(std::move(settings), true);
    } catch (...) {
        Wh_Log(
            L"Exception while rebuilding settings; keeping the previous "
            L"runtime");
        StartFollowUp({});
        return TRUE;
    }
    ApplyRuntime(runtime, processName);
    std::vector<HWND> busyWindows;
    if (g_refreshWindows) {
        busyWindows = RefreshOpenWindows();
    } else {
        Wh_Log(
            L"Settings applied. Existing text may keep the old font until the "
            L"app creates it again; reopen the app for a full refresh.");
    }
    StartFollowUp(std::move(busyWindows));
    return TRUE;
}

void Wh_ModUninit() {
    StopFollowUp();
    PublishRuntime(nullptr);
    explorer_gdi::sizing::scaled.clear();
    g_gdiHooksInstalled = false;
    g_dwHooksInstalled = false;
    // Windhawk has removed the hooks, so refreshed windows get their
    // original fonts back.
    if (g_refreshWindows) {
        RefreshOpenWindows();
    }
    if (g_dwFactory) {
        g_dwFactory->Release();
        g_dwFactory = nullptr;
    }
    if (g_dwModule) {
        FreeLibrary(g_dwModule);
        g_dwModule = nullptr;
    }
    Wh_Log(L"Uninitialized");
}
