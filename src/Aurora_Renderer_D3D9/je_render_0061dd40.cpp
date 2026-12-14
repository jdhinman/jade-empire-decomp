// Function: je_render_0061dd40
// Address:  0x0061dd40 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:42:32.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061dd40
/*
 * Notes:
 * CAuroraNode::UpdateInheritedParam is a model-node initialization pass callback in Aurora_Renderer_D3D9.cpp (called from 0x005a11f0 and 0x0062f3a0) that resolves an uninitialized per-node floating-point attribute by walking up the owning model's supermodel hierarchy.
 * 
 * Parameters and layout: uses __thiscall with the CAuroraNode pointer in ECX, int32_t nPass at [esp+0x4], and an unused void* pContext at [esp+0x8] (ret 0x8, matching the virtual/traversal callback signature). Within CAuroraNode, offset +0x08 holds CAuroraModel* m_pModel (whose supermodel pointer m_pSuperModel sits at +0x64), and offset +0x38 holds the 32-bit float attribute m_fInheritedParam (tested via its raw IEEE-754 bit pattern 0x501502F9, corresponding to 1.0e10f as an unset sentinel).
 * 
 * Algorithm and invariants: only executes when nPass == 1 and the raw bits at +0x38 equal the 0x501502F9 sentinel. When both hold, it calls ResolveSuperModelParam (0x0061db00) with (m_pModel->m_pSuperModel, this) and stores the returned x87 ST(0) float into [this+0x38]. All other passes or already-initialized nodes return immediately without touching m_pModel.
 * 
 * Codegen: compiled as a 41-byte __thiscall (ret 0x8) saving only ESI. MSVC 7.1 tests [esp+0x4] == 1 before saving ESI's value from ECX, performs an integer CMP against 0x501502F9 at [esi+0x38], pushes (this, m_pModel->m_pSuperModel), calls 0x0061db00, and stores the float return value with FSTP DWORD PTR [esi+0x38].
 */

#include "je_common.h"

struct CAuroraModel {
    uint8_t m_pad00[0x64];
    CAuroraModel* m_pSuperModel;
};

class CAuroraNode {
public:
    uint8_t m_pad00[0x08];
    CAuroraModel* m_pModel;
    uint8_t m_pad0C[0x2C];
    union {
        float m_fInheritedParam;
        uint32_t m_nInheritedParamBits;
    };

    float ResolveSuperModelParam(CAuroraModel* pSuperModel, CAuroraNode* pNode);
    void UpdateInheritedParam(int32_t nPass, void* pContext);
};

void CAuroraNode::UpdateInheritedParam(int32_t nPass, void* pContext) {
    if (nPass == 1 && m_nInheritedParamBits == 0x501502F9U) {
        m_fInheritedParam = ResolveSuperModelParam(m_pModel->m_pSuperModel, this);
    }
}
