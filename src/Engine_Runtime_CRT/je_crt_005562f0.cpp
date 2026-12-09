// Function: je_crt_005562f0
// Address:  0x005562f0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:56:20.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005562f0
/*
 * Notes:
 * Message thunk: for msg 1 or the address-valued id, calls a method with 7 on the object at g_pRoot+0xB4; otherwise returns via ret 8.
 */

#include "je_common.h"

struct CInner {
    void Method(int n);
};

struct CRoot {
    char m_pad0[0xb4];
    CInner* m_inner;   // +0xb4
};

extern CRoot* g_pRoot;    // 0x76C924
extern int g_msgAddr;     // 0x75B528

struct CBig {
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == 1 || msg == (int)&g_msgAddr)
        g_pRoot->m_inner->Method(7);
}
