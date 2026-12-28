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
    std::unordered_map<std::wstring, int> numbers = {{L"General.FontWeight", 500},
                                                     {L"General.BoldWeight", 700},
                                                     {L"General.TextSize", 100}};
    std::wstring family;

    Settings Read(PCWSTR process) const {
        return ReadShellSettings(
            process, [&](PCWSTR key) { return numbers.at(key); },
            [&](PCWSTR key) {
                return std::wstring_view(key) == L"General.FontFamily" ? family : L"";
            });
    }
};

bool TestGlobalSettings() {
    CHECK(IsSupportedShellProcess(L"Explorer.exe"));
    CHECK(!IsSupportedShellProcess(L"dwm.exe"));
    CHECK(!IsSupportedShellProcess(L"firefox.exe"));
    CHECK(!IsSupportedShellProcess(L"other.exe"));

    Preferences prefs;
    prefs.family = L"  ";
    CHECK(prefs.Read(L"explorer.exe").IsDisabled());
    CHECK(prefs.Read(L"SystemSettings.exe").IsDisabled());
    prefs.family = L"  Arial  , Segoe UI";
    prefs.numbers[L"General.FontWeight"] = 450;
    prefs.numbers[L"General.BoldWeight"] = 650;
    prefs.numbers[L"General.TextSize"] = 110;
    for (auto process : {L"Explorer.exe", L"StartMenuExperienceHost.exe", L"SearchHost.exe",
                         L"ShellExperienceHost.exe", L"ShellHost.exe", L"TextInputHost.exe",
                         L"SystemSettings.exe"}) {
        CHECK(IsSupportedShellProcess(process));
        const auto settings = prefs.Read(process);
        CHECK(!settings.IsDisabled() && settings.family == L"Arial");
        CHECK(settings.explorer == !_wcsicmp(process, L"explorer.exe"));
        CHECK(settings.scale == 110);
        CHECK(settings.ResolveWeight(0) == 450);
        CHECK(settings.ResolveWeight(599.5f) == 450);
        CHECK(settings.ResolveWeight(600) == 650);
        CHECK(settings.ResolveWeight(900) == 650);
    }
    return true;
}

bool TestSettingBoundaries() {
    Preferences prefs;
    prefs.family = L"Arial";
    for (const auto& [requested, expected] :
         {std::pair{-1, 100}, {0, 100}, {74, 75}, {75, 75}, {76, 76},
          {199, 199}, {200, 200}, {201, 200}}) {
        prefs.numbers[L"General.TextSize"] = requested;
        CHECK(prefs.Read(L"explorer.exe").scale == expected);
    }
    for (int requested : {-1, 0, 99, 100, 101, 899, 900, 901}) {
        prefs.numbers[L"General.FontWeight"] = requested;
        prefs.numbers[L"General.BoldWeight"] = requested;
        const auto settings = prefs.Read(L"explorer.exe");
        const int clamped = std::clamp(requested, 100, 900);
        CHECK(settings.weight == (requested > 0 ? clamped : 500));
        CHECK(settings.boldWeight == (requested > 0 ? clamped : 700));
    }
    return true;
}

