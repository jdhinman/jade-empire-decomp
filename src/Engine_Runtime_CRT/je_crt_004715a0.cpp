// Function: je_crt_004715a0
// Address:  0x004715a0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:17.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004715a0
/*
 * Notes:
 * Destructor at VA 0x004715a0, 90 bytes, thiscall with no stack arguments. It destroys three 12-byte members that share one destructor, in reverse order: +0x3c, then +0x30, then +0x20. A 4-byte field sits between +0x2c and +0x30, and the first 0x20 bytes have no destructor. The SEH frame tracks unwind state across those three member destructions. Reordering or resizing the members changes the lea offsets and the EH state stores.
 */

#include "je_common.h"

struct Str004715a0 {
    char data[12];
    ~Str004715a0();
};

struct Obj004715a0 {
    char pad00[0x20];
    Str004715a0 m20;
    char pad2c[4];
    Str004715a0 m30;
    Str004715a0 m3c;
    ~Obj004715a0();
};

Obj004715a0::~Obj004715a0()
{
}
