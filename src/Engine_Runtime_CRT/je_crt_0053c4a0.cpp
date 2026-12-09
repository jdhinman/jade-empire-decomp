// Function: je_crt_0053c4a0
// Address:  0x0053c4a0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:59:15.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c4a0
/*
 * Notes:
 * Dispatch thunk: if p->field38 > 0 forwards (0x19, 1), else (0x0D, -1) to vtable slot 0x18 of this+0x220C; both paths tail-jump.
 */

#include "je_common.h"

struct CSub {
    virtual void pad000();
    virtual void pad001();
    virtual void pad002();
    virtual void pad003();
    virtual void pad004();
    virtual void pad005();
    virtual void Method(int a, int b);   // +0x18
};

struct CFoo {
    char m_pad0[0x38];
    int m_field38;                      // +0x38
};

struct CBig {
    char m_pad0[0x220c];
    void Dispatch(int arg0, CFoo* p);
};

void CBig::Dispatch(int arg0, CFoo* p)
{
    CSub* s = (CSub*)((char*)this + 0x220c);
    if (p->m_field38 > 0)
        s->Method(0x19, 1);
    else
        s->Method(0xd, -1);
}
