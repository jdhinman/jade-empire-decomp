// Function: je_render_0059b9c0
// Address:  0x0059b9c0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:29:20.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b9c0
/*
 * Notes:
 * Guarded boolean render-flag mutator (`CAurRenderNode::SetRenderFlag`) in `Aurora_Renderer_D3D9.cpp` (VA 0x0059b9c0, 40 bytes) that updates a render-node boolean flag at offset `+0xa5` bracketed by prepare and commit state-update hooks, skipped if the node's virtual lock predicate returns true.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`) taking one `bool` stack parameter `bEnabled` at `[esp+0x4]` (shifted to `[esp+0x8]` after `push esi`) and cleaning 4 bytes on return (`ret 0x4`). The object begins with its vtable pointer at `+0x0` (with `bool IsStateLocked()` at virtual slot 13, offset `+0x34`) and stores `bool m_bRenderFlag` at offset `+0xa5`.
 * 
 * Algorithm & side effects: Saves `this` in `ESI` and invokes virtual `IsStateLocked()` (`[vtable+0x34]`). If `AL != 0`, exits immediately without modifying the node. Otherwise calls `PrepareStateUpdate()` (VA 0x0059afb0), stores `bEnabled` into `BYTE PTR [esi+0xa5]`, and calls `CommitStateUpdate()` (VA 0x0059b930) to propagate the updated render state to the D3D9 pipeline, then restores `ESI` and returns.
 * 
 * Edge cases & invariants: No-op when `IsStateLocked()` returns true; does not check whether `bEnabled` differs from the current `m_bRenderFlag` before running the prepare/commit hooks.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), `this` is preserved in `ESI`, `IsStateLocked()`'s `bool` return value is tested via `test al, al; jne`, and `bEnabled` is loaded directly into `CL` (`mov cl, BYTE PTR [esp+0x8]`) right before storing to `[esi+0xa5]` and reloading `ECX = ESI` for the final call.
 */

#include "je_common.h"

class CAurRenderNode {
public:
    uint8_t m_aPad04[0xa1];
    bool m_bRenderFlag;

    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual bool IsStateLocked();

    void PrepareStateUpdate();
    void CommitStateUpdate();
    void SetRenderFlag(bool bEnabled);
};

void CAurRenderNode::SetRenderFlag(bool bEnabled) {
    if (!IsStateLocked()) {
        PrepareStateUpdate();
        m_bRenderFlag = bEnabled;
        CommitStateUpdate();
    }
}
