// Function: je_crt_0053c4e0
// Address:  0x0053c4e0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:52:28.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c4e0
/*
 * Notes:
 * Message/command filter on a UI-ish object. arg2 is accepted when it is 1 or the address constant g_magic; then, if the global manager's field at +0xed4c is set, the handler loads this->m_p28 (offset +0x28), makes a two-argument virtual call (slot 0, args 0x6c and 0), and invokes Helper() on the returned object (thiscall, ecx = returned pointer). When the manager field is clear it calls a one-argument __stdcall error routine with 1 and shares the function's ret 8 epilogue. Offsets: filter value at [esp+8], manager field +0xed4c, sub-object pointer +0x28. Modders retargeting the dispatch should keep the manager check and the two-value filter intact; the stdcall error call is what leaves the final ret 0x8 in the listing.
 */

#include "je_common.h"

struct Ret {
    void Helper();
};

struct Inner {
    virtual Ret* vf0(int a, int b);
};

struct Mgr {
    char pad[0xed4c];
    int field;
};

struct Outer {
    char pad[0x28];
    Inner* m_p28;
    void Dispatch(int a1, int arg2);
};

extern Mgr* g_mgr;
extern int g_magic;
extern "C" void __stdcall other(int);

void Outer::Dispatch(int a1, int arg2)
{
    if (arg2 == 1 || arg2 == (int)&g_magic) {
        Inner* p = m_p28;
        if (g_mgr->field != 0) {
            p->vf0(0x6c, 0)->Helper();
            return;
        }
        other(1);
    }
}
