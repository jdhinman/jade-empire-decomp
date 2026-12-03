// Function: je_render_0059e0a0
// Address:  0x0059e0a0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:58.035Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059e0a0
/*
 * Notes:
 * Purpose: Copies transform and state fields into a D3D9 renderer object (Aurora_Renderer_D3D9.cpp) from its linked source descriptor pointed to by m_pSource. Struct offsets on this (RendererObj): +0x04 m_pSource (SourceData*), +0x08 m_vec (Vector3, 12B), +0x14 m_quat (Quaternion, 16B), +0x24 m_val24 (uint32_t, 4B), +0x44 m_val44, +0x48 m_val48, +0x4c m_val4c. Struct offsets on SourceData: +0x10 m_vec (Vector3), +0x1c m_quat (Quaternion), +0x34 m_val34, +0x4c m_val4c, +0x50 m_val50, +0x54 m_val54. ABI & codegen rationale: Implemented as a void __thiscall member function (this in ECX, 0 stack args). Caching m_pSource in EAX and assigning the three scalar fields (0x44<-0x50, 0x4c<-0x4c, 0x48<-0x54) before the POD struct copies (Vector3 and Quaternion) matches MSVC 7.1's lazy push esi/push edi placement, lea-based 12B/16B block copies, and final EAX reuse for +0x24<-+0x34. Edge cases: Dereferences m_pSource unconditionally without a null pointer check, so callers must ensure m_pSource is initialized.
 */

#include "je_common.h"

struct SourceState {
    uint8_t pad0[0x10];
    Vector3 position;
    Quaternion orientation;
    uint8_t pad2c[0x8];
    uint32_t field_34;
    uint8_t pad38[0x14];
    uint32_t field_4c;
    uint32_t field_50;
    uint32_t field_54;
};

struct RendererNode {
    uint32_t vtbl;
    SourceState* m_pSource;
    Vector3 m_position;
    Quaternion m_orientation;
    uint32_t m_field24;
    uint8_t pad28[0x1c];
    uint32_t m_field44;
    uint32_t m_field48;
    uint32_t m_field4c;

    void sub_0059e0a0();
};

void RendererNode::sub_0059e0a0() {
    SourceState* src = m_pSource;
    m_field44 = src->field_50;
    m_field4c = src->field_4c;
    m_field48 = src->field_54;
    m_position = src->position;
    m_orientation = src->orientation;
    m_field24 = src->field_34;
}
