// Function: je_game_004e6b60
// Address:  0x004e6b60 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:51:17.762Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6b60
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked slot/state getter in BioWare_GameLogic.cpp. Reads a single unsigned byte field from a fixed-size array of 13 (`0xd`) 140-byte (`0x8c`) records embedded at offset `+0xa40` of the owning object, returning the zero-extended byte value as an `int` or `-1` when the index is out of range.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the owning `CCharacterSlotManager` object.
 *   - Offset `+0xa40`: Embedded array `CSlotEntry m_aSlots[13]`, where each `CSlotEntry` is `140` (`0x8c`) bytes and begins with `unsigned char m_nState` (or equivalent offset within an earlier base).
 * - `nSlotIndex` (`[esp+0x4]`, `int`): Zero-based slot index (valid range `0..12`).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nSlotIndex >= 0 && nSlotIndex < 13` (`test edx, edx; jl; cmp edx, 0xd; jge`).
 * 2. Computes byte offset `140 * nSlotIndex` via strength-reduced arithmetic: `((nSlotIndex * 8) - nSlotIndex) * 5 * 4` (`lea eax, [edx*8+0]; sub eax, edx; lea eax, [eax+eax*4]; ... [ecx+eax*4+0xa40]`).
 * 3. Zero-extends the byte via `movzx eax, BYTE PTR [ecx+eax*4+0xa40]` and returns with `ret 4`.
 * 4. Returns `-1` (`or eax, 0xffffffff`) when `nSlotIndex` is negative or `>= 13`.
 * 
 * Edge Cases & Codegen Details:
 * - Returning `int` from `unsigned char` cleanly differentiates valid `0..255` byte values from the `-1` out-of-bounds sentinel.
 * - MSVC 7.1 (/O2) expands multiplication by `0x8c` (140) into the exact `lea`/`sub`/`lea`/`movzx` sequence with zero stack frame.
 */

struct CSlotEntry {
    unsigned char m_nState;
    unsigned char m_pad01[0x8b];
};

class CCharacterSlotManager {
public:
    unsigned char m_pad00[0xa40];
    CSlotEntry m_aSlots[13];

    int GetSlotState(int nSlotIndex);
};

int CCharacterSlotManager::GetSlotState(int nSlotIndex) {
    if (nSlotIndex >= 0 && nSlotIndex < 13) {
        return m_aSlots[nSlotIndex].m_nState;
    }
    return -1;
}
