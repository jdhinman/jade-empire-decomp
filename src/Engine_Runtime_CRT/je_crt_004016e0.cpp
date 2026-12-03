// Function: je_crt_004016e0
// Address:  0x004016e0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:19:30.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004016e0
/*
 * Notes:
 * Appends one dword element to a growable uint32 array {count@0, capacity@4, data@8}. Behavior: raises an engine assert (source line 0x77c) if count ever exceeds capacity, then computes a next capacity - doubling the current one when full, or a hard 16-element floor otherwise - and calls the growth routine unconditionally before writing. The element is passed by pointer, so callers can hand in a computed value; the stored slot is data[count] and count advances by one. Mods that change the 0x10 floor alter allocation granularity; making grow honor spare capacity would turn this into a classic amortized push_back. Called from game logic pools that store object ids/indices.
 */

#include "je_common.h"

struct Logger {
    void* vtbl;
    void Report(int line, void* file, int level);
};

struct SysG {
    uint8_t raw[8];
    Logger* logger;
};
extern SysG* g_sys;
extern char g_file[];

struct Arr {
    int32_t count;
    int32_t cap;
    uint32_t* data;

    void grow(unsigned newcap);
    void sub_004016e0(uint32_t* val);
};

void Arr::sub_004016e0(uint32_t* val)
{
    if (count > cap)
        g_sys->logger->Report(0x77c, (void*)g_file, 0);
    unsigned nc;
    if (count == cap && cap != 0)
        nc = cap * 2;
    else
        nc = 0x10;
    grow(nc);
    data[count] = *val;
    count = count + 1;
}
