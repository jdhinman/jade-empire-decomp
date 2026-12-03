// Function: je_render_0062fe00
// Address:  0x0062fe00 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:27.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fe00
/*
 * Notes:
 * Purpose: Constructor sub_0062fe00 in Aurora_Renderer_D3D9.cpp initializes a 0x68-byte polymorphic render object, binds its vtable, default-constructs embedded transform/state subobjects, stores its primary argument at +0x04, and increments a global live-instance counter. Struct layout: +0x00 vtable pointer; +0x04 uint32_t owner/handle parameter (a); +0x08..+0x1c 24-byte Sub08 block zero-initialized; +0x20..+0x24 two uninitialized dwords; +0x28..+0x30 zero-initialized InitVec3; +0x34..+0x40 InitQuat set to (w=1.0f, x=0, y=0, z=0); +0x44..+0x4c zero-initialized InitVec3; +0x50..+0x58 uninitialized Vector3; +0x5c..+0x64 zero-initialized InitVec3. ABI and codegen rationale: __thiscall member constructor taking two 32-bit stack args (ret 0x8) and returning this in eax. Wrapping +0x08..+0x1c in a subobject with a default constructor prevents MSVC 2003 from sinking the vtable write past +0x08..+0x1c, keeping mov [eax], vftable at instruction 2. Assigning z, y, x, then w=1.0f in InitQuat's body matches the descending store sequence (+0x40, +0x3c, +0x38, +0x34=0x3f800000). Edge cases: the second stack parameter (b) is ignored, fields at +0x20..+0x24 and +0x50..+0x58 remain uninitialized until later writes, and the global counter increment is non-atomic.
 */

#include "je_common.h"

int g_counter = 0;

struct Sub08 {
    uint32_t a, b, c, d, e, f;
    Sub08() : a(0), b(0), c(0), d(0), e(0), f(0) {}
};

struct InitVec3 {
    float x, y, z;
    InitVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct InitQuat {
    float w, x, y, z;
    InitQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

class RenderObj {
public:
    RenderObj(uint32_t a, uint32_t b);
    virtual void vfunc() {}

    uint32_t m_04;
    Sub08    m_08;
    uint32_t m_20;
    uint32_t m_24;
    InitVec3 m_28;
    InitQuat m_34;
    InitVec3 m_44;
    Vector3  m_50;
    InitVec3 m_5c;
};

RenderObj::RenderObj(uint32_t a, uint32_t b)
{
    m_04 = a;
    ++g_counter;
}
