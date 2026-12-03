// Function: je_render_00596a50
// Address:  0x00596a50 (528 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:35.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596a50
/*
 * Notes:
 * Purpose: Applies and persists D3D9 renderer display settings from Aurora_Renderer_D3D9.cpp. First writes 15 settings to the INI file via the 4-argument __cdecl helper je_render_00597ef0(section, key, value, 0), then computes a global UI/font scale float from the active resolution, releases the cursor clip via Win32 ClipCursor(NULL), calls two zero-argument __thiscall methods on a global input/cursor singleton (je_crt_0051c370 and je_crt_0051c2e0), and finally re-clamps the cursor to the viewport rectangle (0, 0, width, height) with ClipCursor(&rect).
 * 
 * Struct Layout (RendererConfig, ECX = this):
 * - +0x00..+0x10: five uint32_t fields (adapter index at +0x00, width at +0x04, height at +0x08, refresh rate at +0x0C, antialiasing at +0x10).
 * - +0x14..+0x18: five uint8_t boolean flags (normalized with != 0 before passing as int).
 * - +0x19..+0x1B: 3 bytes natural alignment padding.
 * - +0x1C: uint32_t field (texture/quality setting).
 * - +0x20..+0x23: four uint8_t boolean flags (normalized with != 0).
 * 
 * ABI & Codegen Rationale: Non-static __thiscall method with 0 stack arguments and a 0x10-byte local frame for RECT. Using uint8_t fields with explicit != 0 causes MSVC .NET 2003 (/O2) to emit xor/cmp/setne rather than movzx (emitted for C++ bool). MSVC batches the __cdecl stack cleanups into three add esp, 0x40 blocks (4 calls each) plus one add esp, 0x30 (final 3 calls). Unsigned height checks (ja) select 0.89f (<=480), 0.85f (<=600), 0.75f (<=800 && width != 1152), or 0.7f otherwise, with MSVC hoisting the 0.75f store between cmp [esi+4], 0x480 and jne. Writing rect.top = 0 before rect.left = 0 reproduces the [esp+0x10] then [esp+0x0C] store scheduling, while __declspec(dllimport) ClipCursor caches its IAT slot in EDI.
 * 
 * Edge Cases & Modding Notes: Any resolution taller than 800px (or 1152x<=800) falls through to the 0.7f UI scale; ultrawide or high-DPI mods can adjust these thresholds and float literals. Multi-monitor or borderless-window mods should note that ClipCursor(&rect) unconditionally confines the mouse cursor to [0, width] x [0, height] in screen coordinates.
 */

#include "je_common.h"
#include <windows.h>

extern "C" void WriteIniInt(const char* section, const char* key, int value, int unused);
extern float g_fFontScale;

struct InputHelper {
    void MethodA();
    void MethodB();
};
extern InputHelper g_inputHelper;

struct RendererConfig {
    uint32_t m_nAdapter;
    uint32_t m_nWidth;
    uint32_t m_nHeight;
    uint32_t m_nRefreshRate;
    uint32_t m_nAntiAliasing;
    uint8_t m_bFullscreen;
    uint8_t m_bVSync;
    uint8_t m_bShadows;
    uint8_t m_bSoftShadows;
    uint8_t m_bFrameBufferEffects;
    uint32_t m_nTextureQuality;
    uint8_t m_bEnvironmentMapping;
    uint8_t m_bHardwareMouse;
    uint8_t m_bDisableIntroMovies;
    uint8_t m_bWidescreen;

    void sub_00596a50();
};

void RendererConfig::sub_00596a50() {
    WriteIniInt("Graphics", "Adapter", m_nAdapter, 0);
    WriteIniInt("Graphics", "Width", m_nWidth, 0);
    WriteIniInt("Graphics", "Height", m_nHeight, 0);
    WriteIniInt("Graphics", "RefreshRate", m_nRefreshRate, 0);
    WriteIniInt("Graphics", "AntiAliasing", m_nAntiAliasing, 0);
    WriteIniInt("Graphics", "Fullscreen", m_bFullscreen != 0, 0);
    WriteIniInt("Graphics", "VSync", m_bVSync != 0, 0);
    WriteIniInt("Graphics", "Shadows", m_bShadows != 0, 0);
    WriteIniInt("Graphics", "SoftShadows", m_bSoftShadows != 0, 0);
    WriteIniInt("Graphics", "FrameBufferEffects", m_bFrameBufferEffects != 0, 0);
    WriteIniInt("Graphics", "TextureQuality", m_nTextureQuality, 0);
    WriteIniInt("Graphics", "EnvironmentMapping", m_bEnvironmentMapping != 0, 0);
    WriteIniInt("Graphics", "HardwareMouse", m_bHardwareMouse != 0, 0);
    WriteIniInt("Graphics", "DisableIntroMovies", m_bDisableIntroMovies != 0, 0);
    WriteIniInt("Graphics", "Widescreen", m_bWidescreen != 0, 0);

    if (m_nHeight <= 480) {
        g_fFontScale = 0.89f;
    } else if (m_nHeight <= 600) {
        g_fFontScale = 0.85f;
    } else if (m_nHeight <= 800 && m_nWidth != 1152) {
        g_fFontScale = 0.75f;
    } else {
        g_fFontScale = 0.7f;
    }

    ClipCursor(0);
    g_inputHelper.MethodA();
    g_inputHelper.MethodB();

    RECT rect;
    rect.top = 0;
    rect.left = 0;
    rect.right = m_nWidth;
    rect.bottom = m_nHeight;
    ClipCursor(&rect);
}
