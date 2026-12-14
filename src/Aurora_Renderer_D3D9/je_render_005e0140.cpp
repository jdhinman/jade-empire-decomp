// Function: je_render_005e0140
// Address:  0x005e0140 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:41:03.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0140
/*
 * Notes:
 * Role & Subsystem: Floating-point property getter on a renderer scene/visual node in Aurora_Renderer_D3D9.cpp (VA 0x005E0140, 46 bytes). Queries an attached render object's virtual active-state predicate before returning its cached float parameter, defaulting to 0.0f when absent or inactive.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args) returning an IEEE-754 single-precision float on the x87 FPU stack (ST(0)). The owning CAuroraSceneNode stores a CAuroraRenderObject* pointer m_pRenderObject at offset +0x210. CAuroraRenderObject exposes a virtual int32 predicate at vtable offset +0x1C (slot 7) and stores a float field m_fValue at offset +0x30.
 * 
 * Algorithm, Side Effects & Edge Cases: Preserves ESI for `this`. First checks whether m_pRenderObject (+0x210) is non-null; if null, branches directly to the fallback path returning 0.0f. Otherwise reloads m_pRenderObject into ECX and invokes vtable[7] (+0x1C). If the virtual call returns zero, returns 0.0f; otherwise reloads m_pRenderObject (+0x210) because the virtual call may alias or modify object state, loads float m_fValue (+0x30) into ST(0), and returns.
 * 
 * Compiler Codegen: Under MSVC 7.1 /O2 /G7, `return 0.0f` loads from a .rdata float constant via `fld DWORD PTR ds:<addr>` (0x006E1848) instead of `fldz`, and m_pRenderObject is reloaded from [esi+0x210] across the virtual call due to potential aliasing.
 */

#include "je_common.h"

class CAuroraRenderObject {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int32_t IsActive() = 0;

    uint8_t m_pad04[0x2C];
    float m_fValue;
};

class CAuroraSceneNode {
public:
    uint8_t m_pad00[0x210];
    CAuroraRenderObject* m_pRenderObject;

    float GetActiveObjectValue();
};

float CAuroraSceneNode::GetActiveObjectValue() {
    if (m_pRenderObject != 0 && m_pRenderObject->IsActive() != 0) {
        return m_pRenderObject->m_fValue;
    }
    return 0.0f;
}
