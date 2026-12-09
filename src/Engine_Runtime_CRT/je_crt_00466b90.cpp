// Function: je_crt_00466b90
// Address:  0x00466b90 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:25:01.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466b90
/*
 * Notes:
 * CCombatDataRow::LoadFrom2DA (0x00466b90, 173 B) is a __thiscall row-deserializer invoked by game initialization and VM script helpers (0x00467660, 0x00492460) to populate nine typed fields of a combat/rules record from a C2DA row.
 * 
 * Parameters and layout:
 * - this (ecx): CCombatDataRow* with integer columns stored at +0x0C, +0x10, +0x14, +0x18, +0x28, +0x30, +0x34, +0x38, a CExoString (or CResRef) column at +0x1C, and an int32 m_bLoaded status flag at +0x40.
 * - p2DA (arg0): C2DA* table instance; nRow (arg1): zero-based row index.
 * - Callees: C2DA::GetIntEntry (0x006586a0) for columns 0..3 and 5..8, and C2DA::GetStringEntry (0x006583c0) for column 4.
 * 
 * Algorithm and edge cases:
 * - Returns immediately without modifying m_bLoaded if p2DA is null.
 * - Reads column 0 into m_nField0; if GetIntEntry fails (returns 0), clears m_bLoaded = 0 and returns early.
 * - Otherwise reads columns 1 through 8 unconditionally into their respective member offsets and sets m_bLoaded = 1.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) saves ebx only inside the p2DA != NULL branch, reuses zero eax to store m_bLoaded = 0 on the early return, and cycles lea eax/ecx/edx across the eight remaining column reads with zero stack frame (ret 0x8).
 */

#include "je_common.h"

struct C2DA {
    int GetStringEntry(int nRow, int nCol, CExoString* pOut);
    int GetIntEntry(int nRow, int nCol, int* pOut);
};

struct CCombatDataRow {
    uint8_t m_pad00[0xC];
    int m_nField0;           // +0x0C
    int m_nField1;           // +0x10
    int m_nField2;           // +0x14
    int m_nField3;           // +0x18
    CExoString m_sName;      // +0x1C
    uint8_t m_pad24[0x4];
    int m_nField5;           // +0x28
    uint8_t m_pad2C[0x4];
    int m_nField6;           // +0x30
    int m_nField7;           // +0x34
    int m_nField8;           // +0x38
    uint8_t m_pad3C[0x4];
    int m_bLoaded;           // +0x40

    void LoadFrom2DA(C2DA* p2DA, int nRow);
};

void CCombatDataRow::LoadFrom2DA(C2DA* p2DA, int nRow) {
    if (p2DA != 0) {
        if (!p2DA->GetIntEntry(nRow, 0, &m_nField0)) {
            m_bLoaded = 0;
            return;
        }
        p2DA->GetIntEntry(nRow, 1, &m_nField1);
        p2DA->GetIntEntry(nRow, 2, &m_nField2);
        p2DA->GetIntEntry(nRow, 3, &m_nField3);
        p2DA->GetStringEntry(nRow, 4, &m_sName);
        p2DA->GetIntEntry(nRow, 5, &m_nField5);
        p2DA->GetIntEntry(nRow, 6, &m_nField6);
        p2DA->GetIntEntry(nRow, 7, &m_nField7);
        p2DA->GetIntEntry(nRow, 8, &m_nField8);
        m_bLoaded = 1;
    }
}
