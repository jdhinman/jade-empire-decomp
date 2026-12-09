// Function: je_crt_00452350
// Address:  0x00452350 (947 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:52:49.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00452350
/*
 * Notes:
 * CGrappleEntryList::ClearAll drains CExoArrayList<CGrappleEntry*> m_aEntries (+0x00 m_nNum, +0x04 m_nAlloc, +0x08 m_pElement), detaching visual nodes, restoring creature state, and deleting each entry. Parameter pOwner (CCreatureOwner*, stack +0x04) provides optional AI access via GetAI() (vtable +0x7C), whose unsigned lock counter at +0x90 is decremented with saturation at zero.
 * 
 * Algorithm: While m_nNum > 0, if m_aEntries[0] is non-null:
 * 1. If m_bHasLock (+0x14) is set, m_bDetached (+0x3C) is clear, and pOwner != 0, saturating-subtracts 1 from pOwner->GetAI()->m_nLockCount.
 * 2. If not detached, resets m_pPrimaryNode (+0x08) via vtable +0x18 SetOrientation(0, 1, 0, 0, -1, 0), +0x1B8 ResetNode(), and +0x210 SetActive(0). If m_pSecondaryNode (+0x0C) exists, calls +0x18 and +0x1B8 on it and clears primary SetActive(0) again.
 * 3. Looks up g_pAppManager->GetWorld()->FindObjectByEntry(m_aEntries[0]). If found, clears bit 3 (0x8) of m_nFlags (+0x04), and if AsCreature() (+0x18) is non-null, calls SetPosition(&m_vPosition, 1) (+0x58), UpdateMovement(), ClearCombatState(0), and RefreshAnimations().
 * 4. Deletes m_aEntries[0], nulls slot 0, and calls inlined DelIndex(0) (assert lines 0x72B/0x7EE/0x7F5 in ../commoninclude\exobase.h).
 * 
 * Codegen: Single-sided operator[] bounds check (nIndex >= m_nNum) folds the loop-top assert while keeping ecx phase; ClearBit(uint32_t&, uint32_t) orders the flag clear before the vtable load.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CVisualNode {
    virtual void VFunc000() = 0;
    virtual void VFunc004() = 0;
    virtual void VFunc008() = 0;
    virtual void VFunc00C() = 0;
    virtual void VFunc010() = 0;
    virtual void VFunc014() = 0;
    virtual void SetOrientation(float fX1, float fY1, float fZ1, float fX2, float fY2, float fZ2) = 0; // +0x18
    virtual void VFunc01C() = 0;
    virtual void VFunc020() = 0;
    virtual void VFunc024() = 0;
    virtual void VFunc028() = 0;
    virtual void VFunc02C() = 0;
    virtual void VFunc030() = 0;
    virtual void VFunc034() = 0;
    virtual void VFunc038() = 0;
    virtual void VFunc03C() = 0;
    virtual void VFunc040() = 0;
    virtual void VFunc044() = 0;
    virtual void VFunc048() = 0;
    virtual void VFunc04C() = 0;
    virtual void VFunc050() = 0;
    virtual void VFunc054() = 0;
    virtual void VFunc058() = 0;
    virtual void VFunc05C() = 0;
    virtual void VFunc060() = 0;
    virtual void VFunc064() = 0;
    virtual void VFunc068() = 0;
    virtual void VFunc06C() = 0;
    virtual void VFunc070() = 0;
    virtual void VFunc074() = 0;
    virtual void VFunc078() = 0;
    virtual void VFunc07C() = 0;
    virtual void VFunc080() = 0;
    virtual void VFunc084() = 0;
    virtual void VFunc088() = 0;
    virtual void VFunc08C() = 0;
    virtual void VFunc090() = 0;
    virtual void VFunc094() = 0;
    virtual void VFunc098() = 0;
    virtual void VFunc09C() = 0;
    virtual void VFunc0A0() = 0;
    virtual void VFunc0A4() = 0;
    virtual void VFunc0A8() = 0;
    virtual void VFunc0AC() = 0;
    virtual void VFunc0B0() = 0;
    virtual void VFunc0B4() = 0;
    virtual void VFunc0B8() = 0;
    virtual void VFunc0BC() = 0;
    virtual void VFunc0C0() = 0;
    virtual void VFunc0C4() = 0;
    virtual void VFunc0C8() = 0;
    virtual void VFunc0CC() = 0;
    virtual void VFunc0D0() = 0;
    virtual void VFunc0D4() = 0;
    virtual void VFunc0D8() = 0;
    virtual void VFunc0DC() = 0;
    virtual void VFunc0E0() = 0;
    virtual void VFunc0E4() = 0;
    virtual void VFunc0E8() = 0;
    virtual void VFunc0EC() = 0;
    virtual void VFunc0F0() = 0;
    virtual void VFunc0F4() = 0;
    virtual void VFunc0F8() = 0;
    virtual void VFunc0FC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void ResetNode() = 0;                                                                       // +0x1B8
    virtual void VFunc1BC() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C4() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1CC() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D4() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1DC() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E4() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1EC() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F4() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc1FC() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc204() = 0;
    virtual void VFunc208() = 0;
    virtual void VFunc20C() = 0;
    virtual void SetActive(int bActive) = 0;                                                            // +0x210
};

struct CCreatureAI {
    uint8_t m_pad00[0x90];
    uint32_t m_nLockCount; // +0x90

    void SubLockCount(uint32_t nDelta) {
        uint32_t nSub = (m_nLockCount < nDelta) ? m_nLockCount : nDelta;
        m_nLockCount -= nSub;
    }
};

struct CCreatureOwner {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureAI* GetAI() = 0; // +0x7C
};

struct CNWSCreature {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void SetPosition(Vector3* pPos, int bUpdate) = 0; // +0x58

    uint8_t m_pad04[0x40];
    Vector3 m_vPosition; // +0x44
    Vector3* GetPosition() { return &m_vPosition; }

    void UpdateMovement();
    void ClearCombatState(int nState);
    void RefreshAnimations();
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CNWSCreature* AsCreature() = 0; // +0x18

    uint32_t m_nFlags; // +0x04
};
static inline void ClearBit(uint32_t& rFlags, uint32_t nMask) { rFlags &= ~nMask; }

struct CGrappleEntry {
    uint8_t m_pad00[0x08];
    CVisualNode* m_pPrimaryNode;   // +0x08
    CVisualNode* m_pSecondaryNode; // +0x0C
    uint8_t m_pad10[0x04];
    int m_bHasLock;                // +0x14
    uint8_t m_pad18[0x24];
    int m_bDetached;               // +0x3C

    ~CGrappleEntry();
};

struct CGameWorld {
    CGameObject* FindObjectByEntry(CGrappleEntry* pEntry);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CGameWorld* m_pWorld; // +0xA0
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CAppManager* g_pAppManager;

template <class T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nAlloc;     // +0x04
    T*  m_pElement;   // +0x08

    T& operator[](int nIndex) {
        if (nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex) {
        if (nIndex >= m_nNum || nIndex < 0) {
            g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
        }
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            m_pElement[nIndex] = m_pElement[nIndex + 1];
        }
        if (m_nNum < 0) {
            g_pExoBase->m_pDebug->Assert(0x7f5, "../commoninclude\\exobase.h", 0);
        }
    }
};

struct CGrappleEntryList {
    CExoArrayList<CGrappleEntry*> m_aEntries;
    void ClearAll(CCreatureOwner* pOwner);
};

void CGrappleEntryList::ClearAll(CCreatureOwner* pOwner) {
    while (m_aEntries.m_nNum > 0) {
        if (m_aEntries[0] != 0) {
            if (m_aEntries[0]->m_bHasLock && !m_aEntries[0]->m_bDetached && pOwner != 0) {
                pOwner->GetAI()->SubLockCount(1);
            }
            if (m_aEntries[0] != 0 && !m_aEntries[0]->m_bDetached) {
                m_aEntries[0]->m_pPrimaryNode->SetOrientation(0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f);
                m_aEntries[0]->m_pPrimaryNode->ResetNode();
                m_aEntries[0]->m_pPrimaryNode->SetActive(0);
                if (m_aEntries[0]->m_pSecondaryNode != 0) {
                    m_aEntries[0]->m_pSecondaryNode->SetOrientation(0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f);
                    m_aEntries[0]->m_pSecondaryNode->ResetNode();
                    m_aEntries[0]->m_pPrimaryNode->SetActive(0);
                }
            }
            CGameObject* pObj = g_pAppManager->GetWorld()->FindObjectByEntry(m_aEntries[0]);
            if (pObj != 0) {
                ClearBit(pObj->m_nFlags, 8);
                if (pObj->AsCreature() != 0) {
                    pObj->AsCreature()->SetPosition(pObj->AsCreature()->GetPosition(), 1);
                    pObj->AsCreature()->UpdateMovement();
                    pObj->AsCreature()->ClearCombatState(0);
                    pObj->AsCreature()->RefreshAnimations();
                }
            }
            delete m_aEntries[0];
            m_aEntries[0] = 0;
            m_aEntries.DelIndex(0);
        }
    }
}
