// Function: je_res_00658a40
// Address:  0x00658a40 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:11:29.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658a40
/*
 * Notes:
 * Resource_Scripting 12-byte resource handle twin of the GameLogic holder (vtable at +0, aux slot at +4, RefObj* at +8). Close(flags) stamps the class vtable, runs the inner ref's direct Clean() when aux is set, clears aux, then consults the global registry via GlobalMgr::Lookup. On lookup-miss it invokes virtual Release(1) and nulls the slot, preventing double-release. A null inner ref skips all cleanup. Bit0 of flags frees the holder; the holder pointer is returned. Same callees as the GameLogic twin (je_res_00657890/00657dd0 family) confirm a single shared ownership helper used by both subsystems. Edge cases mirror the twin: Lookup!=0 skips Release, Release always takes 1, teardown is null-safe and idempotent via slot nulling.
 */

#include "je_common.h"
struct RefObj { virtual void Release(unsigned int f); void Clean(); };
struct GlobalMgr { int Lookup(RefObj* p); };
extern GlobalMgr* g_mgr;
struct Holder {
    void* vtbl;
    void* m4;
    RefObj* m8;
    void* Close(unsigned int flags);
};
void* Holder::Close(unsigned int flags) {
    static int vtbl_anchor;
    vtbl = (void*)&vtbl_anchor;
    if (m8) {
        if (m4) {
            m8->Clean();
            m4 = 0;
        }
        if (g_mgr->Lookup(m8) == 0) {
            if (m8) {
                m8->Release(1);
            }
            m8 = 0;
        }
    }
    if (flags & 1) {
        extern void my_delete(void*);
        my_delete(this);
    }
    return this;
}
