// Function: je_game_004acb60
// Address:  0x004acb60 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:31.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acb60
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method sub_004acb60 (88 bytes, 0 stack args, plain ret) counts null/empty 32-bit entries in a fixed slot array starting at this+0x1c based on a 1-byte container type field at this+0x3c. Codegen & ABI: MSVC .NET 2003 emits `movzx edx, BYTE PTR [ecx+0x3c]`, subtracts 1 (`add edx, -1`), hoists `xor eax, eax` (`count = 0`), bounds-checks `cmp edx, 4; ja default`, and uses a 5-entry jump table (`jmp DWORD PTR [edx*4+...]`) mapping values 1..5 to slot limits 3, 5, and 7 (with `default` setting `edx = 0`). Using a signed `int32_t` loop limit causes `test edx, edx; jle ret` before advancing `ecx` by `0x1c` and looping with `cmp DWORD PTR [ecx], 0` / `add ecx, 4` / `sub edx, 1; jne`. Edge cases: `m_type == 0` or `m_type > 5` takes the default branch (`maxSlots = 0`) and immediately returns 0 without reading `+0x1c`; because 5 jump-table entries map to 3 non-zero targets (3, 5, 7), shared case assignments among 1..5 produce identical instruction sequences.
 */

#include "je_common.h"

struct SlotContainer {
    uint8_t pad00[0x1c];
    void *m_slots[8];
    uint8_t m_type;

    int32_t sub_004acb60();
};

int32_t SlotContainer::sub_004acb60() {
    int32_t count = 0;
    int32_t maxSlots;
    switch (m_type) {
        case 1: maxSlots = 3; break;
        case 2:
        case 3: maxSlots = 5; break;
        case 4:
        case 5: maxSlots = 7; break;
        default: maxSlots = 0; break;
    }
    for (int32_t i = 0; i < maxSlots; ++i) {
        if (m_slots[i] == 0) {
            ++count;
        }
    }
    return count;
}
