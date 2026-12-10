// Function: je_crt_004e3490
// Address:  0x004e3490 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:43:43.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3490
/*
 * Notes:
 * CVisualEffectTracker::CountActiveEffects (VA 0x004e3490, 103 bytes, Engine_Runtime_CRT.cpp) traverses a bounds-checked list of visual effect entries and increments caller-provided counters for active primary and secondary effects.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): `CVisualEffectTracker` with embedded `CActiveEffectList m_effects` at +0x38 (`m_nNum` at +0x38, `m_nAlloc` at +0x3C, `m_pElements` at +0x40).
 * - `pnPrimaryCount` (stack +0x04, EBP): Output counter incremented when `pEntry->m_pDescriptor->m_bIsPrimaryType != 0`.
 * - `pnSecondaryCount` (stack +0x08, EBX, `ret 0x8`): Output counter incremented when `m_bIsPrimaryType == 0`.
 * - `CActiveEffectEntry`: `m_pDescriptor` (+0x04) pointing to `CEffectDescriptor` (`m_bIsPrimaryType` at +0x00), and `m_bActive` (+0x18).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_effects.m_nNum - 1`, bounds-checking via `operator[]` (`CExoDebug::Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` at 0x6531f0).
 * 2. Skips null entries or entries with `m_bActive == 0`.
 * 3. Increments `*pnPrimaryCount` if `pEntry->m_pDescriptor->m_bIsPrimaryType != 0`, else `*pnSecondaryCount`.
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 defers `push ebx`/`push ebp` inside the `m_nNum > 0` guard so empty effect lists avoid callee-saved register spills. Useful for VFX budget/cap mods.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CEffectDescriptor {
    int m_bIsPrimaryType;
};

struct CActiveEffectEntry {
    unsigned char m_pad00[0x04];
    CEffectDescriptor* m_pDescriptor;
    unsigned char m_pad08[0x10];
    int m_bActive;
};

class CActiveEffectList {
public:
    int m_nNum;
    int m_nAlloc;
    CActiveEffectEntry** m_pElements;

    CActiveEffectEntry* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CVisualEffectTracker {
public:
    unsigned char m_pad00[0x38];
    CActiveEffectList m_effects;

    void CountActiveEffects(int* pnPrimaryCount, int* pnSecondaryCount);
};

void CVisualEffectTracker::CountActiveEffects(int* pnPrimaryCount, int* pnSecondaryCount) {
    for (int i = 0; i < m_effects.m_nNum; i++) {
        CActiveEffectEntry* pEntry = m_effects[i];
        if (pEntry && pEntry->m_bActive) {
            if (pEntry->m_pDescriptor->m_bIsPrimaryType) {
                (*pnPrimaryCount)++;
            } else {
                (*pnSecondaryCount)++;
            }
        }
    }
}
