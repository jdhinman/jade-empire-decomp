// Function: je_render_005b3aa0
// Address:  0x005b3aa0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:12.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3aa0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall constructor (VA 0x005B3AA0, 87 bytes, ret 0x4, returns `this` in EAX) for an 88-byte (0x58) D3D9 render node derived from a 60-byte (0x3C) base class (`je_render_005a2740`). Struct layout: +0x00 `uint32_t m_nType` (overwritten to 0x1001 after base construction, indicating node type tag rather than a vtable pointer), +0x04..+0x3B base class fields, +0x3C `uint8_t m_bFlag3C` (0), +0x3D `uint8_t m_bFlag3D` (0), +0x40..+0x4B `CVector3 m_vPos` (default-constructed to 0,0,0 in the initializer list and reassigned in the body via an inlined helper returning a 12-byte vector by value, which explains the 0xC-byte local return buffer `[esp+0x4..0xC]` and `ecx`/`edx`/`eax` copy scheduling), and +0x4C..+0x57 `Vector3 m_vScale` initialized to (1.0f, 1.0f, 1.0f) in y, x, z store order (+0x50, +0x4C, +0x54). Edge cases: `pParent` is forwarded directly to the base constructor without null checks.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

inline CVector3 MakeZeroVec() {
    CVector3 v;
    return v;
}

struct CBaseNode {
    uint32_t m_nType;
    uint8_t m_pad04[0x38];
    CBaseNode(void* pParent);
};

struct CD3D9RenderNode : public CBaseNode {
    uint8_t m_bFlag3C;
    uint8_t m_bFlag3D;
    CVector3 m_vPos;
    Vector3 m_vScale;

    CD3D9RenderNode(void* pParent);
};

CD3D9RenderNode::CD3D9RenderNode(void* pParent) : CBaseNode(pParent) {
    m_bFlag3C = 0;
    m_bFlag3D = 0;
    m_vPos = MakeZeroVec();
    m_vScale.y = 1.0f;
    m_vScale.x = 1.0f;
    m_vScale.z = 1.0f;
    m_nType = 0x1001;
}
