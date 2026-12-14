// Function: je_game_0044cef0
// Address:  0x0044cef0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:38.471Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cef0
/*
 * Notes:
 * CGuiListEntry::CGuiListEntry (0x0044cef0, 19 bytes) constructs a GUI list entry by default-constructing its embedded CExoString member at offset +0x00 and initializing its integer entry ID at offset +0x0c to -1.
 * 
 * Parameters & Key Fields:
 * - this (CGuiListEntry*): GUI list item struct containing:
 *   - m_sLabel (+0x00): Embedded CExoString default-constructed via 0x00653480.
 *   - m_nEntryId (+0x0c, int): Initialized to -1 (0xffffffff).
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in esi, invokes CExoString::CExoString() (0x00653480) on offset +0x00, writes -1 to [esi+0xc], and returns this in eax.
 * 
 * Compiler & Codegen Notes:
 * - Standard MSVC 7.1 constructor (6 instructions, zero stack frame, esi preserved) with no EH frame because m_sLabel is the only subobject with a constructor and no subsequent throwing calls occur.
 */

#include "je_common.h"

struct CExoStringObj {
    char* m_sString;
    unsigned int m_nBufferLength;
    CExoStringObj();
};

class CGuiListEntry {
public:
    CExoStringObj m_sLabel;
    int m_nPad08;
    int m_nEntryId;

    CGuiListEntry();
};

CGuiListEntry::CGuiListEntry() {
    m_nEntryId = -1;
}
