// Function: je_crt_00503130
// Address:  0x00503130 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:46:29.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503130
/*
 * Notes:
 * CEffectDispatcher::DispatchPendingEffects iterates an embedded `CExoArrayList<CEffectEntry*>` and applies each active entry's three parameters to the globally resolved target object (`tag 0x1068`) when that target is eligible.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CEffectDispatcher*` starting with `CExoArrayList<CEffectEntry*> m_Entries` at offset `+0x00` (`m_nNum` at `+0x00`, `m_pElement` at `+0x08`).
 * - `nUnused` (stack arg 1): unused 4-byte parameter (`ret 0x4`).
 * - `CEffectEntry`: holds `int m_nParam1` at `+0x10`, `int m_nParam2` at `+0x14`, and `int m_nParam3` at `+0x18`.
 * - `g_pClientApp`: global singleton pointing to `CWorldState*` at `+0xA0`, which points to `CObjectLookup*` at `+0x124` (virtual `GetTargetByTag(int)` at vtable `+0x90`, slot 36).
 * - `CScriptTarget`: stores status flags `m_bFlagA` at `+0x18` and `m_bFlagB` at `+0x1C`, with `ApplyEffectParams(int, int, int)`.
 * 
 * Algorithm and Side Effects:
 * 1. Loops `i` from `0` while `i < m_Entries.m_nNum`, fetching `pEntry = m_Entries[i]` (inlined bounds check asserting line `0x72B` of `exobase.h`).
 * 2. Skips entries where `pEntry->m_nParam1 == 0`.
 * 3. Resolves `pTarget = g_pClientApp->m_pWorldState->m_pObjectLookup->GetTargetByTag(0x1068)`.
 * 4. When `pTarget != 0` and `(pTarget->m_bFlagA != 0 || pTarget->m_bFlagB == 0)`, invokes `pTarget->ApplyEffectParams(pEntry->m_nParam1, pEntry->m_nParam2, pEntry->m_nParam3)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` lazily pushes `edi` inside the `m_nNum > 0` guard to hold `pEntry`, reloads `m_Entries.m_nNum` at the end of each iteration, and increments the index with `add esi, 0x1`.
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

struct CScriptTarget {
    uint8_t m_pad00[0x18];
    int m_bFlagA;
    int m_bFlagB;

    void ApplyEffectParams(int nParam1, int nParam2, int nParam3);
};

struct CObjectLookup {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual CScriptTarget* GetTargetByTag(int nTagID); // +0x90 (slot 36)
};

struct CWorldState {
    uint8_t m_pad00[0x124];
    CObjectLookup* m_pObjectLookup;
};

struct CClientApp {
    uint8_t m_pad00[0xA0];
    CWorldState* m_pWorldState;
};

extern CClientApp* g_pClientApp;

struct CEffectEntry {
    uint8_t m_pad00[0x10];
    int m_nParam1;
    int m_nParam2;
    int m_nParam3;
};

struct CEffectDispatcher {
    CExoArrayList<CEffectEntry*> m_Entries;

    void DispatchPendingEffects(int nUnused);
};

void CEffectDispatcher::DispatchPendingEffects(int nUnused) {
    for (int i = 0; i < m_Entries.m_nNum; i++) {
        CEffectEntry* pEntry = m_Entries[i];
        if (pEntry->m_nParam1 != 0) {
            CScriptTarget* pTarget = g_pClientApp->m_pWorldState->m_pObjectLookup->GetTargetByTag(0x1068);
            if (pTarget != 0 && (pTarget->m_bFlagA != 0 || pTarget->m_bFlagB == 0)) {
                pTarget->ApplyEffectParams(pEntry->m_nParam1, pEntry->m_nParam2, pEntry->m_nParam3);
            }
        }
    }
}
