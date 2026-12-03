// Function: je_game_0065f790
// Address:  0x0065f790 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:47:11.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f790
/*
 * Notes:
 * BioWare_GameLogic 95B frameless __thiscall scalar deleting destructor for CObjectStorage-like node (vtable at +0, state flag at +4, member ptr at +8). Logic: if member ptr set, and flag set then member Cleanup and clear flag; then global Mgr Check(ptr) - if 0, delete member via its virtual deleting destructor (push 1, call [edx]) and null ptr. Tail: if stack flags&1, operator delete(this) via je_crt_006b2306, return this. MSVC2003 /O2 inlines destructor body into scalar deleting destructor, reordering member load before vtable store (no dependency). Callers in GameLogic/AI/UI manage object storage lifetimes. Frameless push esi, ret 0x4.
 */

#include "je_common.h"
struct MemberObj {
    void Cleanup();
    virtual ~MemberObj();
};
struct MgrObj {
    int Check(void* p);
};
extern MgrObj* g_mgrObj;
struct GameObj {
    int m_f4;
    MemberObj* m_f8;
    virtual ~GameObj();
};
GameObj::~GameObj() {
    if (m_f8) {
        if (m_f4) {
            m_f8->Cleanup();
            m_f4 = 0;
        }
        if (!g_mgrObj->Check(m_f8)) {
            delete m_f8;
            m_f8 = 0;
        }
    }
}
