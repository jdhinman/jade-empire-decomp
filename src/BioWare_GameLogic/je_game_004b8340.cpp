// Function: je_game_004b8340
// Address:  0x004b8340 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:56.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8340
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall member function (VA 0x004b8340, 91 bytes, 23 instructions, called by je_game_00485a70) on a game logic object passed in ECX. It reads a 32-bit float field at offset +0x490 (this->m_fValue), truncates it to a signed 32-bit integer (int32_t nVal), converts that integer back to float, multiplies by a read-only float constant via fmul DWORD PTR ds:<addr>, and truncates the scaled product to int32_t returned in EAX. Stack frame size is 8 bytes: [esp+0x2] holds the saved x87 FPU control word and [esp+0x4] serves as both the modified chop-mode control word and the fistp/fild integer scratch slot. Using a non-static struct method gives __thiscall with plain ret (0 stack args), and assigning the first cast to a local int32_t reproduces the exact mov eax, [esp+0x4] / mov [esp+0x4], eax / fldcw / fild schedule. Edge cases: truncation occurs twice toward zero via x87 round-to-zero control bits (0x0C00), so fractional parts of [ecx+0x490] are discarded before scaling; out-of-range or NaN inputs produce 0x80000000 via fistp, and the exact scale literal is abstracted as a ds:<addr> relocation.
 */

#include "je_common.h"

struct GameObj {
    uint8_t pad[0x490];
    float m_fValue;
    int32_t sub_004b8340();
};

int32_t GameObj::sub_004b8340() {
    int32_t nVal = (int32_t)m_fValue;
    return (int32_t)((float)nVal * 0.5f);
}
