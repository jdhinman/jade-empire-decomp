// Function: je_crt_004064a0
// Address:  0x004064a0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:43:46.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004064a0
/*
 * Notes:
 * Appends one dword to a growable uint32 array {count@0,capacity@4,data@8}: asserts count<=cap (engine line 0x77c), doubles capacity when full (16-element floor), calls the growth routine unconditionally, writes the pointer-supplied element at data[count], then increments count in memory. This is the third byte-identical instantiation of the same push_back helper in Engine_Runtime_CRT.cpp - all twins must be patched together when altering growth policy. Assert presence indicates an ASys-enabled build; the Report call routes through the global system logger at [g]+8.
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
