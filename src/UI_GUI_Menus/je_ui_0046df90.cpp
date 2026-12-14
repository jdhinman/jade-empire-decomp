// Function: je_ui_0046df90
// Address:  0x0046df90 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:12:35.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046df90
/*
 * Notes:
 * CGuiEntryTable::IsEntryEnabled checks whether the 32-bit flag at offset +0x14 of the nIndex-th 48-byte (0x30) table entry is non-zero.
 * 
 * Subsystem & Parameters:
 * - Part of the GUI / interface table subsystem (__thiscall, cleans 4 bytes via ret 0x4).
 * - Takes int nIndex ([esp+0x4]); returns int (1 if non-zero, 0 otherwise).
 * 
 * Key Struct Layout & Offsets:
 * - CGuiEntryTable::m_pEntries (SGuiListEntry*) resides at +0x00.
 * - Each SGuiListEntry is 0x30 (48) bytes, with int m_bEnabled at +0x14.
 * 
 * Algorithm & Side Effects:
 * - Computes byte offset nIndex * 48 via lea edx, [eax+eax*2]; shl edx, 4, compares [m_pEntries + offset + 0x14] against 0, and returns the boolean result in eax via setne al.
 * - Pure read-only predicate with no bounds check or side effects.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), indexing a 48-byte struct array and returning m_bEnabled != 0 emits lea/shl strength reduction, xor eax, eax before cmp [edx+ecx+0x14], eax, and setne al, matching all 8 instructions identically.
 */

struct SGuiListEntry {
    unsigned char m_pad00[0x14];
    int m_bEnabled;
    unsigned char m_pad18[0x18];
};

class CGuiEntryTable {
public:
    SGuiListEntry* m_pEntries;

    int IsEntryEnabled(int nIndex);
};

int CGuiEntryTable::IsEntryEnabled(int nIndex)
{
    if (m_pEntries[nIndex].m_bEnabled)
    {
        return 1;
    }
    return 0;
}
