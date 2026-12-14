// Function: je_game_00505a00
// Address:  0x00505a00 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:00:38.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505a00
/*
 * Notes:
 * CGameSlotContainer::EnableSlot (VA 0x00505a00, 30 bytes) is a `__thiscall` indexed flag setter in `BioWare_GameLogic.cpp` that sets the 32-bit `m_bEnabled` flag at offset +0x00 of the `nSlotIndex`-th 140-byte (0x8C) `CGameSlotEntry` element in the inline array starting at `this+0xAA8` to `1`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the container instance. Offset +0xAA8 holds an embedded array `CGameSlotEntry m_aEntries[]` with element stride 140 bytes (0x8C), where offset +0x00 of each entry is `int m_bEnabled`.
 * - `nSlotIndex` (`[esp+0x4]`, `int`): 0-based index of the slot entry to enable.
 * 
 * Algorithm and Side Effects:
 * 1. Scales `nSlotIndex` (`edx`) by 140 bytes via `((edx * 8 - edx) * 5) * 4` (`7 * 5 * 4 = 140`).
 * 2. Writes the constant `1` to `[ecx + eax*4 + 0xAA8]` and returns via `ret 0x4`.
 * 
 * Edge Cases and Compiler Codegen:
 * No bounds check is performed; callers must supply a valid slot index. Under MSVC 7.1 `/O2 /Oy`, multiplication by 140 (0x8C = 35 * 4) is strength-reduced to `lea/sub/lea`, producing 6 compact instructions with no stack frame.
 */

struct CGameSlotEntry {
    int m_bEnabled;              // +0x00
    unsigned char m_pad04[0x88]; // total size = 0x8c (140 bytes)
};

class CGameSlotContainer {
public:
    unsigned char m_pad00[0xaa8];
    CGameSlotEntry m_aEntries[16]; // +0xaa8

    void EnableSlot(int nSlotIndex);
};

void CGameSlotContainer::EnableSlot(int nSlotIndex) {
    m_aEntries[nSlotIndex].m_bEnabled = 1;
}
