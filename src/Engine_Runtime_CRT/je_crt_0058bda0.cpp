// Function: je_crt_0058bda0
// Address:  0x0058bda0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:55:05.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bda0
/*
 * Notes:
 * Dispatch thunk: ids 1 and -1 forward to vtable slot 0x8 of the same object with the argument slots rewritten to (this+0x1420, 0); other ids return via ret 8.
 */

#include "je_common.h"

class CBig {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2(void* p, int n);   // +0x8
    char m_pad0[0x1420];
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == 1 || msg == -1)
        m2((char*)this + 0x1420, 0);
}
