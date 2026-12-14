// Function: je_render_0059f3d0
// Address:  0x0059f3d0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:33:28.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f3d0
/*
 * Notes:
 * Updates a normalized [0.0, 1.0] float parameter on an Aurora renderer controller's lazily allocated sub-state object, initializing the sub-state via a virtual factory method if it has not yet been created.
 * 
 * Parameters & Struct Layout:
 * - this (CRenderNodeController* in ECX): SRenderSubState* m_pSubState at offset +0x70; virtual bool EnsureSubState(int nArg0, int nArg1) at vtable +0x24 (slot 9).
 * - SRenderSubState: float m_fNormalizedParam at offset +0x0c.
 * - nArg0, nArg1 (int): parameters forwarded to EnsureSubState when m_pSubState is null.
 * - fValue (float): candidate normalized parameter value; only written if 0.0f <= fValue <= 1.0f.
 * 
 * Algorithm & Side Effects:
 * - If m_pSubState is NULL, invokes virtual EnsureSubState(nArg0, nArg1); if that returns true, reloads m_pSubState and writes fValue to m_fNormalizedParam when fValue >= 0.0f && fValue <= 1.0f.
 * - If m_pSubState is already non-null, checks fValue >= 0.0f && fValue <= 1.0f directly and writes fValue into m_pSubState->m_fNormalizedParam.
 * - Out-of-range values (< 0.0f, > 1.0f, or NaN) are silently ignored.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 keeps the if/else paths separate rather than merging the inline SetNormalizedParam call, reloading m_pSubState from [esi+0x70] after the virtual call in the null path while reusing ECX directly in the non-null path.
 */

#include "je_common.h"

struct SRenderSubState {
    unsigned char m_pad00[0xc];
    float m_fNormalizedParam;

    void SetNormalizedParam(float fValue) {
        if (fValue >= 0.0f && fValue <= 1.0f) {
            m_fNormalizedParam = fValue;
        }
    }
};

class CRenderNodeController {
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0;
    virtual bool EnsureSubState(int nArg0, int nArg1) = 0;

    unsigned char m_pad04[0x6c];
    SRenderSubState* m_pSubState;

    void SetSubStateParam(int nArg0, int nArg1, float fValue);
};

void CRenderNodeController::SetSubStateParam(int nArg0, int nArg1, float fValue) {
    if (m_pSubState == NULL) {
        if (EnsureSubState(nArg0, nArg1)) {
            m_pSubState->SetNormalizedParam(fValue);
        }
    } else {
        m_pSubState->SetNormalizedParam(fValue);
    }
}
