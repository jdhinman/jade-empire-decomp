// Function: je_render_00596850
// Address:  0x00596850 (504 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:03:37.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596850
/*
 * Notes:
 * Loads D3D9 rendering configuration parameters from JadeEmpire.ini into the CRenderSettings structure and selects the resolution-dependent UI/font scale factor (CRenderSettings::LoadFromIni, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` (CRenderSettings*) in ECX with 0 stack arguments (`ret`).
 * 
 * Key Struct Offsets (CRenderSettings):
 * - +0x00: uint32_t m_nD3DAdapter ("Render"/"D3DAdapter", default 0)
 * - +0x04: uint32_t m_nScreenWidth ("Render"/"ScrW", default 640)
 * - +0x08: uint32_t m_nScreenHeight ("Render"/"ScrH", default 480)
 * - +0x0c: uint32_t m_nDisplayFormat ("Render"/"DispFmt", default 1)
 * - +0x10: uint32_t m_nRefreshRate ("Render"/"RefreshRate", default 60)
 * - +0x14..+0x18: bool flags m_bWindowed, m_bShowFPS ("Debug"/"ShowFPS"), m_bSkinSW, m_bSoftShadows (default 1), m_bWidescreen
 * - +0x1c: uint32_t m_nFSAA ("Render"/"FSAA", default 0)
 * - +0x20..+0x23: bool flags m_bBloomLighting, m_bFrameBufferFx, m_bFocusTrails (all default 1), m_bAllowAtiFSAA (default 0)
 * 
 * Algorithm & Side Effects:
 * - Calls ReadIniInt (0x00597fd0) for all 15 settings, converting boolean fields via `!= 0`.
 * - Sets global float g_fGuiFontScale (0x0075f2c4) based on resolution: 0.89f for height <= 480, 0.85f for height <= 600, 0.75f for height <= 800 (overridden to 0.7f when width == 1152), and 0.7f for height > 800.
 */

#include "je_common.h"

extern int __cdecl ReadIniInt(const char* szSection, const char* szKey, int nDefault, int nParam3, int nParam4);
extern float g_fGuiFontScale;

class CRenderSettings {
public:
    uint32_t m_nD3DAdapter;
    uint32_t m_nScreenWidth;
    uint32_t m_nScreenHeight;
    uint32_t m_nDisplayFormat;
    uint32_t m_nRefreshRate;
    bool m_bWindowed;
    bool m_bShowFPS;
    bool m_bSkinSW;
    bool m_bSoftShadows;
    bool m_bWidescreen;
    uint32_t m_nFSAA;
    bool m_bBloomLighting;
    bool m_bFrameBufferFx;
    bool m_bFocusTrails;
    bool m_bAllowAtiFSAA;

    void LoadFromIni();
};

void CRenderSettings::LoadFromIni() {
    m_nD3DAdapter = ReadIniInt("Render", "D3DAdapter", 0, 0, 0);
    m_nScreenWidth = ReadIniInt("Render", "ScrW", 640, 0, 0);
    m_nScreenHeight = ReadIniInt("Render", "ScrH", 480, 0, 0);
    m_nDisplayFormat = ReadIniInt("Render", "DispFmt", 1, 0, 0);
    m_nRefreshRate = ReadIniInt("Render", "RefreshRate", 60, 0, 0);
    m_bWindowed = ReadIniInt("Render", "Windowed", 0, 0, 0) != 0;
    m_bShowFPS = ReadIniInt("Debug", "ShowFPS", 0, 0, 0) != 0;
    m_bSkinSW = ReadIniInt("Render", "SkinSW", 0, 0, 0) != 0;
    m_bSoftShadows = ReadIniInt("Render", "SoftShadows", 1, 0, 0) != 0;
    m_bWidescreen = ReadIniInt("Render", "Widescreen", 0, 0, 0) != 0;
    m_nFSAA = ReadIniInt("Render", "FSAA", 0, 0, 0);
    m_bBloomLighting = ReadIniInt("Render", "BloomLighting", 1, 0, 0) != 0;
    m_bFrameBufferFx = ReadIniInt("Render", "FrameBufferFx", 1, 0, 0) != 0;
    m_bFocusTrails = ReadIniInt("Render", "FocusTrails", 1, 0, 0) != 0;
    m_bAllowAtiFSAA = ReadIniInt("Render", "AllowAtiFSAA", 0, 0, 0) != 0;

    if (m_nScreenHeight <= 480) {
        g_fGuiFontScale = 0.89f;
    } else if (m_nScreenHeight <= 600) {
        g_fGuiFontScale = 0.85f;
    } else if (m_nScreenHeight <= 800) {
        if (m_nScreenWidth == 1152) {
            g_fGuiFontScale = 0.7f;
        } else {
            g_fGuiFontScale = 0.75f;
        }
    } else {
        g_fGuiFontScale = 0.7f;
    }
}
