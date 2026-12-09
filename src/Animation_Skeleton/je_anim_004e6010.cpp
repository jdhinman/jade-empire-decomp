// Function: je_anim_004e6010
// Address:  0x004e6010 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:43:31.007Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e6010
/*
 * Notes:
 * Purpose: sentinel-guarded field getter in the Animation_Skeleton TU — a byte member at +0x1144 is compared against the 0xff sentinel; when it differs the int32 at +0x1170 is returned, when it equals the sentinel 0 is returned. Codegen (MSVC .NET 2003 /O2): `cmp BYTE PTR [ecx+0x1144],0xff; je cold; mov eax,[ecx+0x1170]; ret; cold: xor eax,eax; ret` — the NOT-equal path is the hot fallthrough load and the equal path is the cold xor/ret tail. Spelling lesson: `if (b == 0xff) return 0; return m1170;` inlines the zero block with jne (50%); the flipped guard `if (b != 0xff) return m1170; return 0;` puts the load on the fallthrough and the zero on the cold tail = 100%. Edge invariants: 0xff is a raw byte sentinel (state == invalid); the +0x1170 field is read unguarded on the hot path. Landed 100 on attempt 2.
 */

#include "je_common.h"
struct H19 {
    unsigned char raw[0x1144];
    uint8_t b1144;
    unsigned char pad[0x2b];
    int32_t m1170;
    int32_t m();
};
int32_t H19::m() {
    if (b1144 != 0xff) return m1170;
    return 0;
}
