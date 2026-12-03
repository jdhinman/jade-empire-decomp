// Function: je_game_00516800
// Address:  0x00516800 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:58:58.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00516800
/*
 * Notes:
 * Assignment/clone helper for a fixed-layout record holding five 12-byte sub-records (e.g. vectors/refs) at offsets 0x08,0x14,0x20,0x2C,0x38 plus two scalar ints at 0x00,0x04. Copies only field +0x4 inline and delegates each 12-byte subobject to its own copy routine, so custom assignment semantics inside the subobjects (deep copy or fixups) are preserved. Returns the destination pointer, enabling chaining. Modders changing sub-record size must update all five call sites; adding fields between 0x08 and 0x3C shifts every subobject. Called during record duplication in game logic; both operands must be distinct live records.
 */

#include "je_common.h"

struct Sub12 {
    int32_t a, b, c;
    void assign(const Sub12& o);
};

struct Big58 {
    int32_t f00; int32_t f04;
    Sub12 s08, s14, s20, s2c, s38;
    Big58* sub_00516800(const Big58& o);
};

Big58* Big58::sub_00516800(const Big58& o)
{
    f04 = o.f04;
    s08.assign(o.s08);
    s14.assign(o.s14);
    s20.assign(o.s20);
    s2c.assign(o.s2c);
    s38.assign(o.s38);
    return this;
}
