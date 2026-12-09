// Function: je_ai_0044b790
// Address:  0x0044b790 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:19:57.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b790
/*
 * Notes:
 * State-transition helper in the AI pathing code. The second stack argument points to a manager object that holds a Sub pointer at +0x358. The routine probes the Inner sub-object at Sub+0x14 by calling f(2); a result of -1 aborts. Otherwise it calls g(2) and h(-1.0f) on the Sub object and k(1) on the manager. Matching details: the first call goes through a local copy of the Sub pointer (base in eax, address in ecx via lea), the later calls re-read the manager field, the function returns void, and h takes a float (-1.0f pushed as an immediate).
 */

#include "je_common.h"

struct Inner {
    int f(int n);
};

struct Sub {
    char m_pad[0x14];
    Inner m_inner;      // +0x14
    int g(int n);
    int h(float v);
};

struct Big {
    char m_pad[0x358];
    Sub *m_pSub;        // +0x358
    int k(int n);
};

void __stdcall Func(int a1, Big *p, int a3)
{
    Sub *ps = p->m_pSub;
    if (ps->m_inner.f(2) != -1) {
        p->m_pSub->g(2);
        p->m_pSub->h(-1.0f);
        p->k(1);
    }
}
