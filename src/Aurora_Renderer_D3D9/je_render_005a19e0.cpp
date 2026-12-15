// Function: je_render_005a19e0
// Address:  0x005a19e0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:10:45.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a19e0
/*
 * Notes:
 * CAuroraMeshNode::IsTransparent is a D3D9 Aurora renderer virtual predicate in Aurora_Renderer_D3D9.cpp that determines whether a renderable mesh node requires alpha-blended transparency sorting.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` enters in ECX pointing to the secondary base subobject `CAuroraRenderable` at offset `+0x10`, 0 stack parameters, returns `int` in EAX).
 * - Multiple inheritance: `CAuroraMeshNode` inherits from a `0x10`-byte primary base `CAuroraBaseNode` (whose vtable at `+0x00` exposes `virtual bool HasRenderFlag(uint32_t)` at offset `+0x60`, slot 24) and secondary interface `CAuroraRenderable` at `+0x10`.
 * - Alpha scalars `m_fAlphaA`, `m_fAlphaB`, and `m_fAlphaC` reside at `+0x12C`, `+0x130`, and `+0x134` relative to the `CAuroraRenderable` subobject (`+0x13C..+0x144` relative to `CAuroraMeshNode`).
 * 
 * Algorithm & Side Effects:
 * 1. Multiplies `m_fAlphaC * m_fAlphaB * m_fAlphaA` on the x87 FPU stack and compares against `0.999f` (`fcomp`, `fnstsw ax`, `test ah, 0x5`, `jnp`). If strictly less than `0.999f`, returns `1`.
 * 2. Otherwise adjusts `this` by `-0x10` to reach the `CAuroraBaseNode` vtable and calls `HasRenderFlag(0x80000000)`. Returns `1` if `true`, else `0`.
 * 
 * Edge Cases & Codegen:
 * - Pure read-only query; short-circuits the virtual flag check whenever the combined alpha is below `0.999f`.
 * - Because `IsTransparent` overrides a virtual slot declared only in the secondary base `CAuroraRenderable`, MSVC 7.1 passes the secondary-base `this` pointer directly and emits `mov eax, [ecx-0x10]; add ecx, -0x10` when dispatching back to the primary base vtable.
 */

#include "je_common.h"

struct CAuroraBaseNode {
    uint32_t m_pad04[3];

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual bool HasRenderFlag(uint32_t nFlag);
};

struct CAuroraRenderable {
    virtual int IsTransparent();
};

struct CAuroraMeshNode : public CAuroraBaseNode, public CAuroraRenderable {
    uint8_t m_pad14[0x128];
    float m_fAlphaA;
    float m_fAlphaB;
    float m_fAlphaC;

    virtual int IsTransparent();
};

int CAuroraMeshNode::IsTransparent() {
    if (m_fAlphaC * m_fAlphaB * m_fAlphaA < 0.999f || HasRenderFlag(0x80000000)) {
        return 1;
    }
    return 0;
}
