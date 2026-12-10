// Function: je_render_00635290
// Address:  0x00635290 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:32:53.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00635290
/*
 * Notes:
 * CAurRenderMaterialState::operator= (Aurora D3D9 renderer / render-state block copy subsystem) performs a field-by-field copy assignment of a render material state record containing four 24-byte stage blocks, two 3D color/vector properties, an enable flag, and blend/sort metadata.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): destination CAurRenderMaterialState instance (returned in eax as *this).
 * - other ([esp+0xC] after pushes): const CAurRenderMaterialState& source (callee cleans 4 bytes via ret 0x4).
 * - Copied layout:
 *   - +0x04: uint32_t m_nFlags
 *   - +0x08, +0x20, +0x38, +0x50: four 24-byte (6-dword) SRenderStageBlock structs (m_stage0..m_stage3)
 *   - +0x68: uint8_t m_bEnabled (with 3 bytes struct padding at +0x69..+0x6B)
 *   - +0x6C, +0x78: two 12-byte SRenderVec3 structs (m_vDiffuse, m_vSpecular)
 *   - +0x84: uint32_t m_nBlendMode; +0x88: uint32_t m_nSortOrder
 * 
 * Algorithm & Side Effects:
 * Copies every non-vtable field sequentially from other to *this with no branches or function calls, preserving the vtable/header word at +0x00, and returns *this.
 * 
 * Compiler Codegen Notes:
 * Modeling the four 24-byte regions and two 12-byte regions as embedded POD sub-structs reproduces MSVC 7.1's exact inline unrolled 6-dword and 3-dword lea/mov copy sequences using esi/edi without emitting rep movsd.
 */

#include "je_common.h"

struct SRenderStageBlock {
    uint32_t m_aWords[6];
};

struct SRenderVec3 {
    float x;
    float y;
    float z;
};

class CAurRenderMaterialState {
public:
    uint32_t m_pad00;
    uint32_t m_nFlags;
    SRenderStageBlock m_stage0;
    SRenderStageBlock m_stage1;
    SRenderStageBlock m_stage2;
    SRenderStageBlock m_stage3;
    uint8_t m_bEnabled;
    uint8_t m_pad69[3];
    SRenderVec3 m_vDiffuse;
    SRenderVec3 m_vSpecular;
    uint32_t m_nBlendMode;
    uint32_t m_nSortOrder;

    CAurRenderMaterialState& operator=(const CAurRenderMaterialState& other);
};

CAurRenderMaterialState& CAurRenderMaterialState::operator=(const CAurRenderMaterialState& other) {
    m_nFlags = other.m_nFlags;
    m_stage0 = other.m_stage0;
    m_stage1 = other.m_stage1;
    m_stage2 = other.m_stage2;
    m_stage3 = other.m_stage3;
    m_bEnabled = other.m_bEnabled;
    m_vDiffuse = other.m_vDiffuse;
    m_vSpecular = other.m_vSpecular;
    m_nBlendMode = other.m_nBlendMode;
    m_nSortOrder = other.m_nSortOrder;
    return *this;
}
