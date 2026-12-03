// Function: je_crt_004befc0
// Address:  0x004befc0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:35.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004befc0
/*
 * Notes:
 * Purpose: Recursively counts matching nodes in a scene or hierarchy subtree rooted at `node` by evaluating a virtual predicate at vtable offset `+0x54` (slot 21) on each visited `CNode` and accumulating counts from all child pointers.
 * 
 * Struct offsets (`CNode`):
 * - `+0x00`: `vptr` (virtual method at `+0x54`, index 21, returning `int` checked via `test eax, eax`)
 * - `+0x2C`: `CNode** m_children` (array of child node pointers)
 * - `+0x30`: `int32_t m_numChildren` (signed child count controlling the loop)
 * 
 * ABI & Codegen Rationale: Declared as a non-static `__thiscall` member function (`CCounter::sub_004befc0(CNode*)`) which preserves `this` in `ebp` across the virtual call (`ecx = node`) and cleans the single 4-byte stack argument via `ret 0x4`. Initializing `int32_t count = 0` prior to `if (!node) return 0;` causes MSVC 2003 `/O2` to hoist `push ebx` and `xor ebx, ebx` into the prologue and emit the early `xor eax, eax; ret 0x4` exit, matching all 38 instructions.
 * 
 * Edge cases: If `node` is `NULL`, returns `0` immediately without dereferencing. Child entries in `m_children` may also be `NULL`, handled safely by the recursive null check; `m_numChildren <= 0` skips the loop cleanly.
 */

#include "je_common.h"

struct CNode {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual int vf54();

    uint8_t pad04[0x28];
    CNode** m_children;
    int32_t m_numChildren;
};

struct CCounter {
    int32_t sub_004befc0(CNode* node);
};

int32_t CCounter::sub_004befc0(CNode* node) {
    int32_t count = 0;
    if (!node) {
        return 0;
    }
    if (node->vf54()) {
        count++;
    }
    for (int32_t i = 0; i < node->m_numChildren; ++i) {
        count += sub_004befc0(node->m_children[i]);
    }
    return count;
}
