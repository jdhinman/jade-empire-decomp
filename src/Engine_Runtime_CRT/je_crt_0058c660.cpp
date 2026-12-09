// Function: je_crt_0058c660
// Address:  0x0058c660 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:17:13.092Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c660
/*
 * Notes:
 * Subsystem: GUI Row Group Alpha Fade Animation (`CGuiFadeGroup`, `CGuiListRow`, `CExoArrayList`).
 * 
 * Role: `CGuiFadeGroup::FadeRows(int bFadeIn, float fDelay)` (`__thiscall`, 2 stack parameters) queues a 0.1-second alpha fade-in (`0.0f -> 1.0f`) or fade-out (`1.0f -> 0.0f`) animation with delay `fDelay` on every row in the `CExoArrayList<CGuiListRow*>` member.
 * 
 * Parameters & Key Struct Offsets (`CGuiFadeGroup`):
 * - `this` (`ecx`, preserved in `edi`): Owning GUI fade group.
 *   - `+0x898`: `CExoArrayList<CGuiListRow*> m_aRows` (`m_nNum` at `+0x898`, `m_nAllocated` at `+0x89c`, `m_pElements` at `+0x8a0`).
 * - `CGuiListRow`: `CGuiFadeElement m_Fade` at `+0x54` (`AnimateAlpha(float fStart, float fEnd, float fDuration, float fDelay, int nCurve, int bReset)` at `0x52a640`).
 * - `bFadeIn` (`[esp+0x8]` after `push ecx`): Non-zero fades `0.0f -> 1.0f`; zero fades `1.0f -> 0.0f`.
 * - `fDelay` (`[esp+0x1c]` after shrink-wrapped `push ebp`, cached in `ebp`): Fade start delay.
 * 
 * Algorithm & Side Effects:
 * 1. Sets `(fStart, fEnd) = (0.0f, 1.0f)` if `bFadeIn != 0`, else `(1.0f, 0.0f)` (`0x3f800000` = `1.0f`).
 * 2. Caches `int nCount = m_aRows.m_nNum` in `ebx`; if `nCount <= 0`, returns immediately without pushing `ebp`.
 * 3. Loops `i` (`esi`) from `0` to `nCount - 1`, indexing `m_aRows[i]` (with inlined `exobase.h` line `0x72b` bounds assertion) and calling `m_aRows[i]->m_Fade.AnimateAlpha(fStart, fEnd, 0.1f, fDelay, 0, 1)` (`0x3dcccccd` = `0.1f`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates `fStart` via `push ecx`, reuses the dead `bFadeIn` parameter slot for `fEnd`, and shrink-wraps `push ebp` inside `nCount > 0`.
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

struct CGuiFadeElement {
    int m_nDummy;
    void AnimateAlpha(float fStart, float fEnd, float fDuration, float fDelay, int nCurve, int bReset);
};

struct CGuiListRow {
    unsigned char m_pad00[0x54];
    CGuiFadeElement m_Fade;
};

class CGuiFadeGroup {
public:
    unsigned char m_pad00[0x898];
    CExoArrayList<CGuiListRow*> m_aRows;

    void FadeRows(int bFadeIn, float fDelay);
};

void CGuiFadeGroup::FadeRows(int bFadeIn, float fDelay) {
    float fStart;
    float fEnd;
    if (bFadeIn) {
        fStart = 0.0f;
        fEnd = 1.0f;
    } else {
        fStart = 1.0f;
        fEnd = 0.0f;
    }

    int nCount = m_aRows.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        m_aRows[i]->m_Fade.AnimateAlpha(fStart, fEnd, 0.1f, fDelay, 0, 1);
    }
}
