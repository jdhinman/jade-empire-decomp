// Function: je_crt_0051b0d0
// Address:  0x0051b0d0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:27:55.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b0d0
/*
 * Notes:
 * Small dispatch helper: null-checks a polymorphic object pointer and invokes its fourth virtual function (vtable offset 0x0C) with argument 0. The incoming argument register ECX doubles as the this pointer for the __thiscall virtual call, so the callee cleans the pushed argument and the wrapper ends in a bare ret.
 */

#include "je_common.h"

class CObj {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3(int n);
};

void Notify(CObj* p)
{
    if (p)
        p->m3(0);
}
