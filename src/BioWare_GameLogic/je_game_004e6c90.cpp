// Function: je_game_004e6c90
// Address:  0x004e6c90 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:36:54.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6c90
/*
 * Notes:
 * Bounds-checked `__thiscall` accessor on `CPartyTable` (`this` returned by `0x00424700` from the game manager at `[g_pAppManager + 0xA0]`) that reads a 32-bit integer field from one of the 13 fixed party-member slots. Both the NWScript virtual machine command handler at `0x004845C0` and the UI/game-logic routine at `0x00552DB0` call this getter to query per-slot party state.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): `CPartyTable*` containing an inline array of 13 `CPartyMemberEntry` records, each `0x8C` (140) bytes wide.
 * - `int nIndex` (`[esp+0x4]`): zero-based slot index in `[0, 12]`.
 * - Field offset: `0x0A54 + nIndex * 0x8C` (adjacent sibling accessors at `0x004E6C60` and `0x004E6CC0` read `+0x0A58` and write `+0x0AAC` within the same 13-entry, 140-byte-stride table).
 * 
 * Algorithm and edge cases:
 * 1. Validates `0 <= nIndex < 13` using signed comparisons (`test edx, edx; jl` and `cmp edx, 0xD; jge`).
 * 2. When valid, returns the 32-bit integer at `this + nIndex * 140 + 0xA54` in `eax` and cleans 4 bytes (`ret 0x4`).
 * 3. When out of bounds (negative or `>= 13`), returns `-1` (`or eax, 0xFFFFFFFF`).
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) strength-reduces multiplication by `140` (`35 * 4`) into `lea eax, [edx*8]`, `sub eax, edx` (`7x`), `lea eax, [eax+eax*4]` (`35x`), and scaled addressing `[ecx+eax*4+0xA54]` (`140x`).
 * - Modders inspecting or extending party slots should note the hardcoded 13-slot ceiling (`0xD`) shared across all accessors in this cluster (`0x004E6C60`..`0x004E6CF0`).
 */

#include "je_common.h"

struct CPartyMemberEntry {
    int m_nMemberField;
    unsigned char m_pad04[0x88];
};

class CPartyTable {
public:
    unsigned char m_pad000[0xa54];
    CPartyMemberEntry m_aMembers[13];

    int GetMemberField(int nIndex);
};

int CPartyTable::GetMemberField(int nIndex) {
    if (nIndex < 0 || nIndex >= 13) {
        return -1;
    }
    return m_aMembers[nIndex].m_nMemberField;
}
