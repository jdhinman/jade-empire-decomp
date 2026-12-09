// Function: je_crt_004351b0
// Address:  0x004351b0 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:44:31.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004351b0
/*
 * Notes:
 * CGameStateQuery::GetActiveSceneMode (0x004351b0, 168 bytes, __thiscall, 0 stack args, returns uint16_t) queries the current module and active area to classify whether a cutscene or creature animation state is active, returning 0 (idle), 1 (module cutscene), or 2 (active creature animation in current area).
 * 
 * Object layout & callees:
 * - g_pGameApp: CGameServer* m_pServer at +0xA0 (accessed via inline GetServer()).
 * - CGameServer: GetModule() (0x00424700), GetActiveArea() (0x004246d0), GetFirstObjectInArea(oidArea, 4, &nIter) (0x00461200), GetNextObjectInArea(oidArea, 4, &nIter) (0x00460410).
 * - CModule: int m_bInCutscene at +0x588.
 * - CArea: CObjectID m_oidArea at +0x08 (CObjectID::GetRawID at 0x0040aad0).
 * - CCreature: void* m_pAnimState at +0x1B8.
 * 
 * Algorithm & side effects:
 * 1. Initializes uint16_t nMode = 0 and fetches pModule = g_pGameApp->GetServer()->GetModule().
 * 2. If pModule == NULL, sets nMode = 0.
 * 3. Else if pModule->m_bInCutscene != 0, sets nMode = 1.
 * 4. Else queries pServer->GetActiveArea(); if non-NULL, fetches the area's raw object ID and iterates all creature objects (type 4) via GetFirstObjectInArea/GetNextObjectInArea with a 4-byte stack iterator. If any creature has m_pAnimState != NULL, sets nMode = 2 and breaks.
 * 5. Returns nMode in AX (checked via `test ax, ax` by caller 0x0040ca50).
 * 
 * Compiler codegen:
 * - Explicitly assigning `nMode = 0` in the `pModule == 0` branch alongside a single `return nMode` at function end enables MSVC 7.1 to tail-duplicate all three constant assignments (reusing EAX=0 on pModule==0, emitting 32-bit `mov eax, 1` and `mov eax, 2`), while keeping `xor ebx, ebx` and `mov ax, bx` on the two non-constant fallthrough exits.
 * - Caching CArea* in a local emits `lea ecx, [eax+0x8]` for the CObjectID receiver.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    uint32_t GetRawID();
};

struct CArea {
    uint8_t m_pad00[0x08];
    CObjectID m_oidArea; // +0x08
};

struct CCreature {
    uint8_t m_pad00[0x1B8];
    void* m_pAnimState; // +0x1B8
};

struct CModule {
    uint8_t m_pad00[0x588];
    int m_bInCutscene; // +0x588
};

struct CGameServer {
    CModule* GetModule();
    CArea* GetActiveArea();
    CCreature* GetFirstObjectInArea(uint32_t oidArea, int nObjectType, int* pIterator);
    CCreature* GetNextObjectInArea(uint32_t oidArea, int nObjectType, int* pIterator);
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer; // +0xA0

    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CGameStateQuery {
    uint16_t GetActiveSceneMode();
};

uint16_t CGameStateQuery::GetActiveSceneMode() {
    uint16_t nMode = 0;
    CModule* pModule = g_pGameApp->GetServer()->GetModule();
    if (pModule == 0) {
        nMode = 0;
    } else if (pModule->m_bInCutscene != 0) {
        nMode = 1;
    } else {
        CGameServer* pServer = g_pGameApp->GetServer();
        if (pServer->GetActiveArea() != 0) {
            CArea* pArea = g_pGameApp->GetServer()->GetActiveArea();
            uint32_t oidArea = pArea->m_oidArea.GetRawID();
            int nIter;
            CCreature* pCreature = pServer->GetFirstObjectInArea(oidArea, 4, &nIter);
            while (pCreature != 0) {
                if (pCreature->m_pAnimState != 0) {
                    nMode = 2;
                    break;
                }
                pCreature = pServer->GetNextObjectInArea(oidArea, 4, &nIter);
            }
        }
    }
    return nMode;
}
