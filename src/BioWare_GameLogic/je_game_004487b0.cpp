// Function: je_game_004487b0
// Address:  0x004487b0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:41.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004487b0
/*
 * Notes:
 * Purpose: GameLogicState::sub_004487b0 (BioWare_GameLogic.cpp, VA 0x004487b0, 136 bytes) delegates initial setup to sibling/base member helper sub_00448560(context) on the same object instance, then configures a pair of 32-bit state parameters based on the mode selector stored at offset +0x50. Struct offsets: +0x44 (int32_t m_primaryParam) is set to 0x22 (34) for mode 0, 0x29 (41) for mode 1, 0x25 (37) for mode 2, 0x27 (39) for mode 3, and 0x20 (32) in the default fallback; +0x48 (int32_t m_secondaryParam) is set to 0x5 (5) for mode 1 and 0x6 (6) for modes 0, 2, 3, and default; +0x50 (int32_t m_mode) is loaded after sub_00448560 returns so any mode update performed by that helper takes effect immediately. ABI and codegen: Compiled as an implicit __thiscall void member function (this in ECX, 1 stack arg cleaned by callee via ret 0x4). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) saves this in ESI across the helper call, lowers the contiguous 0..3 switch into an unsigned range check (cmp eax, 3; ja default) plus 4-entry jump table (jmp DWORD PTR [eax*4 + table]), and tail-duplicates the short pop esi / ret 0x4 epilogue into each case and the default block. Edge cases: Because the bounds check uses unsigned ja, both negative values and values > 3 route cleanly to the default branch (+0x44 = 0x20, +0x48 = 0x6).
 */

#include "je_common.h"

class GameLogicState {
public:
    uint8_t m_pad00[0x44];
    int32_t m_primaryParam;
    int32_t m_secondaryParam;
    uint8_t m_pad4C[0x04];
    int32_t m_mode;

    void sub_00448560(int32_t context);
    void sub_004487b0(int32_t context);
};

void GameLogicState::sub_004487b0(int32_t context) {
    sub_00448560(context);
    switch (m_mode) {
    case 0:
        m_primaryParam = 0x22;
        m_secondaryParam = 0x6;
        break;
    case 1:
        m_primaryParam = 0x29;
        m_secondaryParam = 0x5;
        break;
    case 2:
        m_primaryParam = 0x25;
        m_secondaryParam = 0x6;
        break;
    case 3:
        m_primaryParam = 0x27;
        m_secondaryParam = 0x6;
        break;
    default:
        m_primaryParam = 0x20;
        m_secondaryParam = 0x6;
        break;
    }
}
