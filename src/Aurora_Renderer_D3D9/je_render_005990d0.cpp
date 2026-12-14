// Function: je_render_005990d0
// Address:  0x005990d0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:25.654Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005990d0
/*
 * Notes:
 * CAurRenderNode::IsPrimaryRenderFlagActive (Aurora_Renderer_D3D9.cpp, VA 0x005990d0, 32 bytes) checks whether a D3D9 render node is currently renderable and has its primary byte flag at offset +0xac enabled.
 * 
 * Role & Subsystem:
 * Part of the Aurora Direct3D 9 scene/render node hierarchy (`Aurora_Renderer_D3D9.cpp`). Acts as a lightweight boolean-style state query returning 1 (`TRUE`) when both the virtual renderability predicate (vtable slot 6 at +0x18) and the node's local flag byte at +0xac are non-zero. Sibling to `IsSecondaryRenderFlagActive` (0x00599160), which performs the same check against the adjacent flag byte at +0xad.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurRenderNode` instance.
 * - `+0x00`: vtable pointer; slot 6 (`+0x18`) is a zero-argument virtual predicate `bool IsRenderable()` returning its boolean result in AL.
 * - `+0xac` (`m_bFlagAC`): 1-byte boolean flag indicating whether the primary render state/pass option is enabled on this node.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `this->IsRenderable()` via vtable offset `+0x18` and tests `al`.
 * 3. If `IsRenderable()` returns false, or if `BYTE PTR [esi+0xac] == 0`, returns 0 (`xor eax, eax`).
 * 4. Otherwise returns 1 (`mov eax, 1`). Pure read-only query with no state mutations beyond any side effects of the virtual predicate.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with `esi` preserving `this` across the virtual call. Both failure branches share the `xor eax, eax; pop esi; ret` epilogue while the true branch emits an inline `mov eax, 1; pop esi; ret`.
 */

class CAurRenderNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual bool IsRenderable();

    unsigned char m_pad04[0xa8];
    unsigned char m_bFlagAC;
    unsigned char m_bFlagAD;

    int IsPrimaryRenderFlagActive();
};

int CAurRenderNode::IsPrimaryRenderFlagActive() {
    if (IsRenderable() && m_bFlagAC != 0) {
        return 1;
    }
    return 0;
}
