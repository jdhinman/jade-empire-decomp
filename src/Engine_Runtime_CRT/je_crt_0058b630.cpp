// Function: je_crt_0058b630
// Address:  0x0058b630 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:13:43.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b630
/*
 * Notes:
 * Subsystem: Active Effect List Lookup (`CEffectList`, `CActiveEffect`, `CExoArrayList`).
 * 
 * Role: `CEffectList::FindEffectIndex(short nType, int nSubType)` (`__thiscall`, 2 stack parameters) linearly searches the `CExoArrayList<CActiveEffect*>` for the first active effect matching both `m_nType == nType` and `m_nSubType == nSubType`, returning its zero-based array index or `-1` if not found.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CEffectList` wrapping `CExoArrayList<CActiveEffect*> m_aEffects` at `+0x0` (`m_nNum` at `+0x0`, `m_nAllocated` at `+0x4`, `m_pElements` at `+0x8`).
 * - `CActiveEffect`: `short m_nType` at `+0x0`, `int m_nSubType` at `+0x8`.
 * - `nType` (`[esp+0x14]` after callee-saved pushes, cached in `bp`), `nSubType` (`[esp+0x14]` before `push ebp`, cached in `ebx`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `int nResult = -1` (`or ecx, 0xffffffff`). If `m_aEffects.m_nNum <= 0`, skips the loop and returns `-1` via `mov eax, ecx`.
 * 2. Loops `i` (`esi`) from `0` while `i < m_aEffects.m_nNum`, indexing `m_aEffects[i]` via `CExoArrayList::operator[]` (each access performs the inlined bounds check against `../commoninclude\exobase.h` line `0x72b`).
 * 3. If `m_aEffects[i]->m_nType == nType && m_aEffects[i]->m_nSubType == nSubType`, assigns `nResult = i`, breaks out of the loop, and returns `nResult`.
 * 
 * Compiler Codegen Notes:
 * Using `int nResult = -1;` with `nResult = i; break;` (instead of an early `return i;`) allows MSVC 7.1 `/O2` to shrink-wrap `push ebx; push ebp` inside `m_aEffects.m_nNum > 0`, emit the 2-byte alignment `mov edi, edi` before the loop head, and generate distinct epilogues for the empty-array, not-found, and matched paths.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CActiveEffect {
    short m_nType;
    unsigned char m_pad02[0x6];
    int m_nSubType;
};

class CEffectList {
public:
    CExoArrayList<CActiveEffect*> m_aEffects;

    int FindEffectIndex(short nType, int nSubType);
};

int CEffectList::FindEffectIndex(short nType, int nSubType) {
    int nResult = -1;
    for (int i = 0; i < m_aEffects.m_nNum; ++i) {
        if (m_aEffects[i]->m_nType == nType && m_aEffects[i]->m_nSubType == nSubType) {
            nResult = i;
            break;
        }
    }
    return nResult;
}
