// Function: je_render_005e69e0
// Address:  0x005e69e0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:57.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e69e0
/*
 * Notes:
 * Constructor (__thiscall, ret 0x4, returns this in eax) in Aurora_Renderer_D3D9.cpp for a polymorphic D3D9 render item derived from a base class with a virtual destructor. It binds a SceneNode pointer and caches its world-space position. Layout of this (sub_005e69e0): +0x00 vtable pointer, +0x04 SceneNode* m_node, +0x08..+0x13 Vec3Zero m_worldPos (default-initialized to 0, 0, 0 before body execution). Layout of SceneNode (arg0): +0x00 vtable pointer where slot +0x0c (index 3) is __thiscall GetWorldTransform(Vec3Zero* outPos, QuatWXYZ* outRot), +0x08..+0x13 Vec3Zero m_localPos, and +0x38 SceneNode* m_parent. Under MSVC 2003 /EHsc, inheriting a non-trivial virtual destructor combined with the potentially throwing virtual call at +0x0c emits the fs:0x0 SEH frame (0x14 local bytes), spills this at [esp+0x4], and sets EH state [esp+0x20] = 0 before branching. Default-constructing m_worldPos via its member initializer list produces lea eax, [esi+0x8] and [eax+0/4/8] zero stores prior to [esi+0x4] = node. When m_parent == NULL, the fast path copies the 12-byte m_localPos directly without virtual dispatch; otherwise edi is conditionally saved to pass a 16-byte stack identity quaternion (w=1.0f, x=0.0f, y=0.0f, z=0.0f, written z,y,x,w) into node->GetWorldTransform, discarding the orientation. Edge cases: node is assumed non-null (dereferenced unconditionally at +0x38); modders hooking world-transform computation via vtable slot +0x0c should note that root/unparented nodes bypass it and read +0x08 directly.
 */

#include "je_common.h"

struct Vec3Zero {
    float x, y, z;
    Vec3Zero() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct QuatWXYZ {
    float w, x, y, z;
    QuatWXYZ() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct SceneNode {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void GetWorldTransform(Vec3Zero* outPos, QuatWXYZ* outRot);
    uint32_t m_pad04;
    Vec3Zero m_localPos;
    uint8_t m_pad14[0x24];
    SceneNode* m_parent;
};

struct RenderBase {
    RenderBase() {}
    virtual ~RenderBase();
};

struct sub_005e69e0 : public RenderBase {
    SceneNode* m_node;
    Vec3Zero m_worldPos;
    sub_005e69e0(SceneNode* node);
    virtual ~sub_005e69e0();
};

sub_005e69e0::sub_005e69e0(SceneNode* node)
{
    m_node = node;
    if (node->m_parent == 0) {
        m_worldPos = node->m_localPos;
    } else {
        QuatWXYZ orient;
        node->GetWorldTransform(&m_worldPos, &orient);
    }
}
