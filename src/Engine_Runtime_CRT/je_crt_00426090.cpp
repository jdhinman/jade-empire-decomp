// Function: je_crt_00426090
// Address:  0x00426090 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:09.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426090
/*
 * Notes:
 * Purpose: Priority-encodes eight contiguous flag bits (bits 6 through 13, masks 0x40..0x2000) from a 32-bit field into a 0..7 index, returning 0 when bit 6 is set or when none of bits 6..13 are set. Struct Offsets: `this + 0x340` (`m_flags`, `uint32_t`) holds the bitfield/flags word; `this + 0x000..0x33F` is preceding object state untouched by this getter. ABI & Codegen Rationale: Uses `__thiscall` (member function taking `this` in `ECX` with 0 stack arguments and plain `ret`). Initializing a single `int ret = 0` before an `if / else if` chain that assigns `ret = 0..7` and returns `ret` at the bottom causes MSVC .NET 2003 (`/O2 /Oy`) to hoist `xor eax, eax` into the entry block, keep `flags` in `ecx` (so `test cl, 0x40`, `test cl, cl; jns`, and `test ch, ...` are emitted instead of `eax` masks), and tail-duplicate `ret` on every branch without turning the final check into `neg/sbb/and`. Edge Cases: Higher bits above `0x2000` and lower bits `0x01..0x20` are ignored (falling through to 0). If multiple bits in `0x40..0x2000` are set simultaneously, the lowest set bit in `0x40..0x2000` wins (bit 6 takes highest priority and returns 0, identical to the fallback).
 */

#include "je_common.h"

class CRuntimeObj {
public:
    uint8_t m_pad[0x340];
    uint32_t m_flags;
    int sub_00426090();
};

int CRuntimeObj::sub_00426090() {
    uint32_t flags = m_flags;
    int ret = 0;
    if (flags & 0x40) {
        ret = 0;
    } else if (flags & 0x80) {
        ret = 1;
    } else if (flags & 0x100) {
        ret = 2;
    } else if (flags & 0x200) {
        ret = 3;
    } else if (flags & 0x400) {
        ret = 4;
    } else if (flags & 0x800) {
        ret = 5;
    } else if (flags & 0x1000) {
        ret = 6;
    } else if (flags & 0x2000) {
        ret = 7;
    }
    return ret;
}
