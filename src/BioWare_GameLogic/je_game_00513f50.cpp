// Function: je_game_00513f50
// Address:  0x00513f50 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:30.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513f50
/*
 * Notes:
 * Purpose: sub_00513f50 (je_game_00513f50 in BioWare_GameLogic.cpp, 9 bytes) is a read-only __thiscall getter that queries bit 1 (mask 0x02) of a 32-bit bitfield word on the object in ECX and returns 0 or 1 in EAX. Struct layout: bytes 0x00..0x47 precede a uint32_t bitfield storage unit at offset 0x48, with m_bit0 at bit 0 and m_bit1 at bit 1. ABI and codegen rationale: under MSVC .NET 2003 (/O2 /Oy), declaring a const non-static member function returning uint32_t with uint32_t : 1 bitfields emits mov eax, [ecx+0x48]; shr eax, 1; and eax, 1; ret with zero stack frame overhead and plain ret cleanup. Edge cases: ECX is dereferenced directly without a null check, so callers must pass a valid instance; masking with 1 guarantees a clean 0/1 result regardless of neighboring flag bits.
 */

#include "je_common.h"

struct BioGameObject {
    uint8_t m_pad[0x48];
    uint32_t m_bit0 : 1;
    uint32_t m_bit1 : 1;

    uint32_t sub_00513f50() const;
};

uint32_t BioGameObject::sub_00513f50() const {
    return m_bit1;
}
