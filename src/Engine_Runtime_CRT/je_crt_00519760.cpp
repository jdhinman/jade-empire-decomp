// Function: je_crt_00519760
// Address:  0x00519760 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:34:40.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519760
/*
 * Notes:
 * CNameplateFilter::ShouldShowNameplate (0x00519760, 197 bytes) determines whether a world object's nameplate/highlight should be displayed according to the current UI highlight setting.
 * 
 * Parameters:
 * - unsigned int* pPrimaryId ([esp+0x4]): Pointer to the primary object ID to look up and test.
 * - unsigned int* pSecondaryId ([esp+0x8]): Pointer to an alternate object ID (e.g. parent or proxy entity) that also qualifies for matching.
 * 
 * Algorithm and side effects:
 * 1. Reads nMode = g_pGameApp->m_pSettings->m_nHighlightMode (0x0076c924 -> +0xb8 -> +0xbc). Returns 0 if mode is 0 (disabled).
 * 2. Resolves pObj = g_pGameApp->m_pWorld->GetObjectById(pPrimaryId) (0x0076c924 -> +0xa0 -> 0x004611b0). Returns 0 if not found.
 * 3. Fetches pPlayer = g_pGameApp->m_pWorld->GetActivePlayer() (0x00424700). Returns 1 immediately if either *pPrimaryId or *pSecondaryId equals pPlayer->m_nObjectId (+0x8).
 * 4. Rejects hidden creatures (pObj->IsCreature() at 0x004b8840 && pObj->m_bIsHidden at +0x588 != 0).
 * 5. In mode 3 (show all visible), returns pPlayer->CanSeeObject(pObj) (0x004bdce0). In mode 2 (show targeted), calls pPlayer->GetTargetObjectId(&nTargetId) (0x004e7240) and returns 1 if *pPrimaryId or *pSecondaryId equals nTargetId. Otherwise returns 0.
 * 
 * Compiler notes:
 * Using a single-exit bResult = 0 reproduces shrink-wrapped push ebx/esi and edi reuse, and wrapping the mode 3 / mode 2 dispatch in do { ... break; } while (0) places all four epilogues in exact target order across all 77 instructions.
 */

class CGameObject {
public:
    unsigned char m_pad00[0x588];
    int m_bIsHidden;

    int IsCreature();
};

class CGamePlayer {
public:
    unsigned char m_pad00[0x08];
    unsigned int m_nObjectId;

    int CanSeeObject(CGameObject* pObj);
    void GetTargetObjectId(unsigned int* pOutId);
};

class CGameWorld {
public:
    CGameObject* GetObjectById(unsigned int* pObjectId);
    CGamePlayer* GetActivePlayer();
};

struct CGameDisplaySettings {
    unsigned char m_pad00[0xbc];
    int m_nHighlightMode;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x14];
    CGameDisplaySettings* m_pSettings;
};

extern CGameApp* g_pGameApp;

class CNameplateFilter {
public:
    int ShouldShowNameplate(unsigned int* pPrimaryId, unsigned int* pSecondaryId);
};

int CNameplateFilter::ShouldShowNameplate(unsigned int* pPrimaryId, unsigned int* pSecondaryId) {
    int nMode = g_pGameApp->m_pSettings->m_nHighlightMode;
    int bResult = 0;
    if (nMode != 0) {
        CGameObject* pObj = g_pGameApp->m_pWorld->GetObjectById(pPrimaryId);
        if (pObj != 0) {
            CGamePlayer* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
            if (*pPrimaryId == pPlayer->m_nObjectId || *pSecondaryId == pPlayer->m_nObjectId) {
                bResult = 1;
            } else if (!pObj->IsCreature() || pObj->m_bIsHidden == 0) {
                do {
                    if (nMode == 3) {
                        bResult = pPlayer->CanSeeObject(pObj);
                        break;
                    }
                    if (nMode == 2) {
                        unsigned int nTargetId;
                        pPlayer->GetTargetObjectId(&nTargetId);
                        if (*pPrimaryId == nTargetId || *pSecondaryId == nTargetId) {
                            bResult = 1;
                        }
                        break;
                    }
                } while (0);
            }
        }
    }
    return bResult;
}
