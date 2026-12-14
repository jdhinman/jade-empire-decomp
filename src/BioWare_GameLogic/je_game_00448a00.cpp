// Function: je_game_00448a00
// Address:  0x00448a00 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:59:22.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448a00
/*
 * Notes:
 * Role & Subsystem:
 * CGameObjectFlags::SetFlag (BioWare_GameLogic.cpp) sets or clears an indexed boolean flag inside a 32-bit bitmask on a game-logic object, enforcing a valid flag index range of 0..13.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the object pointer in ECX and two 32-bit stack arguments (callee-cleaned via ret 0x8):
 * - [esp+0x4] (int32_t nFlagIndex): signed zero-based bit index in [0, 14).
 * - [esp+0x8] (int32_t bEnable): non-zero sets the bit, zero clears the bit.
 * Key object field:
 * - +0x14 (uint32_t m_nFlagMask): 32-bit bitfield storing up to 14 game-state flags (bits 0..13).
 * 
 * Algorithm & Side Effects:
 * Validates that nFlagIndex >= 0 and nFlagIndex < 14 (0xE). If out of range, returns immediately with no side effects. Otherwise computes the bit mask (1u << nFlagIndex); if bEnable is non-zero, ORs the bit into m_nFlagMask (+0x14), else ANDs m_nFlagMask with the bitwise complement of the bit mask.
 * 
 * Edge Cases & Invariants:
 * Negative indices and indices >= 14 are safely ignored without shifting by out-of-range counts or modifying m_nFlagMask.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the compiler saves `this` in EDX so ECX can hold nFlagIndex for `shl eax, cl`, emits two signed range checks (`test ecx, ecx; jl` and `cmp ecx, 0xe; jge`), computes `1 << cl` once before testing `bEnable`, and emits inline `ret 0x8` exits for both the set and clear paths in 43 bytes.
 */

#include "je_common.h"

class CGameObjectFlags {
public:
    unsigned char m_pad00[0x14];
    uint32_t m_nFlagMask;

    void SetFlag(int32_t nFlagIndex, int32_t bEnable);
};

void CGameObjectFlags::SetFlag(int32_t nFlagIndex, int32_t bEnable) {
    if (nFlagIndex >= 0 && nFlagIndex < 14) {
        uint32_t nBit = 1u << nFlagIndex;
        if (bEnable) {
            m_nFlagMask |= nBit;
        } else {
            m_nFlagMask &= ~nBit;
        }
    }
}
