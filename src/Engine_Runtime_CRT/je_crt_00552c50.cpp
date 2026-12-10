// Function: je_crt_00552c50
// Address:  0x00552c50 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:14:40.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552c50
/*
 * Notes:
 * Subsystem: Engine Runtime / UI Display Mode & Style Category Resolver (Engine_Runtime_CRT.cpp).
 * Role: CUiDisplayModeHelper::ResolveDisplayMode(int nMode, int* pOutCategory, int* pOutSubFlag) maps a logical UI mode identifier into a normalized display category and sub-state flag, querying the player actor when nMode == 10.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CUiDisplayModeHelper* (unused; 3 stack args cleaned via ret 0xc).
 * - nMode (int): input mode ID (special cases 7, 8, and 10).
 * - pOutCategory (int*): output pointer receiving the resolved category (must be non-NULL).
 * - pOutSubFlag (int*): output pointer receiving the resolved sub-flag (must be non-NULL).
 * - g_pAppManager (0x76c924): +0xa0 holds CGameEngine* (GetPlayerActor at 0x424700).
 * - CPlayerActor::HasSpecialFlag() (0x47a1f0): returns bool (zero-extended into *pOutSubFlag).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately without writing anything if pOutCategory == NULL or pOutSubFlag == NULL.
 * 2. If nMode == 7, writes *pOutCategory = 10 and *pOutSubFlag = 0.
 * 3. If nMode == 8, writes *pOutCategory = 10 and *pOutSubFlag = 1.
 * 4. If nMode == 10, writes *pOutCategory = 10 and *pOutSubFlag = (int)g_pAppManager->GetGameEngine()->GetPlayerActor()->HasSpecialFlag().
 * 5. For all other modes, writes *pOutCategory = nMode and *pOutSubFlag = 0.
 * 
 * Edge Cases & Modding Notes:
 * - Null-safe on both output pointers; assumes player actor exists when called with nMode == 10.
 * - Compiler codegen: if/else-if chain with inline CAppManager::GetGameEngine() matches all 36 instructions verbatim, saving ESI only after pOutCategory is verified non-NULL.
 */

class CPlayerActor {
public:
    bool HasSpecialFlag();
};

class CGameEngine {
public:
    CPlayerActor* GetPlayerActor();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CUiDisplayModeHelper {
public:
    void ResolveDisplayMode(int nMode, int* pOutCategory, int* pOutSubFlag);
};

void CUiDisplayModeHelper::ResolveDisplayMode(int nMode, int* pOutCategory, int* pOutSubFlag) {
    if (pOutCategory == 0 || pOutSubFlag == 0) {
        return;
    }

    if (nMode == 7) {
        *pOutCategory = 10;
        *pOutSubFlag = 0;
    } else if (nMode == 8) {
        *pOutCategory = 10;
        *pOutSubFlag = 1;
    } else if (nMode == 10) {
        *pOutCategory = nMode;
        *pOutSubFlag = g_pAppManager->GetGameEngine()->GetPlayerActor()->HasSpecialFlag();
    } else {
        *pOutCategory = nMode;
        *pOutSubFlag = 0;
    }
}
