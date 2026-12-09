// Function: je_crt_004af980
// Address:  0x004af980 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:23:11.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004af980
/*
 * Notes:
 * Subsystem: Scene / Visual Object Group Visibility Management (Aurora Engine runtime).
 * 
 * Role: `CVisualGroup::SetItemsVisible(int bVisible)` (`__thiscall`, 1 stack parameter) toggles the visibility state of every `CVisualItem` stored in the owning object's `CExoArrayList<CVisualItem*>` member.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `edi`): Owning scene/UI group container.
 * - `this+0x22c`: `CExoArrayList<CVisualItem*> m_aItems`:
 *   - `+0x22c`: `int m_nNum` (current element count)
 *   - `+0x230`: `int m_nAllocated` (allocated array capacity)
 *   - `+0x234`: `CVisualItem** m_pElements` (backing pointer array)
 * - `bVisible` (`[esp+0x14]` after callee-saved pushes, cached in `ebp`): Non-zero calls `Show()` (`0x458390`, sets item active flag at `+0x70` to `1` and registers its visual object); zero calls `Hide()` (`0x458370`, clears `+0x70` to `0` and invokes vfunc `+0x8` with `0` on the underlying gob at `+0x48`).
 * 
 * Algorithm & Side Effects:
 * 1. Caches `int nCount = m_aItems.m_nNum` into `ebx` before looping. If `nCount <= 0`, returns immediately without touching `ebp`.
 * 2. Loops `i` (`esi`) from `0` to `nCount - 1`. On each iteration, tests `bVisible`, indexes `m_aItems[i]` via `CExoArrayList::operator[]`, and calls either `Show()` or `Hide()`.
 * 3. Each `operator[]` access performs an inlined bounds check (`i < 0 || i >= m_nNum`), reporting an assertion failure through `g_pExoBase->m_pDebug->AssertFailure(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`0x6531f0`) if out of range, then dereferences `m_pElements[i]`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push ebp` / `pop ebp` inside the `nCount > 0` guard because `bVisible` is only loaded within the loop body, and preserves `nCount` in `ebx` across member calls while reloading `m_aItems.m_nNum` inside the inlined `operator[]` bounds check.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CVisualItem {
    void Hide();
    void Show();
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CVisualGroup {
public:
    unsigned char m_pad00[0x22c];
    CExoArrayList<CVisualItem*> m_aItems;

    void SetItemsVisible(int bVisible);
};

void CVisualGroup::SetItemsVisible(int bVisible) {
    int nCount = m_aItems.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        if (bVisible) {
            m_aItems[i]->Show();
        } else {
            m_aItems[i]->Hide();
        }
    }
}
