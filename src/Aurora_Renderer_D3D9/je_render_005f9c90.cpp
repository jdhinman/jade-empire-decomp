// Function: je_render_005f9c90
// Address:  0x005f9c90 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:30.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9c90
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall proximity/containment test (VA 0x005f9c90, 86 bytes, ret 0x10). Computes the 3D displacement vector between the object position m_vPos (offsets +0x08 x, +0x0c y, +0x10 z; preceded by 8 bytes at +0x00..+0x07) and a by-value Vector3 parameter (stack +0x04..+0x0f), then passes &diff in a 12-byte local frame (sub esp, 0xc) to __cdecl length helper je_render_005c09a0 (caller cleans 4 bytes via add esp, 4). Compares the returned ST(0) float distance against radius + 2.0f (radius at stack +0x10) using fcompp / fnstsw ax / test ah, 0x41 (C0|C3), returning int32_t 1 when distance < radius + 2.0f and 0 otherwise. Edge cases: exact boundary equality (distance == radius + 2.0f) and NaN inputs (unordered fcompp sets C0=C2=C3=1, failing test ah, 0x41) both take the jne branch and return 0.
 */

#include "je_common.h"

extern "C" float __cdecl je_render_005c09a0(const Vector3 *v);

struct RendererNode {
    uint32_t pad00;
    uint32_t pad04;
    Vector3 m_vPos;

    int32_t sub_005f9c90(Vector3 pos, float radius);
};

int32_t RendererNode::sub_005f9c90(Vector3 pos, float radius) {
    Vector3 diff;
    diff.x = m_vPos.x - pos.x;
    diff.y = m_vPos.y - pos.y;
    diff.z = m_vPos.z - pos.z;
    return (je_render_005c09a0(&diff) < radius + 2.0f) ? 1 : 0;
}
