// Function: je_crt_00502ec0
// Address:  0x00502ec0 (609 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:17:38.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502ec0
/*
 * Notes:
 * Role & Subsystem:
 * __cdecl teardown routine in the combat/visual effect tracking subsystem (invoked during object cleanup). Iterates over two global CExoArrayList<CCombatEffectEntry*> registries (active list at 0x76cac8/0x76cad0 and secondary list at 0x76cab0/0x76cab8) and forces every matching entry owned by targetId into terminal state 5.
 * 
 * Parameters & Key Struct Offsets:
 * - targetId (CObjectId, 4-byte handle passed by value at [esp+0x18]).
 * - CCombatEffectEntry: m_nSlotIndex (+0x10, set to -1 when m_bHasSlot at +0x30 is non-zero), m_nState (+0x14, checked < 5 and set to 5), m_ownerId (+0x18, copied via self-assignment-checked CObjectId::operator=), m_bDetached (+0x24), m_pEffect5 (+0x38), m_pEffect2 (+0x3c), m_pEffect4 (+0x40).
 * - g_pGameApp->m_pObjectMgr (+0xa0) looks up the owning CGameObject* from &pEntry->m_ownerId.
 * 
 * Algorithm & Side Effects:
 * Each loop uses bounds-checked CExoArrayList::operator[] (asserting via g_pExoBase->m_pDebug at exobase.h line 0x72b). For matching entries with m_nState < 5, it clears m_nSlotIndex if m_bHasSlot != 0, sets m_nState = 5, calls OnStopEffect() and CleanupTimers(), and resolves pOwner. If m_bDetached == 0 and pOwner != 0, a switch on m_nState (cases 2, 4, 5) detaches the active visual effect via pOwner->RemoveVisualEffect(pEffect, 0, 0). Otherwise all three CVisualEffect* slots are deleted and nulled.
 * 
 * Codegen Details:
 * ~CVisualEffect() throw() prevents EH frame generation on delete; placing RemoveVisualEffect inside each switch case triggers MSVC 7.1 tail-merging and exact ebx/ebp/ecx/eax allocation.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CVisualEffect {
    ~CVisualEffect() throw();
};

struct CGameObject {
    void RemoveVisualEffect(CVisualEffect* pEffect, int nParam1, int nParam2);
};

struct CGameObjectManager {
    CGameObject* GetObjectById(const CObjectId* pId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjectMgr;
};

extern CGameApp* g_pGameApp;

struct CCombatEffectEntry {
    unsigned char m_pad00[0x10];
    int m_nSlotIndex;           // 0x10
    int m_nState;               // 0x14
    CObjectId m_ownerId;        // 0x18
    unsigned char m_pad1c[0x8];
    int m_bDetached;            // 0x24
    unsigned char m_pad28[0x8];
    int m_bHasSlot;             // 0x30
    unsigned char m_pad34[0x4];
    CVisualEffect* m_pEffect5;  // 0x38
    CVisualEffect* m_pEffect2;  // 0x3c
    CVisualEffect* m_pEffect4;  // 0x40

    void OnStopEffect();
    void CleanupTimers();
};

extern CExoArrayList<CCombatEffectEntry*> g_ActiveEffectsList;
extern CExoArrayList<CCombatEffectEntry*> g_PendingEffectsList;

void StopEffectsForObject(CObjectId targetId) {
    for (int i = 0; i < g_ActiveEffectsList.m_nCount; i++) {
        CCombatEffectEntry* pEntry = g_ActiveEffectsList[i];
        CObjectId ownerId;
        ownerId = pEntry->m_ownerId;
        if (ownerId.m_nId == targetId.m_nId && pEntry->m_nState < 5) {
            if (pEntry->m_bHasSlot != 0) {
                pEntry->m_nSlotIndex = -1;
            }
            pEntry->m_nState = 5;
            pEntry->OnStopEffect();
            pEntry->CleanupTimers();
            CGameObject* pOwner = g_pGameApp->m_pObjectMgr->GetObjectById(&pEntry->m_ownerId);
            if (pEntry->m_bDetached == 0 && pOwner != 0) {
                switch (pEntry->m_nState) {
                    case 2:
                        if (pEntry->m_pEffect2) pOwner->RemoveVisualEffect(pEntry->m_pEffect2, 0, 0);
                        break;
                    case 4:
                        if (pEntry->m_pEffect4) pOwner->RemoveVisualEffect(pEntry->m_pEffect4, 0, 0);
                        break;
                    case 5:
                        if (pEntry->m_pEffect5) pOwner->RemoveVisualEffect(pEntry->m_pEffect5, 0, 0);
                        break;
                }
            } else {
                if (pEntry->m_pEffect5) { delete pEntry->m_pEffect5; pEntry->m_pEffect5 = 0; }
                if (pEntry->m_pEffect2) { delete pEntry->m_pEffect2; pEntry->m_pEffect2 = 0; }
                if (pEntry->m_pEffect4) { delete pEntry->m_pEffect4; pEntry->m_pEffect4 = 0; }
            }
        }
    }

    for (int i = 0; i < g_PendingEffectsList.m_nCount; i++) {
        CCombatEffectEntry* pEntry = g_PendingEffectsList[i];
        CObjectId ownerId;
        ownerId = pEntry->m_ownerId;
        if (ownerId.m_nId == targetId.m_nId && pEntry->m_nState < 5) {
            if (pEntry->m_bHasSlot != 0) {
                pEntry->m_nSlotIndex = -1;
            }
            pEntry->m_nState = 5;
            pEntry->OnStopEffect();
            pEntry->CleanupTimers();
            CGameObject* pOwner = g_pGameApp->m_pObjectMgr->GetObjectById(&pEntry->m_ownerId);
            if (pEntry->m_bDetached == 0 && pOwner != 0) {
                switch (pEntry->m_nState) {
                    case 2:
                        if (pEntry->m_pEffect2) pOwner->RemoveVisualEffect(pEntry->m_pEffect2, 0, 0);
                        break;
                    case 4:
                        if (pEntry->m_pEffect4) pOwner->RemoveVisualEffect(pEntry->m_pEffect4, 0, 0);
                        break;
                    case 5:
                        if (pEntry->m_pEffect5) pOwner->RemoveVisualEffect(pEntry->m_pEffect5, 0, 0);
                        break;
                }
            } else {
                if (pEntry->m_pEffect5) { delete pEntry->m_pEffect5; pEntry->m_pEffect5 = 0; }
                if (pEntry->m_pEffect2) { delete pEntry->m_pEffect2; pEntry->m_pEffect2 = 0; }
                if (pEntry->m_pEffect4) { delete pEntry->m_pEffect4; pEntry->m_pEffect4 = 0; }
            }
        }
    }
}
