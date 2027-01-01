// Function: je_crt_00589c30
// Address:  0x00589c30 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:47.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589c30
/*
 * Notes:
 * Constructor at VA 0x00589c30, 90 bytes, thiscall returning this in EAX. It default-constructs three 12-byte members at +0x00, +0x0c, and +0x20, then stores -1 into the two dwords at +0x18 and +0x1c. The SEH frame exists because those members have destructors, so a throw during a later member construction unwinds the earlier ones. The -1 sentinels are part of the object's initial state; leaving them uninitialized would change later lookups that treat -1 as empty.
 */

#include "je_common.h"

struct Str00589c30 {
    char data[12];
    Str00589c30();
    ~Str00589c30();
};

struct Obj00589c30 {
    Str00589c30 m0;
    Str00589c30 mC;
    int m18;
    int m1c;
    Str00589c30 m20;
    Obj00589c30();
};

Obj00589c30::Obj00589c30()
{
    m18 = -1;
    m1c = -1;
}