bool TestFontSelection() {
    Preferences prefs;
    prefs.family = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 500;
    prefs.numbers[L"General.TextSize"] = 125;
    auto rt = BuildRuntime(prefs.Read(L"SystemSettings.exe"), true);
    CHECK(rt->gdiValid && rt->dwValid);
    CHECK(ChooseGdiWeight(599, *rt) == 500);
    CHECK(ChooseGdiWeight(600, *rt) == 700);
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
    request.lfQuality = CLEARTYPE_QUALITY;
    auto semibold = request;
    semibold.lfWeight = FW_SEMIBOLD;
    CHECK(ApplyToLogFontW(*rt, &semibold, GdiFontUse::dialog));
    CHECK(semibold.lfWeight == 700 && semibold.lfQuality == CLEARTYPE_QUALITY);
    auto fixed = request;
    fixed.lfPitchAndFamily = FIXED_PITCH;
    CHECK(!ApplyToLogFontW(*rt, &fixed));
    CHECK(ApplyToLogFontW(*rt, &request, GdiFontUse::dialog));
    CHECK(request.lfHeight == -20 && request.lfWeight == 500);
    CHECK(!_wcsicmp(request.lfFaceName, L"Arial"));
    ApplyToLogFontW(*rt, &request, GdiFontUse::draw);
    CHECK(request.lfHeight == -20);

    prefs.numbers[L"General.BoldWeight"] = 500;
    rt = BuildRuntime(prefs.Read(L"SystemSettings.exe"), true);
    CHECK(ChooseGdiWeight(700, *rt) == 500);
    prefs.family = L"Missing Test Family 9832";
    rt = BuildRuntime(prefs.Read(L"explorer.exe"), true);
    CHECK(!rt->dwValid && !rt->gdiValid);
    CHECK(rt->missingDwFamilies.size() == 1 && rt->missingGdiFamilies.size() == 1);
    return true;
}

