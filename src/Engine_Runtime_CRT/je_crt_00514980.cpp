// Function: je_crt_00514980
// Address:  0x00514980 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:14:11.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00514980
/*
 * Notes:
 * CGuiPanel::FadeAllWidgets iterates all 496-byte widget entries stored in the panel's `CExoArrayList<SWidgetEntry>` at offset `+0xA84` and starts an alpha fade animation on each widget's embedded `CAlphaFader` (`+0x54`) from `0 -> 1` (fade in) or `1 -> 0` (fade out).
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CGuiPanel*`, embedding `CExoArrayList<SWidgetEntry> m_Widgets` at offset `+0xA84` (`m_nNum` at `+0xA84`, `m_pElement` at `+0xA8C`).
 * - `SWidgetEntry`: 496-byte (`0x1F0`) widget struct containing `CAlphaFader m_Fader` at offset `+0x54`.
 * - `bFadeIn` (stack arg 1): non-zero to fade from `0.0f` to `1.0f`; zero to fade from `1.0f` to `0.0f`.
 * - `fDuration` (stack arg 2): fade duration in seconds (`ret 0x8`).
 * - `g_pExoBase`: global engine base singleton providing `m_pDebug->Assert` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Captures `nCount = m_Widgets.m_nNum` before the loop.
 * 2. For each index `i` in `0 .. nCount - 1`:
 *    - Sets `(fFrom, fTo)` to `(0.0f, 1.0f)` if `bFadeIn != 0`, else `(1.0f, 0.0f)`.
 *    - Bounds-checks `m_Widgets[i]` (asserting `../commoninclude\exobase.h` line `0x72B` on failure) and calls `m_Widgets[i].m_Fader.StartFade(fFrom, fTo, 0, fDuration, 0, 1)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` allocates an 8-byte stack frame for `fFrom`/`fTo`, hoists `fld 0.0f` above the `bFadeIn` branch to store into either `[esp+0x14]` or `[esp+0x10]` alongside immediate `0x3F800000` (`1.0f`), and strength-reduces the element byte offset `edi += 0x1F0`.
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
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CAlphaFader {
    void StartFade(float fFrom, float fTo, int nDelay, float fDuration, int nEaseMode, int bActive);
};

struct SWidgetEntry {
    uint8_t m_pad00[0x54];
    CAlphaFader m_Fader;
    uint8_t m_pad55[0x19B];
};

struct CGuiPanel {
    uint8_t m_pad00[0xA84];
    CExoArrayList<SWidgetEntry> m_Widgets;

    void FadeAllWidgets(int bFadeIn, float fDuration);
};

void CGuiPanel::FadeAllWidgets(int bFadeIn, float fDuration) {
    int nCount = m_Widgets.m_nNum;
    for (int i = 0; i < nCount; i++) {
        float fFrom;
        float fTo;
        if (bFadeIn != 0) {
            fFrom = 0.0f;
            fTo = 1.0f;
        } else {
            fFrom = 1.0f;
            fTo = 0.0f;
        }
        m_Widgets[i].m_Fader.StartFade(fFrom, fTo, 0, fDuration, 0, 1);
    }
}
