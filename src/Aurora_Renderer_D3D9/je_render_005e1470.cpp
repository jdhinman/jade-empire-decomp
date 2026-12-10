// Function: je_render_005e1470
// Address:  0x005e1470 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:00:24.918Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1470
/*
 * Notes:
 * CAurSceneFogController::ResetPassesAndApplyFog resets per-pass renderer state across three sequential render passes in the Aurora D3D9 renderer and re-applies scene fog parameters when either fog flag is active.
 * 
 * Algorithm: sets the global render-pass index g_nRenderPassIndex to 0, 1, and 2 in turn, calling ClearPassState() after each assignment to reset stage-specific state. Next, it checks m_bFogEnabledA (offset +0x2BC) and m_bFogEnabledB (offset +0x2C0) on the scene controller; if either flag is non-zero, it passes the four fog parameter words stored at offsets +0x30C, +0x310, +0x314, and +0x318 to SetFogParameters via cdecl call.
 * 
 * Under MSVC 7.1 /O2, preserving this in esi across the three pass resets and pushing the four fog parameters right-to-left (m_nFogParam3..0) matches all 24 instructions with zero stack delta.
 */

extern int g_nRenderPassIndex;

extern "C" void ClearPassState();
extern "C" void SetFogParameters(int nParam0, int nParam1, int nParam2, int nParam3);

class CAurSceneFogController {
public:
    int m_nPad0[175];
    int m_bFogEnabledA;
    int m_bFogEnabledB;
    int m_nPad2C4[18];
    int m_nFogParam0;
    int m_nFogParam1;
    int m_nFogParam2;
    int m_nFogParam3;

    void ResetPassesAndApplyFog();
};

void CAurSceneFogController::ResetPassesAndApplyFog() {
    g_nRenderPassIndex = 0;
    ClearPassState();
    g_nRenderPassIndex = 1;
    ClearPassState();
    g_nRenderPassIndex = 2;
    ClearPassState();
    if (m_bFogEnabledA != 0 || m_bFogEnabledB != 0) {
        SetFogParameters(m_nFogParam0, m_nFogParam1, m_nFogParam2, m_nFogParam3);
    }
}