bool TestClassicText() {
    Preferences prefs;
    prefs.family = L"Arial";
    prefs.numbers[L"General.TextSize"] = 125;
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
    prefs.family = L"Arial";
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
        prefs.numbers[L"General.TextSize"] = scale;
        PublishRuntime(scale ? BuildRuntime(prefs.Read(L"explorer.exe"), true) : nullptr);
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

bool TestVariableWeights() {
    Preferences prefs;
    prefs.family = L"Arial";
    prefs.numbers[L"General.FontWeight"] = 450;
    prefs.numbers[L"General.BoldWeight"] = 650;
    const auto rt = BuildRuntime(prefs.Read(L"explorer.exe"), true);
    const DWRITE_FONT_AXIS_VALUE axes[] = {
        {DWRITE_FONT_AXIS_TAG_WIDTH, 95.0f}, {DWRITE_FONT_AXIS_TAG_WEIGHT, 600.0f}};
    auto copy = MapExplicitWeight(axes, 2, rt->settings);
    CHECK(copy && copy[0].axisTag == axes[0].axisTag && copy[0].value == 95.0f);
    CHECK(copy[1].value == 650.0f && axes[1].value == 600.0f);
    CHECK(!MapExplicitWeight(nullptr, 0, rt->settings));
    CHECK(!MapExplicitWeight(axes, 1, rt->settings));
    CHECK(!MapExplicitWeight(copy.get(), 2, rt->settings));
    auto named = ChooseDWriteAxes(axes, 1, FW_SEMIBOLD, *rt);
    CHECK(named.size() == 2 && named[0].value == 95.0f);
    CHECK(named[1].axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT && named[1].value == 650.0f);
    auto regular = ChooseDWriteAxes(nullptr, 0, 0, *rt);
    CHECK(regular.size() == 1 && regular[0].value == 450.0f);
    return true;
}

bool TestAxisOverrides(IDWriteTextFormat* format, IDWriteTextLayout* layout) {
    ComPtr<IDWriteTextFormat3> format3;
    ComPtr<IDWriteTextLayout4> layout4;
    if (format->QueryInterface(IID_PPV_ARGS(&format3)) == E_NOINTERFACE ||
        layout->QueryInterface(IID_PPV_ARGS(&layout4)) == E_NOINTERFACE) {
        std::puts("SKIP DirectWrite font axis interfaces unavailable");
        return true;
    }
    CHECK(format3 && layout4);
    g_origFormatAxes = [](IDWriteTextFormat3* f, const DWRITE_FONT_AXIS_VALUE* axes,
                          UINT32 count) -> HRESULT {
        return f->SetFontAxisValues(axes, count);
    };
    g_origLayoutAxes = [](IDWriteTextLayout4* l, const DWRITE_FONT_AXIS_VALUE* axes,
                          UINT32 count, DWRITE_TEXT_RANGE range) -> HRESULT {
        return l->SetFontAxisValues(axes, count, range);
    };
    const DWRITE_FONT_AXIS_VALUE requested{DWRITE_FONT_AXIS_TAG_WEIGHT, 600.0f};
    DWRITE_FONT_AXIS_VALUE actual{};
    CHECK(SUCCEEDED(FormatAxes_Hook(format3.Get(), &requested, 1)));
    CHECK(SUCCEEDED(format3->GetFontAxisValues(&actual, 1)));
    CHECK(actual.axisTag == requested.axisTag && actual.value == 800.0f);
    CHECK(SUCCEEDED(FormatAxes_Hook(format3.Get(), nullptr, 0)));
    CHECK(format3->GetFontAxisValueCount() == 0);

    CHECK(SUCCEEDED(LayoutAxes_Hook(layout4.Get(), &requested, 1, {1, 3})));
    for (UINT32 i = 1; i <= 3; ++i) {
        CHECK(SUCCEEDED(layout4->GetFontAxisValues(i, &actual, 1, nullptr)));
        CHECK(actual.axisTag == requested.axisTag && actual.value == (i == 2 ? 600.0f : 800.0f));
    }
    return true;
}

bool TestMixedLayout() {
    Preferences prefs;
    prefs.family = L"Arial";
    prefs.numbers[L"General.BoldWeight"] = 800;
    auto rt = BuildRuntime(prefs.Read(L"SystemSettings.exe"), true);
    CHECK(rt->dwValid);
    PublishRuntime(rt);
    ComPtr<IDWriteTextFormat> format;
    CHECK(SUCCEEDED(g_dwFactory->CreateTextFormat(
        L"Arial", nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, 14, L"en-US", format.GetAddressOf())));
    ComPtr<IDWriteTextLayout> layout;
    CHECK(SUCCEEDED(g_dwFactory->CreateTextLayout(
        L"AB\uE700CD", 5, format.Get(), 240, 60, layout.GetAddressOf())));
    CHECK(SUCCEEDED(layout->SetFontFamilyName(L"Segoe Fluent Icons", {2, 1})));
    g_origSetFontWeight = [](IDWriteTextLayout* l, DWRITE_FONT_WEIGHT weight,
                             DWRITE_TEXT_RANGE range) -> HRESULT {
        return l->SetFontWeight(weight, range);
    };
    // A late weight request crosses two body runs and an icon, but not the outer letters.
    CHECK(SUCCEEDED(SetFontWeight_Hook(layout.Get(), DWRITE_FONT_WEIGHT_SEMI_BOLD, {1, 3})));
    constexpr int expected[] = {400, 800, 600, 800, 400};
    for (UINT32 i = 0; i < std::size(expected); ++i) {
        DWRITE_FONT_WEIGHT actual{};
        CHECK(SUCCEEDED(layout->GetFontWeight(i, &actual)));
        CHECK(static_cast<int>(actual) == expected[i]);
    }
    CHECK(TestAxisOverrides(format.Get(), layout.Get()));
    PublishRuntime(nullptr);
    return true;
}

bool TestModernText() {
    Preferences prefs;
    prefs.family = L"Arial";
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
    const bool ok = TestGlobalSettings() && TestSettingBoundaries() && TestFontSelection() &&
                    TestClassicText() && TestControlUpdates() && TestVariableWeights() &&
                    TestMixedLayout() && TestModernText();
    PublishRuntime(nullptr);
    g_dwFactory->Release();
    g_dwFactory = nullptr;
    FreeLibrary(g_dwModule);
    if (ok) {
        std::puts(
            "PASS global settings, bounds, font selection, GDI, control updates, variable axes, "
            "mixed layouts and DirectWrite");
    }
    return ok ? 0 : 1;
}
