// Function: je_crt_00502e30
// Address:  0x00502e30 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:45:03.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502e30
/*
 * Notes:
 * FindActiveEffect linearly searches the global `CExoArrayList<CActiveEffect*>` for an active effect matching the specified target object ID and effect type, optionally skipping effects in states 5 or 6.
 * 
 * Parameters and Data Structures:
 * - `targetID` (cdecl stack arg 1, `[esp+0x18]`): `CObjectID` passed by value (4-byte handle wrapper whose copy constructor guards `if (this != &rhs)`).
 * - `nEffectType` (cdecl stack arg 2, `[esp+0x1C]`): integer effect type identifier compared against `pEffect->m_nEffectType` (`+0x0C`).
 * - `bExcludeInactive` (cdecl stack arg 3, `[esp+0x20]`): non-zero flag to reject effects whose `m_nState` (`+0x14`) equals `5` or `6`.
 * - `g_ActiveEffects`: global `CExoArrayList<CActiveEffect*>` (`m_nNum` at `+0x00`, `m_pElement` at `+0x08`).
 * - `CActiveEffect`: stores `int m_nEffectType` at `+0x0C`, `int m_nState` at `+0x14`, and `CObjectID m_TargetID` at `+0x18` (returned by value via `GetTargetID()`).
 * 
 * Algorithm and Side Effects:
 * 1. Loops `i` from `0` while `i < g_ActiveEffects.m_nNum`, accessing `g_ActiveEffects[i]` (with inlined `CExoArrayList::operator[]` bounds check asserting line `0x72B` of `exobase.h`).
 * 2. Checks `pEffect->GetTargetID() == targetID && pEffect->m_nEffectType == nEffectType`.
 * 3. If `!bExcludeInactive || (pEffect->m_nState != 5 && pEffect->m_nState != 6)`, returns `pEffect`.
 * 4. Returns `0` (null) if no matching effect is found.
 * 
 * Compiler Notes:
 * Returning `CObjectID` by value from inline `GetTargetID()` causes MSVC 7.1 `/O2 /G7` to allocate the 4-byte temporary slot (`push ecx` at `[esp+0x10]`), emit the inlined copy-constructor self-check (`lea ebp, [esp+0x10]; cmp ebp, ecx; je`), and hold the copied ID in `edi`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_nID;
    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
    bool operator==(const CObjectID& rhs) const {
        return m_nID == rhs.m_nID;
    }
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CActiveEffect {
    uint8_t m_pad00[0x0C];
    int m_nEffectType;    // +0x0C
    uint8_t m_pad10[0x04];
    int m_nState;         // +0x14
    CObjectID m_TargetID; // +0x18

    CObjectID GetTargetID() const {
        return m_TargetID;
    }
};

extern CExoArrayList<CActiveEffect*> g_ActiveEffects;

CActiveEffect* FindActiveEffect(CObjectID targetID, int nEffectType, int bExcludeInactive) {
    for (int i = 0; i < g_ActiveEffects.m_nNum; i++) {
        CActiveEffect* pEffect = g_ActiveEffects[i];
        if (pEffect->GetTargetID() == targetID && pEffect->m_nEffectType == nEffectType) {
            if (!bExcludeInactive || (pEffect->m_nState != 5 && pEffect->m_nState != 6)) {
                return pEffect;
            }
        }
    }
    return 0;
}
