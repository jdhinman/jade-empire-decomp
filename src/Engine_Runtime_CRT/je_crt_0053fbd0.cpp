// Function: je_crt_0053fbd0
// Address:  0x0053fbd0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:20:07.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fbd0
/*
 * Notes:
 * Dispatcher keyed on the identity of a UI control: it compares the incoming control pointer against the addresses of two embedded controls at +0x3744 and +0x3a08 (spacing 0x2c4 = the CGuiControl stride seen across Jade Empire GUI classes), then forwards a TLK string reference (0x1fc4e for the first, 0x1fc4f for the second) through the vtable slot 0 of the sub-object reached via this+0x28, followed by a thiscall Helper on the returned object. Both paths are tail-position: the first returns explicitly, the second falls into the shared ret 8. The 2nd stack argument is unused; ret 0x8 cleans both slots. Modders can retarget controls by editing the member offsets or the string refs.
 */

#include "je_common.h"

struct Ret {
    void Helper();
};

struct Inner {
    virtual Ret* vf0(int x);
};

struct Ctrl {
    char pad[0x2c4];
};

struct Outer {
    char pad0[0x28];
    Inner* m_p28;
    char pad2[0x3744 - 0x2c];
    Ctrl m_ctrlA;
    Ctrl m_ctrlB;
    void Dispatch(Ctrl* p, int a2);
};

void Outer::Dispatch(Ctrl* p, int a2)
{
    if (p == &m_ctrlA) {
        m_p28->vf0(0x1fc4e)->Helper();
        return;
    }
    if (p == &m_ctrlB)
        m_p28->vf0(0x1fc4f)->Helper();
}
