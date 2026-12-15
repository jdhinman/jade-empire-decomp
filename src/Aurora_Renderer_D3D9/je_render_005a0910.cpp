// Function: je_render_005a0910
// Address:  0x005a0910 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:02:37.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0910
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderNode::SetSubObject (VA 0x005a0910, 77 bytes, Aurora_Renderer_D3D9.cpp) manages ownership and replacement of a heap-allocated polymorphic render sub-object attached to a D3D9 Aurora render node (e.g., an auxiliary effect, controller, or shader sub-object).
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x8):
 * - this (ECX -> ESI): CAuroraRenderNode instance
 *   - +0x129 (uint8_t m_bOwnsSubObject): non-zero when this node owns m_pSubObject and is responsible for deleting it upon replacement or teardown.
 *   - +0x20C (CAuroraRenderSubObject* m_pSubObject): pointer to the polymorphic sub-object whose vtable slot 0 is the MSVC scalar deleting destructor (called with flag 1).
 * - pSubObject ([esp+4]): new sub-object pointer to bind, or NULL to clear.
 * - bOwned ([esp+8]): ownership flag recorded alongside pSubObject when non-NULL.
 * 
 * Algorithm & Side Effects:
 * 1. If m_bOwnsSubObject is non-zero and m_pSubObject is non-NULL, invokes `delete m_pSubObject` via its virtual scalar deleting destructor (vtable slot 0 with deleting flag 1).
 * 2. If pSubObject is non-NULL, stores pSubObject at +0x20C and copies bOwned into +0x129.
 * 3. If pSubObject is NULL, clears both +0x20C and +0x129 to 0, preventing dangling ownership flags even if bOwned was non-zero.
 * 
 * Edge Cases & Invariants:
 * Passing the same pointer that is already owned will delete it before reassigning, so callers must avoid self-assignment of an owned sub-object. Passing NULL always clears the ownership byte regardless of bOwned.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 /O2 (/Oy): preserves `this` in ESI across the virtual delete call, emits the standard null-checked `delete` sequence (`test ecx, ecx; je; mov eax, [ecx]; push 1; call [eax]`), and duplicates the 2-instruction epilogue (`pop esi; ret 0x8`) across the non-NULL and NULL branches instead of branching to a shared epilogue.
 */

#include "je_common.h"

class CAuroraRenderSubObject {
public:
    virtual ~CAuroraRenderSubObject();
};

class CAuroraRenderNode {
public:
    unsigned char m_pad000[0x129];
    unsigned char m_bOwnsSubObject;
    unsigned char m_pad12A[0x20C - 0x12A];
    CAuroraRenderSubObject* m_pSubObject;

    void SetSubObject(CAuroraRenderSubObject* pSubObject, unsigned char bOwned);
};

void CAuroraRenderNode::SetSubObject(CAuroraRenderSubObject* pSubObject, unsigned char bOwned) {
    if (m_bOwnsSubObject && m_pSubObject != 0) {
        delete m_pSubObject;
    }
    if (pSubObject != 0) {
        m_pSubObject = pSubObject;
        m_bOwnsSubObject = bOwned;
    } else {
        m_pSubObject = 0;
        m_bOwnsSubObject = 0;
    }
}
