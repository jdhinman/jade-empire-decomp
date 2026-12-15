// Function: je_crt_0065d460
// Address:  0x0065d460 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:33:17.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065d460
/*
 * Notes:
 * CAuroraGlyphLookup::FindEntry (Engine_Runtime_CRT.cpp, 0x0065d460) performs a linear lookup of a 16-bit key code in a parallel key/entry table and returns a pointer to the corresponding 12-byte table entry, falling back to index 100 on miss.
 * 
 * Parameters & Key Fields (this in ECX, 1 stack arg, ret 0x4):
 * - wKeyCode (uint16_t, [esp+0x4] on entry): 16-bit key/character code to locate.
 * - +0x18 (int m_nEntryCount): number of active entries in the parallel arrays.
 * - +0x1C (uint16_t* m_pKeyCodes): contiguous array of 16-bit key codes.
 * - +0x20 (CGlyphTableEntry* m_pEntries): contiguous array of 12-byte (3-DWORD) entries; index 100 (offset +0x4B0) serves as the default/sentinel fallback entry.
 * 
 * Algorithm & Side Effects:
 * If m_nEntryCount > 0, scans m_pKeyCodes[0..m_nEntryCount-1] for the first element equal to wKeyCode. On match at index i, returns &m_pEntries[i] (m_pEntries + i * 12). If the table is empty (m_nEntryCount <= 0) or no key matches, returns &m_pEntries[100] (m_pEntries + 0x4B0). Read-only; no state is mutated.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2 /G7) strength-reduces the key-pointer increment to add edx, 2 and uses add eax, 1 for the loop counter, computing the 12-byte stride on match via lea eax, [eax+eax*2]; lea eax, [ecx+eax*4].
 */

#include "je_common.h"

struct CGlyphTableEntry {
    float m_fU;
    float m_fV;
    float m_fAdvance;
};

class CAuroraGlyphLookup {
public:
    unsigned char m_pad00[0x18];
    int m_nEntryCount;
    uint16_t* m_pKeyCodes;
    CGlyphTableEntry* m_pEntries;

    CGlyphTableEntry* FindEntry(uint16_t wKeyCode);
};

CGlyphTableEntry* CAuroraGlyphLookup::FindEntry(uint16_t wKeyCode) {
    for (int i = 0; i < m_nEntryCount; ++i) {
        if (m_pKeyCodes[i] == wKeyCode) {
            return &m_pEntries[i];
        }
    }
    return &m_pEntries[100];
}
