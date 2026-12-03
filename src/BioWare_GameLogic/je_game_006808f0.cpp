// Function: je_game_006808f0
// Address:  0x006808f0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:11:19.035Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006808f0
/*
 * Notes:
 * BioWare GameLogic 12-byte resource handle (vtable/owner at +0, aux pointer/flag at +4, RefObj* at +8). Close(flags) is the scalar deleting-destructor: stamps the class vtable, and if the inner ref is present it conditionally runs the ref's direct Clean() step when the aux slot is set, clears it, then asks the global resource manager (GlobalMgr::Lookup) whether the ref is still tracked. On lookup-miss it calls the ref's virtual Release(1) (slot 0) and nulls the slot, so double-release is impossible and a null inner ref short-circuits all work. If the incoming deleting-destructor flag bit0 is set it frees the holder itself, then returns the holder pointer. Callers are the engine's generic object teardown paths; the global lookup is the cross-TU registry shared with Resource_Scripting (same helpers je_res_00657890/00657dd0), which is why two TUs show near-identical bodies. Invariants: m8 null => only vtable stamp + flag check run; Lookup!=0 => Release skipped but holder still freed per flag; Release always called with 1 (self-free semantic).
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
