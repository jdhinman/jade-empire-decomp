// Function: je_crt_0058ba60
// Address:  0x0058ba60 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:16:50.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ba60
/*
 * Notes:
 * Subsystem: Active Effect List Management (`CEffectList`, `CActiveEffect`, `CExoArrayList`).
 * 
 * Role: `CEffectList::RemoveEffects(int nType, int nSubType, int nParam, int bRemoveAll)` (`__thiscall`, 4 stack parameters) removes either all active effects matching `(nType, nSubType)` (freeing each element and deleting its array slot) when `bRemoveAll != 0`, or delegates removal of the first match to `RemoveAt(nIdx, nParam)` when `bRemoveAll == 0`.
 * 
 * Parameters & Key Struct Offsets (`CEffectList`):
 * - `this` (`ecx`, preserved in `edi`): `CEffectList` containing `CExoArrayList<CActiveEffect*> m_aEffects` at `+0x0` (`m_nNum` at `+0x0`, `m_pElements` at `+0x8`, `DelIndex(int)` at `0x57ebe0`).
 * - `nType` (`ebp`), `nSubType` (`ebx`): Identifiers forwarded to `FindEffectIndex(int, int)` (`0x58b630`).
 * - `nParam` (`[esp+0x1c]`): Extra argument passed to `RemoveAt(int, int)` (`0x58b720`).
 * - `bRemoveAll` (`[esp+0x20]`): Non-zero removes every match in a loop; zero removes at most one via `RemoveAt`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `nIdx = FindEffectIndex(nType, nSubType)` (`esi`).
 * 2. If `bRemoveAll != 0`: loops while `nIdx != -1`; if `nIdx < m_aEffects.m_nNum`, calls `delete m_aEffects[nIdx]` (`operator delete` at `0x6b2306`, emitting the remaining `nIdx < 0` bounds assert at `../commoninclude\exobase.h` line `0x72b`) and `m_aEffects.DelIndex(nIdx)`, then re-queries `FindEffectIndex(nType, nSubType)`.
 * 3. Else if `nIdx != -1`: calls `RemoveAt(nIdx, nParam)`.
 * 
 * Compiler Codegen Notes:
 * Because `if (nIdx < m_aEffects.m_nNum)` precedes `m_aEffects[nIdx]`, MSVC 7.1 `/O2` eliminates the redundant upper-bound check inside `operator[]` and retains only `test esi, esi; jge` for the lower-bound assertion.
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

    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CActiveEffect {
    int m_nDummy;
};

class CEffectList {
public:
    CExoArrayList<CActiveEffect*> m_aEffects;

    int FindEffectIndex(int nType, int nSubType);
    void RemoveAt(int nIndex, int nParam);
    void RemoveEffects(int nType, int nSubType, int nParam, int bRemoveAll);
};

void CEffectList::RemoveEffects(int nType, int nSubType, int nParam, int bRemoveAll) {
    int nIdx = FindEffectIndex(nType, nSubType);
    if (bRemoveAll) {
        while (nIdx != -1) {
            if (nIdx < m_aEffects.m_nNum) {
                delete m_aEffects[nIdx];
                m_aEffects.DelIndex(nIdx);
            }
            nIdx = FindEffectIndex(nType, nSubType);
        }
    } else {
        if (nIdx != -1) {
            RemoveAt(nIdx, nParam);
        }
    }
}
