// Function: je_game_00408b20
// Address:  0x00408b20 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:00:12.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408b20
/*
 * Notes:
 * Role & Subsystem:
 * CCreatureStats::GetTotalStatTwo (BioWare_GameLogic.cpp, VA 0x00408b20, 57 bytes, called from VA 0x0040b870 and VA 0x0042ae90) computes the combined value of creature attribute/stat ID 2 by unpacking an 8-bit base attribute field from the packed attribute bitfield at offset +0x11c and summing its base and bonus/modifier components.
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking no stack arguments (`this` in `ECX`, returns `int` in `EAX`).
 * - `CCreatureStats::m_nPackedAttributes` at offset `+0x11c` (`unsigned int`): packed bitfield of creature stats.
 * - Global `g_nAttributeFieldMask` (VA 0x006e8340 = `0x07f80000`, bits 19..26) and `g_nAttributeFieldShift` (VA 0x006e8344 = `0x13` = 19): runtime mask and right-shift defining the 8-bit sub-field extracted from `m_nPackedAttributes`.
 * - Callee `CCreatureStats::GetStatComponent(unsigned int nBaseValue, int nStatType, int bUseBase)` (VA 0x00460630): switches on `nStatType` (`2..15`) and returns either the base (`bUseBase = 1`) or modifier (`bUseBase = 0`) component.
 * 
 * Algorithm & Side Effects:
 * 1. Extracts `nBaseValue = (m_nPackedAttributes & g_nAttributeFieldMask) >> g_nAttributeFieldShift` (unsigned logical right shift).
 * 2. Calls `GetStatComponent(nBaseValue, 2, 1)` and `GetStatComponent(nBaseValue, 2, 0)`.
 * 3. Returns the sum of the two components with no side effects.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) preserves `this` in `EDI`, the extracted field in `ESI`, and the first call's result in `EBX`. Using unsigned types emits `shr esi, cl` instead of `sar`, and evaluating the two `GetStatComponent` calls in left-to-right addition order yields `mov ebx, eax` after the first call and `add eax, ebx` after the second.
 */

#include "je_common.h"

extern unsigned int g_nAttributeFieldMask;
extern unsigned int g_nAttributeFieldShift;

class CCreatureStats {
public:
    unsigned char m_pad000[0x11c];
    unsigned int m_nPackedAttributes;

    int GetStatComponent(unsigned int nBaseValue, int nStatType, int bUseBase);
    int GetTotalStatTwo();
};

int CCreatureStats::GetTotalStatTwo() {
    unsigned int nBaseValue = (m_nPackedAttributes & g_nAttributeFieldMask) >> g_nAttributeFieldShift;
    return GetStatComponent(nBaseValue, 2, 1) + GetStatComponent(nBaseValue, 2, 0);
}
