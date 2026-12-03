// Function: je_render_005e1760
// Address:  0x005e1760 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:27.285Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1760
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005e1760, 81 bytes, 0 stack args, tail-calling a 0-arg void member on this). Purpose: computes a scaled 3D vector from an attached data block and stores it at this+0x44 before invoking Update(). Struct offsets: this+0x04 is DataBlock* m_pData (containing Vector3 m_vBase at +0x3c..+0x44), this+0x38 is TargetObj* m_pTarget (containing float m_fScale at +0x238), and this+0x44 is Vector3 m_vScaled (+0x44..+0x4c). ABI and codegen rationale: caching m_pTarget into EDX and m_pData into EAX before the null check causes MSVC 2003 to keep direct [eax+0x3c]/[eax+0x40]/[eax+0x44] addressing instead of computing &m_vBase via add eax, 0x3c; constructing a local 12-byte Vector3 on the stack (sub esp, 0xc) produces the x87 ST(0) duplication/fmul/fstp sequence, the 3-dword copy into [ecx+0x44], and the final add esp, 0xc + jmp tail call. Edge cases: a null m_pTarget gracefully defaults the scale factor to 1.0f, whereas m_pData is dereferenced unconditionally and must be non-null.
 */

#include "je_common.h"

struct DataBlock {
    uint8_t pad00[0x3c];
    Vector3 m_vBase;
};

struct TargetObj {
    uint8_t pad00[0x238];
    float m_fScale;
};

struct RendererNode {
    uint32_t m_nField00;
    DataBlock* m_pData;
    uint8_t pad08[0x30];
    TargetObj* m_pTarget;
    uint8_t pad3c[0x08];
    Vector3 m_vScaled;

    void Update();
    void sub_005e1760();
};

void RendererNode::sub_005e1760() {
    TargetObj* target = m_pTarget;
    DataBlock* data = m_pData;
    float scale = target ? target->m_fScale : 1.0f;
    Vector3 r;
    r.x = data->m_vBase.x * scale;
    r.y = data->m_vBase.y * scale;
    r.z = data->m_vBase.z * scale;
    m_vScaled = r;
    Update();
}
