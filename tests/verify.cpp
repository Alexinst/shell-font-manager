// Compile with WH_EDITING. These checks run in a standalone process.
#ifndef WH_EDITING
#error Tests require Windhawk editor stubs
#endif
#include "../shell-font-manager.wh.cpp"

#include <cstdio>

#define CHECK(test)                                                      \
    do {                                                                 \
        if (!(test)) {                                                   \
            std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #test); \
            return false;                                                \
        }                                                                \
    } while (false)

namespace classic = explorer_gdi;
namespace sizing = explorer_gdi::sizing;

struct Preferences {
    std::unordered_map<std::wstring, int> numbers = {{L"General.FontWeight", 0},
                                                     {L"General.TextSize", 100},
                                                     {L"General.ForceBaseWeight", 0},
                                                     {L"Rendering.RefreshWindows", 1}};
    std::unordered_map<std::wstring, std::wstring> families;

    Preferences() {
        for (std::wstring key :
             {L"ExplorerClassic", L"ExplorerModern", L"StartMenu", L"SettingsApp", L"OtherShell"}) {
            numbers[key + L".Enabled"] = 1;
            numbers[key + L".FontWeight"] = -1;
            numbers[key + L".TextSize"] = 0;
        }
    }

    Settings Read(PCWSTR process) {
        return ReadShellSettings(
            process, [&](PCWSTR k) { return numbers.at(k); },
            [&](PCWSTR k) { return families[k]; });
    }
};

bool TestAreas() {
    CHECK(IsSupportedShellProcess(L"Explorer.exe"));
    CHECK(IsSupportedShellProcess(L"SystemSettings.exe"));
    CHECK(!IsSupportedShellProcess(L"dwm.exe"));
    CHECK(!IsSupportedShellProcess(L"other.exe"));

    Preferences prefs;
    CHECK(prefs.Read(L"explorer.exe").IsDisabled());
    CHECK(prefs.Read(L"SystemSettings.exe").IsDisabled());
    prefs.families[L"ExplorerClassic.FontFamily"] = L"Segoe UI";
    auto config = prefs.Read(L"explorer.exe");
    CHECK(!config.gdi.IsDisabled() && config.directWrite.IsDisabled() && !config.IsDisabled());
    auto classicOnly = BuildRuntime(config, true);
    CHECK(classicOnly->gdiValid && !classicOnly->dwValid);
    CHECK(prefs.Read(L"StartMenuExperienceHost.exe").IsDisabled());

    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 500;
    prefs.numbers[L"General.TextSize"] = 105;
    prefs.numbers[L"ExplorerClassic.TextSize"] = 120;
    prefs.numbers[L"ExplorerClassic.FontWeight"] = 700;
    config = prefs.Read(L"explorer.exe");
    CHECK(config.gdi.style.scale == 120 && config.directWrite.style.scale == 105);
    CHECK(config.gdi.style.weight == 700 && config.directWrite.style.weight == 500);
    CHECK(config.ResolveWeight(400, config.gdi.style) == 700);
    CHECK(config.ResolveWeight(400, config.directWrite.style) == 500);
    auto split = BuildRuntime(config, true);
    CHECK(split->defaultFont.dwFamily == L"Arial");
    CHECK(GdiFaceForWeight(split->defaultFont, FW_NORMAL) == L"Segoe UI");
    prefs.families[L"ExplorerClassic.FontFamily"] = L"Missing Test Family 9832";
    auto missing = BuildRuntime(prefs.Read(L"explorer.exe"), true);
    CHECK(!missing->gdiValid && missing->dwValid);

    prefs.numbers[L"ExplorerClassic.Enabled"] = 0;
    config = prefs.Read(L"explorer.exe");
    CHECK(config.gdi.IsDisabled() && !config.directWrite.IsDisabled());
    prefs.numbers[L"ExplorerModern.Enabled"] = 0;
    CHECK(prefs.Read(L"explorer.exe").IsDisabled());
    prefs.numbers[L"StartMenu.Enabled"] = 0;
    prefs.numbers[L"OtherShell.TextSize"] = 90;
    prefs.numbers[L"SettingsApp.FontWeight"] = 0;
    CHECK(prefs.Read(L"StartMenuExperienceHost.exe").IsDisabled());
    CHECK(prefs.Read(L"SystemSettings.exe").directWrite.style.scale == 105);
    CHECK(prefs.Read(L"SystemSettings.exe").directWrite.style.weight == 0);
    CHECK(prefs.Read(L"ShellHost.exe").directWrite.style.scale == 90);
    CHECK(prefs.Read(L"SearchHost.exe").directWrite.style.weight == 500);
    return true;
}

