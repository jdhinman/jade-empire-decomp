// Function: je_game_004188e0
// Address:  0x004188e0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:33:20.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004188e0
/*
 * Notes:
 * CGameActionState::AdvanceStateSnapshot (VA 0x004188e0, 29 bytes) is a zero-argument `__thiscall` per-tick state reset in `BioWare_GameLogic.cpp` that archives the current state bitmask into the previous-frame snapshot, clears transient bit 13 (0x2000), and resets a 32-bit frame counter at offset +0x68 to zero.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the action/entity state instance. Offset +0x68 stores a 32-bit counter/accumulator (`m_nFrameCounter`), offset +0xCC stores the previous tick's flags (`m_nPrevStateFlags`), and offset +0xD0 stores the live state bitmask (`m_nStateFlags`).
 * 
 * Algorithm and Side Effects:
 * 1. Loads `m_nStateFlags` (`this+0xD0`) into `eax` and saves a copy into `m_nPrevStateFlags` (`this+0xCC`).
 * 2. Clears bit 13 (`~0x2000u`, encoded as `and ah, 0xDF`) in `eax` and stores the updated bitmask back to `m_nStateFlags` (`this+0xD0`).
 * 3. Zeroes `m_nFrameCounter` at `this+0x68`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, clearing bit 13 on the cached `eax` value compiles to the 3-byte `and ah, 0xDF` instruction interleaved with `mov DWORD PTR [ecx+0x68], 0x0`, completing in 6 instructions with no stack frame.
 */

class CGameActionState {
public:
    unsigned char m_pad00[0x68];
    int m_nFrameCounter;             // +0x68
    unsigned char m_pad6c[0x60];
    unsigned int m_nPrevStateFlags;  // +0xcc
    unsigned int m_nStateFlags;      // +0xd0

    void AdvanceStateSnapshot();
};

void CGameActionState::AdvanceStateSnapshot() {
    m_nPrevStateFlags = m_nStateFlags;
    m_nFrameCounter = 0;
    m_nStateFlags &= ~0x2000u;
}
