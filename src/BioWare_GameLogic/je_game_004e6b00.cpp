// Function: je_game_004e6b00
// Address:  0x004e6b00 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T16:42:48.860Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6b00
/*
 * Notes:
 * Loadout/slot resolver: returns a 140-byte record pointer at this+0xa90 plus index*140. Index 10 is special - the caller passes 10 to mean "current build", resolved via flag b into slot 7 or 8 (quick vs normal preset). Negative indices skip all work and return an undefined pointer (callers must check idx first, or crash on deref). Values >=13 log ASys assert 0x1776 then continue with the raw index - corrupt results possible. The 7+(b!=0) magic means preset 8 is the extended variant.
 */

#include "je_common.h"

struct Logger {
    void* vtbl;
    void Report(int line, void* f1, void* f2);
};
struct SysG { uint8_t raw[8]; Logger* logger; };
extern SysG* g_sys;
extern char g_fileA[];
extern char g_fileB[];

struct E4e6 {
    uint8_t raw[0xa90];

    void* sub_004e6b00(int idx, int b);
};

void* E4e6::sub_004e6b00(int idx, int b)
{
    if (idx >= 0)
    {
        if (idx >= 13)
            g_sys->logger->Report(0x1776, (void*)g_fileA, (void*)g_fileB);
        if (idx == 10)
            idx = 7 + (b != 0);
        int a7 = idx * 7;
        int a35 = a7 * 5;
        return (uint8_t*)this + a35 * 4 + 0xa90;
    }
}
