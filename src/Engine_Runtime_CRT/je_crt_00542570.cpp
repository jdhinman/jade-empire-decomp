// Function: je_crt_00542570
// Address:  0x00542570 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:49:38.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542570
/*
 * Notes:
 * Subsystem & Role:
 * `CGameGuiPanel::OnActionCompleted` is a gameplay UI/panel completion callback in `Engine_Runtime_CRT.cpp`. When an action or dialog/modal interaction finishes, it clears the active player's pending interaction/animation state flag and propagates non-positive status results to the panel's status handler.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking `(int nEntryId, int nStatusCode)` (callee cleans 8 bytes via `ret 0x8`).
 * - Loads global `CExoAppManager* g_pExoAppManager` (`0x76c924`) and reads `CGameAppHost*` at offset `+0xA0`.
 * - Calls `CGameAppHost::GetActivePlayerObject()` (`0x424700`), which queries the active player object (`CPlayerObject*`).
 * - On the returned player object, calls `CPlayerObject::ClearStateFlag(int)` (`0x4b81f0`, which forwards to an embedded state component at `+0x678`).
 * - On `this`, calls `CGameGuiPanel::ApplyStatusResult(int nEntryId, int nStatusCode, int bCommit)` (`0x542050`), which handles negative sentinel status codes (`-1`, `-2`) and state updates.
 * 
 * Algorithm, Edge Cases & Codegen:
 * - If `GetActivePlayerObject()` returns a non-null pointer, attempts `ClearStateFlag(9)` first; only if that returns `0` does it fall back to `ClearStateFlag(8)`. Null player pointers are safely skipped.
 * - After player state cleanup, if `nStatusCode <= 0`, invokes `ApplyStatusResult(nEntryId, nStatusCode, 1)`. Positive status codes skip the fallback status application.
 * - MSVC 7.1 `/O2` saves `this` in `edi`, caches `pPlayer` in `esi`, hoists the global `g_pExoAppManager` load before saving callee-saved registers, and emits a direct `test eax, eax; jg` guard for `nStatusCode <= 0`.
 */

#include "je_common.h"

class CPlayerObject {
public:
    int ClearStateFlag(int nFlagId);
};

class CGameAppHost {
public:
    CPlayerObject* GetActivePlayerObject();
};

class CExoAppManager {
public:
    unsigned char m_pad00[0xA0];
    CGameAppHost* m_pGameAppHost;
};

extern CExoAppManager* g_pExoAppManager;

class CGameGuiPanel {
public:
    void ApplyStatusResult(int nEntryId, int nStatusCode, int bCommit);
    void OnActionCompleted(int nEntryId, int nStatusCode);
};

void CGameGuiPanel::OnActionCompleted(int nEntryId, int nStatusCode) {
    CPlayerObject* pPlayer = g_pExoAppManager->m_pGameAppHost->GetActivePlayerObject();
    if (pPlayer != 0) {
        if (!pPlayer->ClearStateFlag(9)) {
            pPlayer->ClearStateFlag(8);
        }
    }

    if (nStatusCode <= 0) {
        ApplyStatusResult(nEntryId, nStatusCode, 1);
    }
}
