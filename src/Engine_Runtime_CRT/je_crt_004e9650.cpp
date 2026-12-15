// Function: je_crt_004e9650
// Address:  0x004e9650 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:57:52.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9650
/*
 * Notes:
 * Role & Subsystem:
 * `CCreature::SetHudMetric` (`Engine_Runtime_CRT.cpp`) updates an integer HUD-tracked state value on a creature instance and flags GUI panel `0x27` (39) as needing a visual refresh if that panel is currently instantiated.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CCreature`:
 *   - `+0x948`: `m_nHudMetric` (`int`), updated directly from the argument.
 * - `nValue` (`[esp+0x4]`, `int`): new integer value to store (callee-cleaned `ret 0x4`).
 * - Global `g_pAppManager`:
 *   - `+0xB4`: `m_pGuiManager` (`CGuiManager*`), owns the active GUI panel table.
 * - `CGuiPanel`:
 *   - `+0x1938`: `m_bDirty` (`int` flag), set to `1` to schedule panel refresh.
 * 
 * Algorithm & Side Effects:
 * Writes `nValue` to `this->m_nHudMetric` at `+0x948`. Then queries `g_pAppManager->m_pGuiManager->GetPanel(0x27)` to check whether panel `0x27` exists. If non-null, performs a second lookup of `GetPanel(0x27)` and sets `m_bDirty = 1` at `+0x1938`.
 * 
 * Edge Cases & Codegen Notes:
 * Assumes `g_pAppManager` and `m_pGuiManager` are non-null when called, while tolerating a `NULL` return from `GetPanel(0x27)` (panel not loaded). Because `GetPanel` is not cached in a local variable, MSVC 7.1 `/O2 /Oy` emits two calls to `GetPanel(0x27)` (loading `g_pAppManager` into `ECX` for the first call and `EDX` for the second), matching all 14 instructions with zero stack frame overhead.
 */

#include "je_common.h"

struct CGuiPanel {
    uint8_t m_pad00[0x1938];
    int m_bDirty;
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
};

struct CAppManager {
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CCreature {
    uint8_t m_pad00[0x948];
    int m_nHudMetric;

    void SetHudMetric(int nValue);
};

void CCreature::SetHudMetric(int nValue) {
    m_nHudMetric = nValue;
    if (g_pAppManager->m_pGuiManager->GetPanel(0x27)) {
        g_pAppManager->m_pGuiManager->GetPanel(0x27)->m_bDirty = 1;
    }
}
