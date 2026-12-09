// Function: je_crt_00503f60
// Address:  0x00503f60 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:05:39.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503f60
/*
 * Notes:
 * CancelTimersForObject (0x00503f60, 182 B) is a __cdecl free function (called from 0x00507710) that scans the global active timer list backwards for all entries bound to oidTarget, either moving deferred entries into the deferred list and stopping their sound emitter or releasing non-deferred entries immediately.
 * 
 * Parameters and layout:
 * - oidTarget (arg0): CObjectID passed by value (4 bytes; copy ctor/operator= checks this != &rhs).
 * - Global arrays: g_aActiveTimers (0x0076cac8, m_pElement at 0x0076cad0) and g_aDeferredTimers (0x0076cab0), both CExoArrayList<CTimerEntry*>.
 * - CTimerEntry fields: m_nState (+0x14), m_oidTarget (+0x18), m_bDeferred (+0x28), and embedded CSoundEmitter m_sound (+0x64).
 * - Callees: CExoDebug::WriteAssert (0x006531f0, exobase.h line 0x72b), CExoArrayList::Add (0x0049ff40), CExoArrayList::DelIndex (0x00471480), CSoundEmitter::Stop (0x00676460), and ReleaseTimerEntry (0x00503cd0).
 * 
 * Algorithm and edge cases:
 * - Iterates i = g_aActiveTimers.m_nNum - 1 down to 0 so removals via DelIndex(i) do not skip entries.
 * - For each entry where pTimer->GetTarget() == oidTarget: if m_bDeferred != 0 && m_nState < 5, appends pTimer to g_aDeferredTimers, deletes index i from g_aActiveTimers, and calls pTimer->m_sound.Stop(1); else if m_bDeferred == 0, calls ReleaseTimerEntry(pTimer, 0). Deferred entries with m_nState >= 5 are left untouched.
 * 
 * Compiler codegen:
 * - Binding g_aDeferredTimers.Add(const T&) to a separate local pDeferred = pTimer allocates the exact 8-byte stack frame (oid temp at [esp+0x10], pDeferred at [esp+0x14]) while keeping pTimer live in esi through lea ecx, [esi+0x64] across all 61 instructions.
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

struct CSoundEmitter {
    void Stop(int bImmediate);
};

struct CTimerEntry {
    uint8_t m_pad00[0x14];
    int m_nState;            // +0x14
    CObjectID m_oidTarget;   // +0x18
    uint8_t m_pad1C[0xC];
    int m_bDeferred;         // +0x28
    uint8_t m_pad2C[0x38];
    CSoundEmitter m_sound;   // +0x64

    CObjectID GetTarget() const { return m_oidTarget; }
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

    void Add(const T& elem);
    void DelIndex(int nIndex);
};

extern CExoArrayList<CTimerEntry*> g_aDeferredTimers;
extern CExoArrayList<CTimerEntry*> g_aActiveTimers;

extern void ReleaseTimerEntry(CTimerEntry* pTimer, int bFlag);

void CancelTimersForObject(CObjectID oidTarget) {
    for (int i = g_aActiveTimers.m_nNum - 1; i >= 0; --i) {
        CTimerEntry* pTimer = g_aActiveTimers[i];
        CTimerEntry* pDeferred = pTimer;
        if (pTimer->GetTarget() == oidTarget) {
            if (pTimer->m_bDeferred != 0 && pTimer->m_nState < 5) {
                g_aDeferredTimers.Add(pDeferred);
                g_aActiveTimers.DelIndex(i);
                pTimer->m_sound.Stop(1);
            } else if (pTimer->m_bDeferred == 0) {
                ReleaseTimerEntry(pTimer, 0);
            }
        }
    }
}