bool TestSettingBoundaries() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"  Arial  , Segoe UI";
    for (const auto& [requested, expected] : {std::pair{-1, 100},
                                              {0, 100},
                                              {74, 75},
                                              {75, 75},
                                              {76, 76},
                                              {199, 199},
                                              {200, 200},
                                              {201, 200}}) {
        prefs.numbers[L"General.TextSize"] = requested;
        const auto config = prefs.Read(L"explorer.exe");
        CHECK(config.directWrite.style.family == L"Arial" && config.gdi.style.family == L"Arial");
        CHECK(config.directWrite.style.scale == expected && config.gdi.style.scale == expected);
    }
    prefs.numbers[L"General.TextSize"] = 111;
    for (const auto& [requested, expected] :
         {std::pair{-1, 111}, {0, 111}, {74, 75}, {75, 75}, {200, 200}, {201, 200}}) {
        prefs.numbers[L"ExplorerClassic.TextSize"] = requested;
        const auto config = prefs.Read(L"explorer.exe");
        CHECK(config.gdi.style.scale == expected && config.directWrite.style.scale == 111);
    }
    prefs.numbers[L"General.FontWeight"] = 500;
    for (const auto& [requested, expected] : {std::pair{-1, 500},
                                              {0, 0},
                                              {99, 100},
                                              {100, 100},
                                              {101, 101},
                                              {899, 899},
                                              {900, 900},
                                              {901, 900}}) {
        prefs.numbers[L"ExplorerModern.FontWeight"] = requested;
        const auto config = prefs.Read(L"explorer.exe");
        CHECK(config.directWrite.style.weight == expected && config.gdi.style.weight == 500);
    }
    prefs.families[L"General.FontFamily"].clear();
    CHECK(prefs.Read(L"explorer.exe").IsDisabled());
    return true;
}

bool TestFontSelection() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 500;
    prefs.numbers[L"General.TextSize"] = 125;
    auto rt = BuildRuntime(prefs.Read(L"SystemSettings.exe"), true);
    CHECK(rt->gdiValid && rt->dwValid);
    CHECK(ChooseGdiWeight(599, *rt) == 500);
    CHECK(ChooseGdiWeight(600, *rt) == 600);
    CHECK(ChooseGdiWeight(700, *rt) == 700);
    CHECK(SelectDWriteReplacement(L"Segoe UI", *rt).scale == 1.25f);
    CHECK(SelectDWriteReplacement(L"Arial", *rt).scale == 1.0f);
    CHECK(!SelectDWriteReplacement(L"Segoe UI, Segoe UI Emoji", *rt).font);
    CHECK(!SelectDWriteReplacement(L"Consolas", *rt).font);
    CHECK(!SelectDWriteReplacement(L"Unlisted Family", *rt).font);

    LOGFONTW request{};
    request.lfHeight = -16;
    request.lfWeight = FW_NORMAL;
    request.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(request.lfFaceName, L"Segoe UI");
    auto fixed = request;
    fixed.lfPitchAndFamily = FIXED_PITCH;
    CHECK(!ApplyToLogFontW(*rt, &fixed));
    CHECK(ApplyToLogFontW(*rt, &request, GdiFontUse::dialog));
    CHECK(request.lfHeight == -20 && request.lfWeight == 500);
    CHECK(!_wcsicmp(request.lfFaceName, L"Arial"));
    ApplyToLogFontW(*rt, &request, GdiFontUse::draw);
    CHECK(request.lfHeight == -20);

    prefs.numbers[L"General.ForceBaseWeight"] = 1;
    rt = BuildRuntime(prefs.Read(L"SystemSettings.exe"), true);
    CHECK(ChooseGdiWeight(700, *rt) == 500);
    prefs.families[L"ExplorerModern.FontFamily"] = L"Missing Test Family 9832";
    rt = BuildRuntime(prefs.Read(L"explorer.exe"), true);
    CHECK(!rt->dwValid && rt->gdiValid);
    CHECK(rt->missingDwFamilies.size() == 1 && rt->missingGdiFamilies.empty());
    return true;
}

