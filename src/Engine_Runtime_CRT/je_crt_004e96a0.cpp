// Function: je_crt_004e96a0
// Address:  0x004e96a0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:58:02.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e96a0
/*
 * Notes:
 * CPlayerState::SetActiveStyleId (VA 0x004E96A0, 65 bytes) is a __thiscall gameplay state setter in Engine_Runtime_CRT.cpp that updates a 32-bit state field on the object and notifies HUD panel 0x27 (39) to refresh if that panel is currently instantiated.
 * 
 * Struct layout and parameters: `this` (ECX) stores `int m_nActiveStyleId` at offset +0x94C. Parameter `int nStyleId` is passed at `[esp+0x04]` and cleaned via `ret 0x4`. Globally, `g_pAppManager` (0x0076C924) holds `CGuiManager* m_pGuiManager` at +0xB4, and the returned `CGuiHudPanel*` holds `int m_bNeedsRefresh` at +0x1938.
 * 
 * Algorithm and side effects: Writes `nStyleId` to `this+0x94C`. Queries `g_pAppManager->m_pGuiManager->GetPanel(0x27)` (0x0055D9F0); if non-null, calls `GetPanel(0x27)` a second time and writes `1` to `m_bNeedsRefresh` (+0x1938). If panel 0x27 is absent, returns cleanly without touching HUD state.
 * 
 * Edge cases and compiler codegen: Assumes `g_pAppManager` and `m_pGuiManager` are valid when called. Under MSVC .NET 2003 (/O2 /Oy), no callee-saved registers or stack frame are needed because `this` is consumed immediately before the first `GetPanel(0x27)` call; the duplicate `GetPanel(0x27)` expression produces the second `mov edx, ds:<addr>; mov ecx, [edx+0xB4]; push 0x27; call` sequence, matching all 14 instructions with zero stack delta.
 */

#include "je_common.h"

struct CGuiHudPanel {
    unsigned char m_pad00[0x1938];
    int m_bNeedsRefresh;
};

class CGuiManager {
public:
    CGuiHudPanel* GetPanel(int nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CPlayerState {
public:
    unsigned char m_pad00[0x94C];
    int m_nActiveStyleId;

    void SetActiveStyleId(int nStyleId);
};

void CPlayerState::SetActiveStyleId(int nStyleId)
{
    m_nActiveStyleId = nStyleId;
    if (g_pAppManager->m_pGuiManager->GetPanel(0x27) != 0) {
        g_pAppManager->m_pGuiManager->GetPanel(0x27)->m_bNeedsRefresh = 1;
    }
}
