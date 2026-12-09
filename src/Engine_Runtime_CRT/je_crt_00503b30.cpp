// Function: je_crt_00503b30
// Address:  0x00503b30 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:49:33.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503b30
/*
 * Notes:
 * UpdateTimersForObject (0x00503b30, 195 bytes) is a free function in the engine's object-attached timer/effect subsystem that notifies all active and deferred timer entries bound to a given game object whenever that object's position or transform changes.
 * 
 * Parameters & Key Offsets:
 * - Takes CObjectID oidTarget by value (4-byte wrapper with self-assignment guard in its copy constructor).
 * - Iterates two global CExoArrayList<CTimerEntry*> containers: g_aActiveTimers (0x0076cac8 m_nNum / 0x0076cad0 m_pElement) and g_aDeferredTimers (0x0076cab0 m_nNum / 0x0076cab8 m_pElement).
 * - Reads CTimerEntry::m_oidTarget at +0x18 via inline GetTarget().
 * - Uses CExoArrayList::operator[], which invokes g_pExoBase->m_pDebug (+0x08)->WriteAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) (0x006531f0) on out-of-bounds indices.
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 to g_aActiveTimers.m_nNum - 1; for each entry whose GetTarget() == oidTarget, calls CTimerEntry::UpdateTargetTransform() (0x00503730), which detaches stale spatial state and refreshes the entry against the target object.
 * 2. Repeats the exact scan over g_aDeferredTimers (0 to g_aDeferredTimers.m_nNum - 1), invoking UpdateTargetTransform() on every matching deferred entry.
 * 3. Re-reads m_nNum on every loop iteration in case UpdateTargetTransform() mutates the list.
 * 
 * Codegen Notes:
 * Returning CObjectID by value from GetTarget() with the `if (this != &rhs)` copy constructor reproduces the exact temporary stack slot (`push ecx`), pre-loop `mov edi, [esp+0xc]`, and `cmp edx, eax; je` self-copy check in both loops, with `/G7` emitting `add esi, 1`.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_id;

    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
    CObjectID& operator=(const CObjectID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
        return *this;
    }
    int operator==(const CObjectID& rhs) const {
        return m_id == rhs.m_id;
    }
};

struct CTimerEntry {
    uint8_t m_pad00[0x18];
    CObjectID m_oidTarget; // +0x18

    CObjectID GetTarget() const { return m_oidTarget; }
    void UpdateTargetTransform();
};

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

extern CExoArrayList<CTimerEntry*> g_aActiveTimers;
extern CExoArrayList<CTimerEntry*> g_aDeferredTimers;

void UpdateTimersForObject(CObjectID oidTarget) {
    for (int i = 0; i < g_aActiveTimers.m_nNum; ++i) {
        CTimerEntry* pTimer = g_aActiveTimers[i];
        if (pTimer->GetTarget() == oidTarget) {
            pTimer->UpdateTargetTransform();
        }
    }

    for (int i = 0; i < g_aDeferredTimers.m_nNum; ++i) {
        CTimerEntry* pTimer = g_aDeferredTimers[i];
        if (pTimer->GetTarget() == oidTarget) {
            pTimer->UpdateTargetTransform();
        }
    }
}
