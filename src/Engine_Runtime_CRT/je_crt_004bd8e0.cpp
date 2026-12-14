// Function: je_crt_004bd8e0
// Address:  0x004bd8e0 (465 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:28:14.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd8e0
/*
 * Notes:
 * Disables a martial arts combat style on a CCombatCreature, switches away from it if currently active, clears any matching quick-bar slot bindings on player characters, and triggers a HUD quick-bar refresh (Engine_Runtime_CRT.cpp).
 * 
 * Parameters & Class Layout:
 * - __thiscall member function taking (uint32_t dwStyleId), returning void (ret 0x4).
 * - CCombatCreature:
 *   - vtable +0x28: CPlayerCreature* AsPlayer().
 *   - CCheckedPtrArray<SCombatStyleEntry*> m_aCombatStyles at +0x464 (count at +0x464, data at +0x46c; SCombatStyleEntry::m_dwStyleId at +0x00, bit 31 = disabled flag).
 *   - int m_nActiveStyleIndex at +0x584, int m_nFallbackStyleId at +0x628.
 * - CPlayerCreature: uint32_t m_aQuickSlots[10] at +0x810..+0x834.
 * - CAppManager: CGuiManager* m_pGuiManager at +0xb4 -> CHudQuickBar* m_pQuickBar at +0x6c (vtable +0x68: RefreshQuickSlots(int)).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates m_aCombatStyles[0..m_nCount). Whenever an entry's m_dwStyleId equals dwStyleId:
 *    - If m_nActiveStyleIndex == i, looks up m_nFallbackStyleId via FindStyleById (0x4bd360) and switches m_nActiveStyleIndex to it if distinct, valid (!= -1), and not disabled (bit 31 clear); otherwise resets m_nActiveStyleIndex to 0.
 *    - Sets bit 31 (0x80000000) on m_aCombatStyles[i]->m_dwStyleId.
 * 2. If AsPlayer() returns non-NULL, clears any of the 10 player quick-bar slots matching dwStyleId to 0xffffffff, then tail-calls pQuickBar->RefreshQuickSlots(1) if the HUD quick bar is present.
 */

#include "je_common.h"

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct SCombatStyleEntry {
    union {
        uint32_t m_dwStyleId;
        struct {
            uint32_t m_nId : 31;
            uint32_t m_bDisabled : 1;
        };
    };
};

template <typename T>
struct CCheckedPtrArray {
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
        }
        return m_pData[nIndex];
    }
};

struct CHudQuickBar {
    virtual void V00()=0; virtual void V04()=0; virtual void V08()=0; virtual void V0C()=0;
    virtual void V10()=0; virtual void V14()=0; virtual void V18()=0; virtual void V1C()=0;
    virtual void V20()=0; virtual void V24()=0; virtual void V28()=0; virtual void V2C()=0;
    virtual void V30()=0; virtual void V34()=0; virtual void V38()=0; virtual void V3C()=0;
    virtual void V40()=0; virtual void V44()=0; virtual void V48()=0; virtual void V4C()=0;
    virtual void V50()=0; virtual void V54()=0; virtual void V58()=0; virtual void V5C()=0;
    virtual void V60()=0; virtual void V64()=0;
    virtual void RefreshQuickSlots(int bForce) = 0;
};

struct CGuiManager {
    unsigned char m_pad00[0x6c];
    CHudQuickBar* m_pQuickBar;
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CPlayerCreature {
    unsigned char m_pad00[0x810];
    uint32_t m_aQuickSlots[10];
};

class CCombatCreature {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24();
    virtual CPlayerCreature* AsPlayer();

    unsigned char m_pad04[0x460];
    CCheckedPtrArray<SCombatStyleEntry*> m_aCombatStyles;
    unsigned char m_pad470[0x114];
    int m_nActiveStyleIndex;
    unsigned char m_pad588[0xa0];
    int m_nFallbackStyleId;

    int FindStyleById(int nStyleId);
    void DisableCombatStyle(uint32_t dwStyleId);
};

void CCombatCreature::DisableCombatStyle(uint32_t dwStyleId) {
    for (int i = 0; i < m_aCombatStyles.m_nCount; i++) {
        if (m_aCombatStyles[i]->m_dwStyleId == dwStyleId) {
            if (m_nActiveStyleIndex == i) {
                int nNext = FindStyleById(m_nFallbackStyleId);
                if (nNext != m_nActiveStyleIndex && nNext != -1 && (~(m_aCombatStyles[nNext]->m_dwStyleId >> 31) & 1)) {
                    m_nActiveStyleIndex = nNext;
                } else {
                    m_nActiveStyleIndex = 0;
                }
            }
            m_aCombatStyles[i]->m_dwStyleId |= 0x80000000;
        }
    }
    if (AsPlayer() != NULL) {
        CPlayerCreature* pPlayer = AsPlayer();
        for (int j = 0; j < 10; j++) {
            if (pPlayer->m_aQuickSlots[j] == dwStyleId) {
                pPlayer->m_aQuickSlots[j] = 0xffffffff;
            }
        }
        CHudQuickBar* pQuickBar = g_pAppManager->m_pGuiManager->m_pQuickBar;
        if (pQuickBar != NULL) {
            pQuickBar->RefreshQuickSlots(1);
        }
    }
}
