// Function: je_render_005b1dd0
// Address:  0x005b1dd0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:44.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1dd0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall derived constructor (VA 0x005B1DD0, 85 bytes, ret 0x4) for a 0x44-byte (68-byte) D3D9 render object subclass. The base constructor CRenderObjectBase::CRenderObjectBase(void *owner) is inlined into the derived constructor: it first writes the base vftable at +0x00, runs default constructors for three embedded subobjects—a 3-float vector at +0x08..+0x10 (zeroed), a 4-float quaternion-like struct at +0x14..+0x20 (z, y, x zeroed in reverse order, w set to 1.0f / 0x3F800000), and an 8-byte pair at +0x2C..+0x30 (zeroed in reverse order)—and then executes the base body. The base body preserves ecx=0 and edx=0x3f800000 across subobject initialization, forcing MSVC to spill/save esi at insn 14 to store the owner argument at +0x04, sets float +0x24 to 1.0f, byte +0x28 to 0, dwords +0x34..+0x40 to 0, and increments the global instance counter (add ds:<addr>, 1). Finally, the derived constructor overwrites +0x00 with the derived vftable and returns `this` in eax; MSVC keeps both vftable stores because the base constructor modifies object fields and global state before the derived vftable write. Edge cases: no null check on `owner` (+0x04), and the global counter increment is non-atomic.
 */

#include "je_common.h"

extern uint32_t g_nD3D9ObjectCount;

struct RenderVec3 {
    float x, y, z;
    RenderVec3() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct RenderQuat {
    float w, x, y, z;
    RenderQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct RenderPair {
    uint32_t a, b;
    RenderPair() { b = 0; a = 0; }
};

class CRenderObjectBase {
public:
    virtual ~CRenderObjectBase() {}
    void *m_pOwner;
    RenderVec3 m_vPosition;
    RenderQuat m_qOrientation;
    float m_fScale;
    uint8_t m_bFlags;
    RenderPair m_pairState;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;

    CRenderObjectBase(void *owner);
};

CRenderObjectBase::CRenderObjectBase(void *owner) {
    m_pOwner = owner;
    m_fScale = 1.0f;
    m_bFlags = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField3C = 0;
    m_nField40 = 0;
    g_nD3D9ObjectCount++;
}

class CD3D9RenderObject : public CRenderObjectBase {
public:
    virtual ~CD3D9RenderObject() {}
    CD3D9RenderObject(void *owner);
};

CD3D9RenderObject::CD3D9RenderObject(void *owner) : CRenderObjectBase(owner) {
}
