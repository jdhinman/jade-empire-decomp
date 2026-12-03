// Function: je_render_00608360
// Address:  0x00608360 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:23:25.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608360
/*
 * Notes:
 * Purpose: constructor for an Aurora render element (Aurora_Renderer_D3D9.cpp), called from je_render_0060b600. It builds the base with an owner argument, gives the element an empty child-pointer array (reserved to 0), sets scale to 1.0 and a secondary float at +0x54 to 0.25, copies a global default byte into +0x4c, clears three state bytes at +0x58..+0x5a and a cursor/counter at +0x88, then installs the interface vtable at +0x04. Layout facts: base occupies 0x00..0x4b; child array {data,count,capacity} at +0x7c; cursor at +0x88; total at least 0x8c bytes. Exception safety: if Reserve(0) throws, the EH frame destroys the base (state 0). Modding cautions: a mod that adds fields to RenderElementBase shifts every derived offset; the 1.0f/0.25f defaults are literal immediates, so patching them in the binary is a 4-byte change at the two mov DWORD PTR instructions. Compiler note: MSVC .NET 2003 shares one zeroed register (EBX) for all zero stores and the Reserve(0) argument, and orders the inline array's stores by member declaration in the ctor body, not by offset.
 */

#include "je_common.h"

extern uint8_t g_defaultRenderFlag;
extern const void* const g_renderInterfaceVtbl;

struct RenderPtrArray {
    void** m_data;
    uint32_t m_count;
    uint32_t m_capacity;

    void Reserve(uint32_t count);
    RenderPtrArray() {
        m_count = 0;
        m_capacity = 0;
        m_data = 0;
        Reserve(0);
    }
};

struct RenderElementBase {
    uint32_t m_field00;
    const void* m_interfaceVtbl;
    uint32_t m_base08[0x11];
    RenderElementBase(uint32_t owner);
    ~RenderElementBase();
};

struct RenderElement : RenderElementBase {
    uint8_t m_flag4c;
    uint8_t m_pad4d[3];
    float m_scale;
    float m_fade;
    uint8_t m_state58;
    uint8_t m_state59;
    uint8_t m_state5a;
    uint8_t m_pad5b;
    uint32_t m_field5c[8];
    RenderPtrArray m_children;
    uint32_t m_childCursor;

    RenderElement(uint32_t owner);
};

RenderElement::RenderElement(uint32_t owner)
    : RenderElementBase(owner), m_children()
{
    m_childCursor = 0;
    m_flag4c = g_defaultRenderFlag;
    m_state58 = 0;
    m_state59 = 0;
    m_state5a = 0;
    m_scale = 1.0f;
    m_fade = 0.25f;
    m_interfaceVtbl = &g_renderInterfaceVtbl;
}
