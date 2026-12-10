// Function: je_crt_00456830
// Address:  0x00456830 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:45:12.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456830
/*
 * Notes:
 * CLevelRewardManager::GrantRewardsForLevelRange (Engine_Runtime_CRT.cpp, 0x00456830, 296 bytes) iterates the global level-up reward table and spawns/grants every reward item whose required level falls within (nOldLevel, nNewLevel] to the specified creature.
 * 
 * Parameters & Key Structures:
 * - pCreature (CCreatureActor*): target creature receiving level rewards; returns 0 immediately if NULL.
 * - nOldLevel, nNewLevel (int32_t): exclusive lower bound and inclusive upper bound of newly crossed character levels.
 * - g_aLevelRewards (CLevelRewardArray / CExoArrayList<SLevelReward> at 0x0076C610): global array of 12-byte SLevelReward entries (m_nLevel +0x00, m_nTemplateId +0x04, m_nStackSize +0x08) with operator[] bounds assertion at ../commoninclude\exobase.h line 0x72B.
 * - g_bGrantingLevelReward (int32_t at 0x0076C60C): global re-entrancy/context flag toggled to 1 during item creation/acquisition and cleared to 0 afterward.
 * 
 * Algorithm & Side Effects:
 * Rejects NULL pCreature with return 0. Caches nCount = g_aLevelRewards.m_nCount and loops i = 0..nCount - 1. For each entry with nOldLevel < m_nLevel <= nNewLevel, sets g_bGrantingLevelReward = 1, creates the item via g_pAppManager->GetModule()->CreateRewardItem(m_nTemplateId, 0), configures its count via SetStackSize(0, m_nStackSize), awards it via pCreature->AcquireRewardItem(pItem, 0, 0), and clears g_bGrantingLevelReward = 0. Returns 1 upon completing the loop.
 * 
 * Compiler Codegen Notes:
 * Using the inline accessor CAppManager::GetModule() loads m_pModule into ecx ahead of pushing m_nTemplateId and aligns the subsequent eax/ecx/edx scratch register round-robin phase across all 83 instructions.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SLevelReward {
    int32_t m_nLevel;
    uint32_t m_nTemplateId;
    uint32_t m_nStackSize;
};

class CLevelRewardArray {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    SLevelReward* m_pElements;

    SLevelReward& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRewardItem {
public:
    void SetStackSize(uint32_t nArg1, uint32_t nCount);
};

class CCreatureActor {
public:
    void AcquireRewardItem(CRewardItem* pItem, int32_t bFlag1, int32_t bFlag2);
};

class CModuleManager {
public:
    CRewardItem* CreateRewardItem(uint32_t nTemplateId, int32_t bFlag);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CModuleManager* m_pModule;

    CModuleManager* GetModule() { return m_pModule; }
};

extern CAppManager* g_pAppManager;
extern int32_t g_bGrantingLevelReward;
extern CLevelRewardArray g_aLevelRewards;

class CLevelRewardManager {
public:
    int32_t GrantRewardsForLevelRange(CCreatureActor* pCreature, int32_t nOldLevel, int32_t nNewLevel);
};

int32_t CLevelRewardManager::GrantRewardsForLevelRange(CCreatureActor* pCreature, int32_t nOldLevel, int32_t nNewLevel) {
    if (!pCreature) {
        return 0;
    }

    int32_t nCount = g_aLevelRewards.m_nCount;
    for (int32_t i = 0; i < nCount; ++i) {
        int32_t nReqLevel = g_aLevelRewards[i].m_nLevel;
        if (nReqLevel > nOldLevel && nReqLevel <= nNewLevel) {
            g_bGrantingLevelReward = 1;
            CRewardItem* pItem = g_pAppManager->GetModule()->CreateRewardItem(g_aLevelRewards[i].m_nTemplateId, 0);
            pItem->SetStackSize(0, g_aLevelRewards[i].m_nStackSize);
            pCreature->AcquireRewardItem(pItem, 0, 0);
            g_bGrantingLevelReward = 0;
        }
    }

    return 1;
}
