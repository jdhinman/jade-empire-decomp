// Function: je_crt_0056c380
// Address:  0x0056c380 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:54:04.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c380
/*
 * Notes:
 * Message dispatch thunk: ids -1 and -3 forward to vtable slot 0x18 of the sub-object at this+0xF88 with arguments rewritten to (0x0D, 1); other ids return via ret 8.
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

struct CBig {
    char m_pad0[0xf88];
    CSub m_sub;                          // +0xf88
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == -1 || msg == -3)
        m_sub.Method(0xd, 1);
}
