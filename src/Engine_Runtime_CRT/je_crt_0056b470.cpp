// Function: je_crt_0056b470
// Address:  0x0056b470 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:03:43.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056b470
/*
 * Notes:
 * Notification handler: for message ids outside {-1,0}, releases the cached object at g_pRoot->m_thing+0x7C (vtable slot 0x44, arg 0) and clears the cache field; ret 8.
 */

#include "je_common.h"

struct CObj {
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
    virtual void p08(); virtual void p09(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16();
    virtual void Release(int n);   // +0x44
};

struct CThing { char m_pad0[0x7c]; CObj* m_pObj; };
struct CRoot { char m_pad0[0xb4]; CThing* m_thing; };
extern CRoot* g_pRoot;

struct CBig { void Dispatch(int arg0, int msg); };

void CBig::Dispatch(int arg0, int msg)
{
    if (msg >= -1 && msg <= 1) {
        if (msg <= 0)
            return;
    }
    CThing* t = g_pRoot->m_thing;
    if (t->m_pObj) {
        t->m_pObj->Release(0);
        t->m_pObj = 0;
    }
}
