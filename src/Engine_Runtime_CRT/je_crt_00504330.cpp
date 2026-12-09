// Function: je_crt_00504330
// Address:  0x00504330 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:49:16.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00504330
/*
 * Notes:
 * DestroyActiveEffect transitions a non-null `CActiveEffect` to terminal state 6, unlinks it from both the global active-effects and pending-effects `CExoArrayList` tables if present, and destroys and frees the object.
 * 
 * Parameters and Data Structures:
 * - `pEffect` (cdecl stack arg 1, `[esp+0x8]`): `CActiveEffect*` instance to tear down; null pointers are ignored.
 * - `g_ActiveEffects` and `g_PendingEffects`: global `CExoArrayList<CActiveEffect*>` containers (`m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, `m_pElement` at `+0x08`) providing inline `Contains(T)` and out-of-line `Remove(const T&)`.
 * - `CActiveEffect`: defines `SetState(int)` and non-virtual `~CActiveEffect()`.
 * 
 * Algorithm and Side Effects:
 * 1. If `pEffect == 0`, returns immediately.
 * 2. Calls `pEffect->SetState(6)` to mark the effect terminated.
 * 3. Scans `g_ActiveEffects` via `Contains(pEffect)` (counting occurrences of `pEffect`); if non-zero, calls `g_ActiveEffects.Remove(pEffect)`.
 * 4. Repeats the identical `Contains` / `Remove` sequence against `g_PendingEffects`.
 * 5. Invokes `delete pEffect` (`~CActiveEffect()` followed by `operator delete`).
 * 
 * Compiler Notes:
 * Because `CExoArrayList<T>::Remove(const T&)` is defined in the same translation unit (from `exobase.h`) and never mutates `tElem`, MSVC 7.1 `/O2 /G7` performs interprocedural mod/ref analysis proving `pEffect` (`esi`) is unmodified across both `Remove(&pEffect)` calls, eliminating `[esp+0xc]` reloads and removing the redundant null check before `delete pEffect`.
 */

#include "je_common.h"

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    int Contains(T tElem) const {
        int nCount = 0;
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElement[i] == tElem) {
                nCount++;
            }
        }
        return nCount;
    }

    __declspec(noinline) void Remove(const T& tElem) {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElement[i] == tElem) {
                m_nNum--;
                return;
            }
        }
    }
};

struct CActiveEffect {
    ~CActiveEffect();
    void SetState(int nState);
};

extern CExoArrayList<CActiveEffect*> g_ActiveEffects;
extern CExoArrayList<CActiveEffect*> g_PendingEffects;

void DestroyActiveEffect(CActiveEffect* pEffect) {
    if (pEffect != 0) {
        pEffect->SetState(6);

        if (g_ActiveEffects.Contains(pEffect)) {
            g_ActiveEffects.Remove(pEffect);
        }

        if (g_PendingEffects.Contains(pEffect)) {
            g_PendingEffects.Remove(pEffect);
        }

        delete pEffect;
    }
}
