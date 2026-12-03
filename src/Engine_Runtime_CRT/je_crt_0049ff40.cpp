// Function: je_crt_0049ff40
// Address:  0x0049ff40 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:39:43.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049ff40
/*
 * Notes:
 * Appends one dword (object id/pointer key) to a growable uint32 array {count@0,capacity@4,data@8}. Raises engine assert (line 0x77c) if count exceeds capacity, computes next capacity (double when full, hard floor 16 otherwise) and calls the growth routine before writing the element passed by pointer. This is a second instantiation/inline copy of the same push_back helper used elsewhere in Engine_Runtime_CRT; both share the doubling policy, so changing one site without the other desynchronizes growth for their respective pools. count increments in memory (add [esi],1), so the element write observes the pre-increment index.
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
