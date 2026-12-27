// Compile with WH_EDITING. These checks run in a standalone process.
#ifndef WH_EDITING
#error Tests require Windhawk editor stubs
#endif
#include "../shell-font-manager.wh.cpp"
#include <cstdio>

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #test); return false; \
} } while (false)

namespace classic = explorer_gdi;
namespace sizing = explorer_gdi::sizing;

struct Preferences {
    std::unordered_map<std::wstring, int> numbers = {
        {L"General.FontWeight", 0}, {L"General.TextSize", 100},
        {L"General.ForceBaseWeight", 0}, {L"Rendering.RefreshWindows", 1}
    };
    std::unordered_map<std::wstring, std::wstring> families;

    Preferences() {
        for (std::wstring key : {L"ExplorerClassic", L"ExplorerModern", L"StartMenu",
                                 L"SettingsApp", L"OtherShell"}) {
            numbers[key + L".Enabled"] = 1;
            numbers[key + L".FontWeight"] = -1;
            numbers[key + L".TextSize"] = 0;
        }
    }

    Settings read(PCWSTR process) {
        return ReadShellSettings(process, [&](PCWSTR k) { return numbers.at(k); },
                                [&](PCWSTR k) { return families[k]; });
    }
};

bool testAreas() {
    CHECK(IsSupportedShellProcess(L"Explorer.exe"));
    CHECK(IsSupportedShellProcess(L"SystemSettings.exe"));
    CHECK(!IsSupportedShellProcess(L"dwm.exe"));
    CHECK(!IsSupportedShellProcess(L"other.exe"));

    Preferences prefs;
    CHECK(prefs.read(L"explorer.exe").disableMod);
    CHECK(prefs.read(L"SystemSettings.exe").disableMod);
    prefs.families[L"ExplorerClassic.FontFamily"] = L"Segoe UI";
    auto config = prefs.read(L"explorer.exe");
    CHECK(!config.disableGdi && config.disableDirectWrite && !config.disableMod);
    auto classicOnly = BuildRuntime(config, true);
    CHECK(classicOnly->gdiValid && !classicOnly->dwValid);
    CHECK(prefs.read(L"StartMenuExperienceHost.exe").disableMod);

    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 500;
    prefs.numbers[L"General.TextSize"] = 105;
    prefs.numbers[L"ExplorerClassic.TextSize"] = 120;
    prefs.numbers[L"ExplorerClassic.FontWeight"] = 700;
    config = prefs.read(L"explorer.exe");
    CHECK(config.classicScale == 120 && config.fontScale == 105);
    CHECK(config.classicWeight == 700 && config.fontWeight == 500);
    auto split = BuildRuntime(config, true);
    CHECK(split->defaultFont.dwFamily == L"Arial");
    CHECK(GdiFaceForWeight(split->defaultFont, FW_NORMAL) == L"Segoe UI");
    prefs.families[L"ExplorerClassic.FontFamily"] = L"Missing Test Family 9832";
    auto missing = BuildRuntime(prefs.read(L"explorer.exe"), true);
    CHECK(!missing->gdiValid && missing->dwValid);

    prefs.numbers[L"ExplorerClassic.Enabled"] = 0;
    config = prefs.read(L"explorer.exe");
    CHECK(config.disableGdi && !config.disableDirectWrite);
    prefs.numbers[L"ExplorerModern.Enabled"] = 0;
    CHECK(prefs.read(L"explorer.exe").disableMod);
    prefs.numbers[L"StartMenu.Enabled"] = 0;
    prefs.numbers[L"OtherShell.TextSize"] = 90;
    prefs.numbers[L"SettingsApp.FontWeight"] = 0;
    CHECK(prefs.read(L"StartMenuExperienceHost.exe").disableMod);
    CHECK(prefs.read(L"SystemSettings.exe").fontScale == 105);
    CHECK(prefs.read(L"SystemSettings.exe").fontWeight == 0);
    CHECK(prefs.read(L"ShellHost.exe").fontScale == 90);
    CHECK(prefs.read(L"SearchHost.exe").fontWeight == 500);
    return true;
}