bool TestClassicText() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"ExplorerClassic.TextSize"] = 125;
    auto rt = BuildRuntime(prefs.Read(L"explorer.exe"), true);
    CHECK(rt->gdiValid);
    PublishRuntime(rt);
    sizing::g_origCreateFontIndirectW = CreateFontIndirectW;
    sizing::g_origGetObjectW = GetObjectW;
    sizing::g_origDeleteObject = DeleteObject;

    LOGFONTW original{}, actual{}, reported{};
    original.lfHeight = -16;
    original.lfCharSet = DEFAULT_CHARSET;
    original.lfWeight = FW_NORMAL;
    wcscpy_s(original.lfFaceName, L"Segoe UI");
    HFONT font = sizing::CreateFontIndirectW_Hook(&original);
    CHECK(font && GetObjectW(font, sizeof(actual), &actual) == sizeof(actual));
    CHECK(actual.lfHeight == -20);
    CHECK(sizing::GetObjectW_Hook(font, sizeof(reported), &reported) == sizeof(reported));
    CHECK(reported.lfHeight == -16);
    HFONT derived = sizing::CreateFontIndirectW_Hook(&reported);
    CHECK(derived && GetObjectW(derived, sizeof(actual), &actual) == sizeof(actual));
    CHECK(actual.lfHeight == -20 && sizing::DeleteObject_Hook(derived));

    HDC dc = CreateCompatibleDC(nullptr);
    CHECK(dc);
    HGDIOBJ old = SelectObject(dc, font);
    CHECK(old && old != HGDI_ERROR);
    for (auto text : {L"Documents", L"File 01", L"Folder (2)"}) {
        {
            classic::FontScope scope(dc, text, static_cast<UINT>(wcslen(text)));
            CHECK(scope.IsActive());
            wchar_t face[LF_FACESIZE]{};
            CHECK(GetTextFaceW(dc, LF_FACESIZE, face) && !_wcsicmp(face, L"Arial"));
        }
        CHECK(GetCurrentObject(dc, OBJ_FONT) == font);
    }
    CHECK(!classic::FontScope(dc, L"AB", 2, true).IsActive());
    CHECK(!classic::FontScope(dc, L"\uE700", 1).IsActive());
    CHECK(!classic::FontScope(dc, L"\U0001F600", 2).IsActive());
    CHECK(!classic::FontScope(dc, L"\u0378", 1).IsActive());
    CHECK(!classic::FontScope(dc, L"文件", 2).IsActive());
    CHECK(classic::policy::IsProtectedFace(L"Segoe Fluent Icons"));
    CHECK(classic::policy::IsProtectedFace(L"Segoe UI Emoji"));
    CHECK(GetCurrentObject(dc, OBJ_FONT) == font);
    SelectObject(dc, old);
    DeleteDC(dc);
    CHECK(sizing::DeleteObject_Hook(font) && sizing::g_originalSizes.empty());
    PublishRuntime(nullptr);
    return true;
}

