// Function: je_ai_004764d0
// Address:  0x004764d0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:16:33.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004764d0
/*
 * Notes:
 * Small setter/initializer in the AI pathing code. It calls an external function with the first argument, caches the result at this+0x8, and gates the rest on it: when the cached value is non-zero it records argument 1 at this+0x0, argument 2 at this+0x4 and argument 3 at this+0xC, then reports success (eax=1); otherwise it reports 0. The target tests the stored field rather than a temporary, and the branch is the non-zero case, so the source must assign the field first and use an if (m_f8 != 0) { ... return 1; } return 0; shape - the early-return-on-failure form inverts the branch and does not match.
 */

#include "je_common.h"

extern int SomeFunc(int a);

struct Base {
    int m_f0;      // +0x0
    int m_f4;      // +0x4
    int m_f8;      // +0x8
    int m_fC;      // +0xC

    int Method(int a1, int a2, int a3);
};

int Base::Method(int a1, int a2, int a3)
{
    m_f8 = SomeFunc(a1);
    if (m_f8 != 0)
    {
        m_f0 = a1;
        m_f4 = a2;
        m_fC = a3;
        return 1;
    }
    return 0;
}
