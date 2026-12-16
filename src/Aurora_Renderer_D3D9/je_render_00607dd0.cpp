// Function: je_render_00607dd0
// Address:  0x00607dd0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:09:37.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607dd0
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Render Object Pass Classification (Aurora_Renderer_D3D9.cpp). Function je_render_00607dd0 (VA 0x00607DD0, 112 bytes) is a read-only __thiscall predicate CAurMeshNode::RequiresSpecialRenderPass() that determines whether this polymorphic render object or any of its attached mesh parts/sub-objects requires special render-pass handling.
 * 
 * ABI & Register Mapping: __thiscall with 0 stack arguments (plain ret). `this` enters in ECX and is saved in ESI across the virtual calls. Return value is a 1-byte C++ bool in AL (1 for true, 0 for false). Inside the attachment loop, EDI is lazily pushed after the early checks, ECX caches m_nPartCount, EAX holds loop index `i`, ESI advances as pointer cursor over m_pParts, EDX hoists the bitmask immediate 0x800, and EDI loads each CAurMeshPart*.
 * 
 * Struct Layouts & Relationships: CAurMeshNode has its vtable pointer at +0x00 (with virtual bool HasRenderFlag(unsigned int) at vtable offset +0x60, slot 24 — the same flag query slot used by sibling helper je_render_0059eb10 which tests flags 0x10 and 0x20), CAurMeshPart** m_pParts at +0x268, and int m_nPartCount at +0x26C (matching sibling je_render_00607e40, which ORs bitflags into the last entry's +0x14 field). Each CAurMeshPart has unsigned int m_nFlags at +0x14. Callee: je_render_0059eb10 (HasDynamicMaterial / HasCombinedCapability, testing flags 0x10 and 0x20 via vtable +0x60).
 * 
 * Algorithm & Edge Cases: Short-circuit tests HasRenderFlag(0x1), HasRenderFlag(0x800000), HasRenderFlag(0x8000), and je_render_0059eb10 (flags 0x10 | 0x20). If any returns true, returns true immediately without touching m_pParts. Otherwise iterates i in [0, m_nPartCount) (safely returning false if m_nPartCount <= 0) and returns true on the first part whose m_nFlags has bit 0x800 set.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Combining all four early predicates into a single `if (HasRenderFlag(0x1) || HasRenderFlag(0x800000) || HasRenderFlag(0x8000) || HasDynamicMaterial()) return true;` lets VC7.1 share the single early `mov al, 1; pop esi; ret` epilogue before lazily spilling EDI for the loop, hoist constant 0x800 into EDX outside the loop, and emit the exact 48-instruction / 112-byte sequence.
 */

#include "je_common.h"

struct CAurMeshPart {
    unsigned char m_pad00[0x14];
    unsigned int m_nFlags;
};

class CAurMeshNode {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void vfn50();
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual bool HasRenderFlag(unsigned int nFlag);

    unsigned char m_pad04[0x264];
    CAurMeshPart** m_pParts;
    int m_nPartCount;

    bool HasDynamicMaterial();
    bool RequiresSpecialRenderPass();
};

bool CAurMeshNode::RequiresSpecialRenderPass() {
    if (HasRenderFlag(0x1) || HasRenderFlag(0x800000) || HasRenderFlag(0x8000) || HasDynamicMaterial()) {
        return true;
    }
    for (int i = 0; i < m_nPartCount; ++i) {
        if ((m_pParts[i]->m_nFlags & 0x800) != 0) {
            return true;
        }
    }
    return false;
}
