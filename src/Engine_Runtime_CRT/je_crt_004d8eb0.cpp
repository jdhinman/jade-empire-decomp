// Function: je_crt_004d8eb0
// Address:  0x004d8eb0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:15:06.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8eb0
/*
 * Notes:
 * AI/game helper at VA 0x004d8eb0, 26 bytes, thiscall with no stack arguments. It asks virtual slot +0x7c (index 31) whether the object is ready. A zero result returns immediately as failure. A nonzero result calls the same virtual slot a second time, then returns 1. Callers such as 0x004de260 can treat the return as a success flag. Changing the slot index or skipping the second call would alter both the readiness test and the follow-up action this wrapper performs.
 */

#include "je_common.h"

struct Obj004d8eb0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual int QueryReady();
    int CheckAndRun();
};

int Obj004d8eb0::CheckAndRun()
{
    int ok = QueryReady();
    if (ok) {
        QueryReady();
        ok = 1;
    }
    return ok;
}
