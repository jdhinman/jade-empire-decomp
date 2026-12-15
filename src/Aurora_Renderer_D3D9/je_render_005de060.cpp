// Function: je_render_005de060
// Address:  0x005de060 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:28:40.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005de060
/*
 * Notes:
 * CAuroraObjectGroup::UpdateNodes(int32_t nArg) (VA 0x005de060, 329 bytes) updates all live Aurora renderer objects tracked by a group container, prunes invalidated safe-pointer entries, and reports whether this group remains the owner's active group.
 * 
 * On entry, it constructs an RAII CAuroraSafePtr stack guard on m_pOwner (this+0x10) under an SEH frame (state 0). If m_pOwner is non-null, the guard registers itself in m_pOwner->m_arrSafePtrs (owner+0x04), growing capacity via Allocate(capacity ? capacity * 2 : 8) (0x0041fe86) when full.
 * 
 * It then iterates backward over m_arrNodes (this+0x04: elements at +0x04, count at +0x08, capacity at +0x0c) from count - 1 down to 0. For each CAuroraSafePtr entry, if its target CAuroraObject* is non-null it calls virtual slot 137 (vtable+0x224, OnGroupUpdate(nArg)). Otherwise it deletes the heap-allocated CAuroraSafePtr (inlining ~CAuroraSafePtr with out-of-line Remove at 0x0042157e and operator delete at 0x006b2306) and compacts m_arrNodes via RemoveAt (decrementing count and shifting subsequent elements left with a while loop).
 * 
 * After the loop, if ownerGuard.m_pObject is still alive, it calls virtual slot 97 (vtable+0x184, GetActiveGroup(-1)). If the returned group differs from this, or if the owner was destroyed, it destroys ownerGuard (via 0x0042157e when non-null) and returns 0; otherwise it destroys ownerGuard and returns 1.
 */

#include "je_common.h"

class CAuroraObject;
class CAuroraSafePtr;
class CAuroraObjectGroup;

template <class T>
class CAuroraPointerArray {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
    void Remove(const T& elem) throw();

    void Add(T elem) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }

    void RemoveAt(int32_t nIndex) {
        --m_nNum;
        while (nIndex < m_nNum) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
            ++nIndex;
        }
    }
};