// Exercise a real control without loading the module into a shell process.
bool TestControlUpdates() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"Arial";
    HWND label = CreateWindowExW(0, L"STATIC", L"Documents 01", WS_POPUP | SS_LEFT, 0, 0,
                                 320, 60, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    CHECK(label);
    HDC dc = GetDC(label);
    CHECK(dc);
    classic::g_origGetTextExtentPoint32W = GetTextExtentPoint32W;
    sizing::g_origCreateFontIndirectW = CreateFontIndirectW;
    sizing::g_origGetObjectW = GetObjectW;
    sizing::g_origDeleteObject = DeleteObject;
    LOGFONTW request{};
    request.lfHeight = -20;
    request.lfWeight = FW_NORMAL;
    request.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(request.lfFaceName, L"Segoe UI");
    wchar_t text[32]{};
    const int length = GetWindowTextW(label, text, 32);
    CHECK(length > 0);

    SIZE baseline{};
    for (int scale : {0, 110, 125, 0}) {
        prefs.numbers[L"ExplorerClassic.Enabled"] = scale != 0;
        prefs.numbers[L"ExplorerClassic.TextSize"] = scale;
        PublishRuntime(BuildRuntime(prefs.Read(L"explorer.exe"), true));
        HFONT font = sizing::CreateFontIndirectW_Hook(&request);
        CHECK(font);
        SendMessageW(label, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
        CHECK(reinterpret_cast<HFONT>(SendMessageW(label, WM_GETFONT, 0, 0)) == font);
        auto old = SelectObject(dc, font);
        CHECK(old && old != HGDI_ERROR);
        LOGFONTW actual{};
        CHECK(GetObjectW(font, sizeof(actual), &actual) == sizeof(actual));
        CHECK(actual.lfHeight == (scale ? -20 * scale / 100 : -20));
        SIZE size{};
        CHECK(classic::GetTextExtentPoint32W_Hook(dc, text, length, &size));
        CHECK(GetCurrentObject(dc, OBJ_FONT) == font);
        if (!baseline.cy) {
            CHECK(size.cx > 0 && size.cy > 0);
            baseline = size;
        } else if (!scale) {
            CHECK(size.cx == baseline.cx && size.cy == baseline.cy);
        }
        CHECK(sizing::GetObjectW_Hook(font, sizeof(request), &request) == sizeof(request));
        CHECK(request.lfHeight == -20);
        SelectObject(dc, old);
        SendMessageW(label, WM_SETFONT, 0, FALSE);
        CHECK(sizing::DeleteObject_Hook(font) && sizing::g_originalSizes.empty());
    }
    PublishRuntime(nullptr);
    ReleaseDC(label, dc);
    CHECK(DestroyWindow(label));
    return true;
}

bool TestModernText() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 500;
    g_origCreateTextFormat = [](IDWriteFactory* f, PCWSTR family, IDWriteFontCollection* collection,
                                DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
                                DWRITE_FONT_STRETCH stretch, FLOAT size, PCWSTR locale,
                                IDWriteTextFormat** out) -> HRESULT {
        return f->CreateTextFormat(family, collection, weight, style, stretch, size, locale, out);
    };
    for (auto process : {L"explorer.exe", L"SystemSettings.exe"}) {
        auto rt = BuildRuntime(prefs.Read(process), true);
        CHECK(rt->dwValid && !SelectDWriteReplacement(L"Segoe Fluent Icons", *rt).font);
        PublishRuntime(rt);
        for (auto w : {DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_WEIGHT_BOLD}) {
            ComPtr<IDWriteTextFormat> format;
            CHECK(SUCCEEDED(CreateTextFormat_Hook(
                g_dwFactory, L"Segoe UI", nullptr, w, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 14, L"en-US", format.GetAddressOf())));
            wchar_t face[LF_FACESIZE]{};
            CHECK(SUCCEEDED(format->GetFontFamilyName(face, LF_FACESIZE)));
            CHECK(!_wcsicmp(face, L"Arial") && format->GetFontSize() == 14);
            CHECK(format->GetFontWeight() == (w == DWRITE_FONT_WEIGHT_NORMAL ? 500 : 700));
            ComPtr<IDWriteTextLayout> layout;
            CHECK(SUCCEEDED(g_dwFactory->CreateTextLayout(L"Settings", 8, format.Get(), 240, 60,
                                                          layout.GetAddressOf())));
            DWRITE_TEXT_METRICS metrics{};
            CHECK(SUCCEEDED(layout->GetMetrics(&metrics)) && metrics.width > 0 &&
                  metrics.width <= 240);
        }
    }
    PublishRuntime(nullptr);
    return true;
}

int main() {
    if (!CreateDWriteFactory()) {
        return 1;
    }
    const bool ok = TestAreas() && TestSettingBoundaries() && TestFontSelection() &&
                    TestClassicText() && TestControlUpdates() && TestModernText();
    PublishRuntime(nullptr);
    g_dwFactory->Release();
    g_dwFactory = nullptr;
    FreeLibrary(g_dwModule);
    if (ok) {
        std::puts(
            "PASS defaults, bounds, area overrides, font selection, control updates, GDI, DirectWrite and glyph "
            "protection");
    }
    return ok ? 0 : 1;
}
