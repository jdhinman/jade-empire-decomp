// Function: je_crt_0052d7e0
// Address:  0x0052d7e0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:50:42.373Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d7e0
/*
 * Notes:
 * Message dispatch thunk: ids 1 and 3 forward to vtable slot 0x18 of a sub-object at this+0x1F14 with both argument slots rewritten to (0x19, 1) and a tail jump; other ids fall through to ret 8. The || form (not a switch) is what keeps the plain cmp/je/cmp/jne sequence.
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
    char m_pad0[0x1f14];
    CSub m_sub;                          // +0x1f14
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == 1 || msg == 3)
        m_sub.Method(0x19, 1);
}
