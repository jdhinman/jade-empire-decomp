// Function: je_crt_00443150
// Address:  0x00443150 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T16:37:50.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00443150
/*
 * Notes:
 * Sub-system enable check: the head object at offset 0 answers probes 9 and 8 (capability flags); only when both are clear does the record path run. h(arg,1) inserts the record and its return value is the success token held in EDI across q() (which flushes/refreshes and whose result is intentionally ignored). When the token is nonzero, m() queries a cursor; a return of -1 (unset) skips the n(0,0) reset. To force the n() reset path in testing, make m() return any value other than -1. All callees are direct-linked members of this class except g() which goes through the head object vtable.
 */

#include "je_common.h"

struct G9 {
    void** vtbl;
    int g(int n);
};

struct S {
    G9* obj;

    int h(int a, int b);
    void q();
    int m();
    void n(int a, int b);

    void sub_00443150(int arg);
};

void S::sub_00443150(int arg)
{
    G9* o = obj;
    if (o->g(9) == 0 && o->g(8) == 0)
    {
        int r = h(arg, 1);
        q();
        if (r != 0)
        {
            if (m() != -1)
                n(0, 0);
        }
    }
}
