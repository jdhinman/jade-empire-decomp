// Function: je_ui_0043f650
// Address:  0x0043f650 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:24:23.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f650
/*
 * Notes:
 * CCombatStyleTable::GetStyleRowData (0x0043f650, 173 B, UI_GUI_Menus.cpp) reads four columns from 2DA table 0x8A (138) for a given row index, populating caller-supplied output pointers and applying fallback defaults whenever optional numeric columns are blank or missing.
 * 
 * Parameters and layout:
 * - nRow (arg0): zero-based 2DA row index.
 * - pNameOut (arg1): CExoString* receiving column 0 via C2DA's embedded virtual interface at +0x1C (slot 3, vtable +0x0C).
 * - pfMinValue (arg2): float* receiving column 1 via C2DA::GetFloatEntry (0x00658410); defaults to 1.0f (0x3f800000) on lookup failure.
 * - pfMaxValue (arg3): float* receiving column 2 via C2DA::GetFloatEntry (0x00658410); defaults to -1.0f (0xbf800000) on lookup failure.
 * - pnTypeOut (arg4): int* receiving column 3 via C2DA::GetIntEntry (0x00658500); defaults to -1 (0xffffffff) on lookup failure.
 * - Global g_pGameApp (0x0076c928) -> m_pRules (+0x00) -> Get2DA(0x8A) (0x0065e030).
 * 
 * Compiler codegen:
 * - Repeating g_pGameApp->m_pRules->Get2DA(0x8A) inline for all four accesses matches MSVC 7.1's exact virtual-vs-nonvirtual argument evaluation order (evaluating this before args for the virtual col-0 call, and pushing col/row/out args before Get2DA(0x8A) for non-virtual calls 1..3), as well as the eax/ecx/edx/eax scratch-register cycle with zero stack frame (ret 0x14).
 */

#include "je_common.h"

struct C2DAVirtualTable {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual int GetStringEntry(int nRow, int nCol, CExoString* pOut);
};

struct C2DA {
    uint8_t m_pad00[0x1C];
    C2DAVirtualTable m_table; // +0x1C

    int GetFloatEntry(int nRow, int nCol, float* pOut);
    int GetIntEntry(int nRow, int nCol, int* pOut);
};

struct CRules2DAManager {
    C2DA* Get2DA(int nTableId);
};

struct CGameApp {
    CRules2DAManager* m_pRules; // +0x00
};

extern CGameApp* g_pGameApp;

struct CCombatStyleTable {
    void GetStyleRowData(int nRow, CExoString* pNameOut, float* pfMinValue, float* pfMaxValue, int* pnTypeOut);
};

void CCombatStyleTable::GetStyleRowData(int nRow, CExoString* pNameOut, float* pfMinValue, float* pfMaxValue, int* pnTypeOut) {
    g_pGameApp->m_pRules->Get2DA(0x8A)->m_table.GetStringEntry(nRow, 0, pNameOut);

    if (!g_pGameApp->m_pRules->Get2DA(0x8A)->GetFloatEntry(nRow, 1, pfMinValue)) {
        *pfMinValue = 1.0f;
    }

    if (!g_pGameApp->m_pRules->Get2DA(0x8A)->GetFloatEntry(nRow, 2, pfMaxValue)) {
        *pfMaxValue = -1.0f;
    }

    if (!g_pGameApp->m_pRules->Get2DA(0x8A)->GetIntEntry(nRow, 3, pnTypeOut)) {
        *pnTypeOut = -1;
    }
}
