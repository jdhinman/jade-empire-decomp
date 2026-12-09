// Function: je_crt_00554900
// Address:  0x00554900 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:57:16.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554900
/*
 * Notes:
 * Acquire/release thunk: for ids 1 or the address-valued id, calls the sub-object at this+0x28 (virtual slot 0, selector 0x19) and releases the result; ret 8.
 */

#include "je_common.h"

struct CResult {
    void Release();
};

struct CSub {
    virtual CResult* m0(int n);
};

extern int g_msgAddr;   // 0x75B528

struct CBig {
    char m_pad0[0x28];
    CSub* m_sub;        // +0x28
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == 1 || msg == (int)&g_msgAddr) {
        CResult* r = m_sub->m0(0x19);
        r->Release();
    }
}
