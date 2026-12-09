// Function: je_crt_006e0310
// Address:  0x006e0310 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:47:16.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0310
/*
 * Notes:
 * Runtime cleanup entry: spills this into a byref local with push ecx, and when the global object at 0x76C94C exists, repoints the local at the global and calls a sub-object at offset 4 with the local's address - a release/refresh pattern where the callee can null the pointer. Return value in EAX is incidental, the source is void. No frame, cookie or saved registers.
 */

#include "je_common.h"

struct CSub {
    void Method(void** pp);
};

struct CObj {
    char m_pad0[4];
    CSub m_sub;   // +0x4
};

extern void* g_pSingleton;   // 0x76C94C

struct CEntry {
    void Cleanup();
};

void CEntry::Cleanup()
{
    void* v = this;
    if (g_pSingleton) {
        v = &g_pSingleton;
        ((CObj*)g_pSingleton)->m_sub.Method(&v);
    }
}
