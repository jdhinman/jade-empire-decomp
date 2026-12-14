// Function: je_crt_00438300
// Address:  0x00438300 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:09.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438300
/*
 * Notes:
 * CGuiTable::GetEntryField (0x00438300, 22 bytes) looks up an entry by index in the embedded CGuiEntryArray at offset +0x128 and returns the 32-bit integer stored at offset +0x08 of the returned entry.
 * 
 * Parameters & Key Fields:
 * - this (CGuiTable*): GUI table/container holding embedded CGuiEntryArray m_Entries at offset +0x128.
 * - nIndex (int): Entry index forwarded to CGuiEntryArray::GetEntry (0x0058b6d0).
 * - SGuiTableEntry::m_nValue (+0x08, int): Field dereferenced from the returned entry pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Adjusts this += 0x128, calls GetEntry(nIndex) (0x0058b6d0), loads [eax+0x8], and returns via ret 4.
 * 
 * Compiler & Codegen Notes:
 * - 6-instruction leaf-like wrapper with zero local stack frame and no callee-saved registers.
 */

#include "je_common.h"

struct SGuiTableEntry {
    int m_nField00;
    int m_nField04;
    int m_nValue;
};

class CGuiEntryArray {
public:
    SGuiTableEntry* GetEntry(int nIndex);
};

class CGuiTable {
public:
    unsigned char m_pad00[0x128];
    CGuiEntryArray m_Entries;

    int GetEntryField(int nIndex);
};

int CGuiTable::GetEntryField(int nIndex) {
    return m_Entries.GetEntry(nIndex)->m_nValue;
}
