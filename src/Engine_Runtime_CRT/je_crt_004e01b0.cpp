// Function: je_crt_004e01b0
// Address:  0x004e01b0 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:07:26.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e01b0
/*
 * Notes:
 * CEffectList::FindEffect (0x004e01b0, 199 bytes) linearly searches an object's active game-effect array for the first CGameEffect matching a given effect type and optional parameter value.
 * 
 * Parameters & Key Offsets:
 * - Takes int nEffectType (compared against 16-bit unsigned CGameEffect::m_nType at +0x08) and int nParam (wildcard -1 matches any parameter; otherwise compared against int CGameEffect::m_nParam at +0xd8).
 * - CEffectList embeds CExoArrayList<CGameEffect*> m_aEffects at +0x10 (int m_nNum at +0x10, int m_nArraySize at +0x14, CGameEffect** m_pElement at +0x18).
 * - CExoArrayList::operator[] bounds-checks each index and calls g_pExoBase->m_pDebug (+0x08)->WriteAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) (0x006531f0) on out-of-range access.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes CGameEffect* pResult = 0 and iterates i = 0 .. m_aEffects.m_nNum - 1.
 * 2. For each element, tests `m_aEffects[i]->m_nType == nEffectType` and `(nParam == -1 || m_aEffects[i]->m_nParam == nParam)`.
 * 3. On the first match, assigns `pResult = m_aEffects[i]` and breaks out of the loop, returning pResult (or null if no match exists). Read-only with no state mutations.
 * 
 * Codegen Notes:
 * Initializing `CGameEffect* pResult = 0;` before the loop and assigning `pResult = m_aEffects[i]; break;` (rather than early `return`) places `xor eax, eax` ahead of the loop-entry `jle` guard and lets MSVC 7.1 shrink-wrap `push ebx; push ebp` inside the non-empty path, matching all 70 instructions under `/G7`.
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

struct CGameEffect {
    uint8_t m_pad00[0x08];
    uint16_t m_nType; // +0x08
    uint8_t m_pad0A[0xCE];
    int m_nParam;     // +0xD8
};

class CEffectList {
public:
    uint8_t m_pad00[0x10];
    CExoArrayList<CGameEffect*> m_aEffects; // +0x10

    CGameEffect* FindEffect(int nEffectType, int nParam);
};

CGameEffect* CEffectList::FindEffect(int nEffectType, int nParam) {
    CGameEffect* pResult = 0;
    for (int i = 0; i < m_aEffects.m_nNum; ++i) {
        if (m_aEffects[i]->m_nType == nEffectType &&
            (nParam == -1 || m_aEffects[i]->m_nParam == nParam)) {
            pResult = m_aEffects[i];
            break;
        }
    }
    return pResult;
}
