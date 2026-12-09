// Function: je_crt_00526240
// Address:  0x00526240 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:19:05.131Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526240
/*
 * Notes:
 * CGuiBrowserPanel::OnNextItem (0x00526240, 171 B) is a __thiscall UI callback handler in the Aurora GUI subsystem that advances a browser or journal panel to the next entry with wrap-around when triggered by a confirm/click action.
 * 
 * Parameters and layout:
 * - this (ecx): CGuiBrowserPanel* containing m_nCurrentIndex (int32 at +0xA14), m_aTitles (CExoArrayList<CExoString> at +0xA18, with m_nNum at +0xA18), and m_aDescs (CExoArrayList<CExoString> at +0xA24).
 * - nUnused (arg0, ignored), nAction (arg1): only processes input when nAction == 1.
 * 
 * Algorithm and edge cases:
 * - If m_nCurrentIndex currently equals m_aTitles.m_nNum (sentinel past-the-end state), it resets m_nCurrentIndex to -1 before incrementing so that ++m_nCurrentIndex lands on 0.
 * - After incrementing m_nCurrentIndex, if it reaches m_aTitles.m_nNum, it wraps m_nCurrentIndex back to 0 and—provided m_aTitles.m_nNum > 0—updates the view via DisplayEntry(m_aTitles[m_nCurrentIndex].CStr(), m_aDescs[0].CStr()).
 * - Otherwise, when 0 <= m_nCurrentIndex < m_aTitles.m_nNum, it calls DisplayEntry(m_aTitles[m_nCurrentIndex].CStr(), m_aDescs[m_nCurrentIndex].CStr()). Empty lists safely skip DisplayEntry.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) tail-merges both branches after indexing m_aDescs into a single shared path calling CStr() on the description string, indexing m_aTitles[m_nCurrentIndex], calling CStr() on the title string, and invoking DisplayEntry(szTitle, szDesc) with zero local stack frame (ret 0x8).
 */

#include "je_common.h"

struct CExoStringObj {
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr();
};

struct CExoStringArray {
    int m_nNum;                // +0x00
    int m_nArraySize;          // +0x04
    CExoStringObj* m_pElement; // +0x08

    CExoStringObj& operator[](int nIndex);
};

struct CGuiBrowserPanel {
    uint8_t m_pad00[0xA14];
    int m_nCurrentIndex;      // +0xA14
    CExoStringArray m_aTitles; // +0xA18
    CExoStringArray m_aDescs;  // +0xA24

    void DisplayEntry(const char* szTitle, const char* szDesc);
    void OnNextItem(int nUnused, int nAction);
};

void CGuiBrowserPanel::OnNextItem(int nUnused, int nAction) {
    (void)nUnused;
    if (nAction == 1) {
        if (m_nCurrentIndex == m_aTitles.m_nNum) {
            m_nCurrentIndex = -1;
        }
        ++m_nCurrentIndex;
        if (m_nCurrentIndex == m_aTitles.m_nNum) {
            m_nCurrentIndex = 0;
            if (m_aTitles.m_nNum > 0) {
                DisplayEntry(m_aTitles[m_nCurrentIndex].CStr(), m_aDescs[0].CStr());
            }
        } else if (m_nCurrentIndex >= 0 && m_nCurrentIndex < m_aTitles.m_nNum) {
            DisplayEntry(m_aTitles[m_nCurrentIndex].CStr(), m_aDescs[m_nCurrentIndex].CStr());
        }
    }
}