bool testClassicText() {
    Preferences prefs;
    prefs.families[L"General.FontFamily"] = L"Arial";
    prefs.numbers[L"ExplorerClassic.TextSize"] = 125;
    auto rt = BuildRuntime(prefs.read(L"explorer.exe"), true);
    CHECK(rt->gdiValid);
    PublishRuntime(rt);
    sizing::createIndirectOriginal = CreateFontIndirectW;
    sizing::getObjectOriginal = GetObjectW;
    sizing::deleteObjectOriginal = DeleteObject;

    LOGFONTW original{}, actual{}, reported{};
    original.lfHeight = -16;
    original.lfCharSet = DEFAULT_CHARSET;
    original.lfWeight = FW_NORMAL;
    wcscpy_s(original.lfFaceName, L"Segoe UI");
    HFONT font = sizing::createIndirectHook(&original);
    CHECK(font && GetObjectW(font, sizeof(actual), &actual) == sizeof(actual));
    CHECK(actual.lfHeight == -20);
    CHECK(sizing::getObjectHook(font, sizeof(reported), &reported) == sizeof(reported));
    CHECK(reported.lfHeight == -16);
    HFONT derived = sizing::createIndirectHook(&reported);
    CHECK(derived && GetObjectW(derived, sizeof(actual), &actual) == sizeof(actual));
    CHECK(actual.lfHeight == -20 && sizing::deleteObjectHook(derived));

    HDC dc = CreateCompatibleDC(nullptr);
    CHECK(dc);
    HGDIOBJ old = SelectObject(dc, font);
    CHECK(old && old != HGDI_ERROR);
    for (auto text : {L"Documents", L"File 01", L"Folder (2)"}) {
        {
            classic::FontScope scope(dc, text, static_cast<UINT>(wcslen(text)));
            CHECK(scope.active());
            wchar_t face[LF_FACESIZE]{};
            CHECK(GetTextFaceW(dc, LF_FACESIZE, face) && !_wcsicmp(face, L"Arial"));
        }
        CHECK(GetCurrentObject(dc, OBJ_FONT) == font);
    }
    CHECK(!classic::FontScope(dc, L"AB", 2, true).active());
    CHECK(!classic::FontScope(dc, L"\uE700", 1).active());
    CHECK(!classic::FontScope(dc, L"\U0001F600", 2).active());
    CHECK(!classic::FontScope(dc, L"\u0378", 1).active());
    CHECK(!classic::FontScope(dc, L"文件", 2).active());
    CHECK(classic::policy::protectedFace(L"Segoe Fluent Icons"));
    CHECK(classic::policy::protectedFace(L"Segoe UI Emoji"));
    CHECK(GetCurrentObject(dc, OBJ_FONT) == font);
    SelectObject(dc, old);
    DeleteDC(dc);
    CHECK(sizing::deleteObjectHook(font) && sizing::scaled.empty());
    PublishRuntime(nullptr);
    return true;
}

bool testModernText() {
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
        auto rt = BuildRuntime(prefs.read(process), true);
        CHECK(rt->dwValid && !SelectDWriteReplacement(L"Segoe Fluent Icons", *rt).font);
        PublishRuntime(rt);
        for (auto w : {DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_WEIGHT_BOLD}) {
            ComPtr<IDWriteTextFormat> format;
            CHECK(SUCCEEDED(CreateTextFormat_Hook(g_dwFactory, L"Segoe UI", nullptr, w,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14, L"en-US",
                format.GetAddressOf())));
            wchar_t face[LF_FACESIZE]{};
            CHECK(SUCCEEDED(format->GetFontFamilyName(face, LF_FACESIZE)));
            CHECK(!_wcsicmp(face, L"Arial") && format->GetFontSize() == 14);
            CHECK(format->GetFontWeight() == (w == DWRITE_FONT_WEIGHT_NORMAL ? 500 : 700));
            ComPtr<IDWriteTextLayout> layout;
            CHECK(SUCCEEDED(g_dwFactory->CreateTextLayout(L"Settings", 8, format.Get(),
                                                          240, 60, layout.GetAddressOf())));
            DWRITE_TEXT_METRICS metrics{};
            CHECK(SUCCEEDED(layout->GetMetrics(&metrics)) && metrics.width > 0 && metrics.width <= 240);
        }
    }
    PublishRuntime(nullptr);
    return true;
}

int main() {
    if (!CreateDWriteFactory()) return 1;
    const bool ok = testAreas() && testClassicText() && testModernText();
    PublishRuntime(nullptr);
    g_dwFactory->Release();
    g_dwFactory = nullptr;
    FreeLibrary(g_dwModule);
    if (ok) std::puts("PASS defaults, area overrides, GDI, DirectWrite and glyph protection");
    return ok ? 0 : 1;
}