class CAuroraObject {
public:
    // 0x184 / 4 = 97, 0x224 / 4 = 137
    virtual void VSlot000() {} virtual void VSlot001() {} virtual void VSlot002() {} virtual void VSlot003() {}
    virtual void VSlot004() {} virtual void VSlot005() {} virtual void VSlot006() {} virtual void VSlot007() {}
    virtual void VSlot008() {} virtual void VSlot009() {} virtual void VSlot010() {} virtual void VSlot011() {}
    virtual void VSlot012() {} virtual void VSlot013() {} virtual void VSlot014() {} virtual void VSlot015() {}
    virtual void VSlot016() {} virtual void VSlot017() {} virtual void VSlot018() {} virtual void VSlot019() {}
    virtual void VSlot020() {} virtual void VSlot021() {} virtual void VSlot022() {} virtual void VSlot023() {}
    virtual void VSlot024() {} virtual void VSlot025() {} virtual void VSlot026() {} virtual void VSlot027() {}
    virtual void VSlot028() {} virtual void VSlot029() {} virtual void VSlot030() {} virtual void VSlot031() {}
    virtual void VSlot032() {} virtual void VSlot033() {} virtual void VSlot034() {} virtual void VSlot035() {}
    virtual void VSlot036() {} virtual void VSlot037() {} virtual void VSlot038() {} virtual void VSlot039() {}
    virtual void VSlot040() {} virtual void VSlot041() {} virtual void VSlot042() {} virtual void VSlot043() {}
    virtual void VSlot044() {} virtual void VSlot045() {} virtual void VSlot046() {} virtual void VSlot047() {}
    virtual void VSlot048() {} virtual void VSlot049() {} virtual void VSlot050() {} virtual void VSlot051() {}
    virtual void VSlot052() {} virtual void VSlot053() {} virtual void VSlot054() {} virtual void VSlot055() {}
    virtual void VSlot056() {} virtual void VSlot057() {} virtual void VSlot058() {} virtual void VSlot059() {}
    virtual void VSlot060() {} virtual void VSlot061() {} virtual void VSlot062() {} virtual void VSlot063() {}
    virtual void VSlot064() {} virtual void VSlot065() {} virtual void VSlot066() {} virtual void VSlot067() {}
    virtual void VSlot068() {} virtual void VSlot069() {} virtual void VSlot070() {} virtual void VSlot071() {}
    virtual void VSlot072() {} virtual void VSlot073() {} virtual void VSlot074() {} virtual void VSlot075() {}
    virtual void VSlot076() {} virtual void VSlot077() {} virtual void VSlot078() {} virtual void VSlot079() {}
    virtual void VSlot080() {} virtual void VSlot081() {} virtual void VSlot082() {} virtual void VSlot083() {}
    virtual void VSlot084() {} virtual void VSlot085() {} virtual void VSlot086() {} virtual void VSlot087() {}
    virtual void VSlot088() {} virtual void VSlot089() {} virtual void VSlot090() {} virtual void VSlot091() {}
    virtual void VSlot092() {} virtual void VSlot093() {} virtual void VSlot094() {} virtual void VSlot095() {}
    virtual void VSlot096() {}
    virtual CAuroraObjectGroup* GetActiveGroup(int32_t nIndex) { return 0; } // slot 97 = 0x184
    virtual void VSlot098() {} virtual void VSlot099() {} virtual void VSlot100() {} virtual void VSlot101() {}
    virtual void VSlot102() {} virtual void VSlot103() {} virtual void VSlot104() {} virtual void VSlot105() {}
    virtual void VSlot106() {} virtual void VSlot107() {} virtual void VSlot108() {} virtual void VSlot109() {}
    virtual void VSlot110() {} virtual void VSlot111() {} virtual void VSlot112() {} virtual void VSlot113() {}
    virtual void VSlot114() {} virtual void VSlot115() {} virtual void VSlot116() {} virtual void VSlot117() {}
    virtual void VSlot118() {} virtual void VSlot119() {} virtual void VSlot120() {} virtual void VSlot121() {}
    virtual void VSlot122() {} virtual void VSlot123() {} virtual void VSlot124() {} virtual void VSlot125() {}
    virtual void VSlot126() {} virtual void VSlot127() {} virtual void VSlot128() {} virtual void VSlot129() {}
    virtual void VSlot130() {} virtual void VSlot131() {} virtual void VSlot132() {} virtual void VSlot133() {}
    virtual void VSlot134() {} virtual void VSlot135() {} virtual void VSlot136() {}
    virtual void OnGroupUpdate(int32_t nArg) {} // slot 137 = 0x224

    CAuroraPointerArray<CAuroraSafePtr*> m_arrSafePtrs; // 0x004
};

class CAuroraSafePtr {
public:
    CAuroraObject* m_pObject;

    CAuroraSafePtr(CAuroraObject* pObject) {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->m_arrSafePtrs.Add(this);
        }
    }

    ~CAuroraSafePtr() {
        if (m_pObject) {
            m_pObject->m_arrSafePtrs.Remove(this);
        }
    }
};

class CAuroraObjectGroup {
public:
    uint32_t m_nHeader;                              // 0x00
    CAuroraPointerArray<CAuroraSafePtr*> m_arrNodes; // 0x04
    CAuroraObject* m_pOwner;                         // 0x10

    int32_t UpdateNodes(int32_t nArg);
};

int32_t CAuroraObjectGroup::UpdateNodes(int32_t nArg) {
    CAuroraSafePtr ownerGuard(m_pOwner);

    for (int32_t i = m_arrNodes.m_nNum - 1; i >= 0; --i) {
        CAuroraObject* pObj = m_arrNodes.m_pElements[i]->m_pObject;
        if (pObj) {
            pObj->OnGroupUpdate(nArg);
        } else {
            delete m_arrNodes.m_pElements[i];
            m_arrNodes.RemoveAt(i);
        }
    }

    if (ownerGuard.m_pObject) {
        if (ownerGuard.m_pObject->GetActiveGroup(-1) != this) {
            return 0;
        }
        return 1;
    }
    return 0;
}
