// Function: je_crt_0055e7b0
// Address:  0x0055e7b0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:57:02.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e7b0
/*
 * Notes:
 * CGuiEffectBinding::ApplyParameter (VA 0x0055E7B0, 56 bytes, Engine_Runtime_CRT.cpp) forwards a GUI animation/effect value to shader parameter slot 14 (`0x0E`) on the material attached to the owner's render object.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CGuiEffectBinding*`, ECX): Effect/property binding object holding `CGuiElementOwner* m_pOwner` at `+0x28`.
 * - `nUnused` (`int32_t`, `[esp+4]`): First stack parameter, ignored and overwritten with constant `0x0E` during tail-call dispatch.
 * - `nValue` (`int32_t`, `[esp+8]`): Second stack parameter (32-bit scalar or float bit-pattern) forwarded unchanged to the material.
 * - `CGuiElementOwner`: Virtual slot 0 (`vtable+0x00`) returns `CGuiNode*`, which holds `CGuiRenderObject* m_pRenderObject` at `+0x8C`, which in turn holds `CGuiMaterial* m_pMaterial` at `+0x58`.
 * - `CGuiMaterial`: Virtual slot 6 (`vtable+0x18`) is `SetParameter(int32_t nParamId, int32_t nValue)`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_pOwner->GetGuiNode()` via vtable slot 0 and checks whether `m_pRenderObject->m_pMaterial` is non-null.
 * 2. If null, returns immediately (`ret 0x8`).
 * 3. If non-null, re-evaluates `m_pOwner->GetGuiNode()->m_pRenderObject->m_pMaterial` and dispatches `SetParameter(14, nValue)`.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` does not CSE the virtual `GetGuiNode()` call across the branch, invoking it twice, and optimizes the final virtual `SetParameter` call into a sibling tail-call (`pop esi; mov DWORD PTR [esp+0x4], 0xe; jmp DWORD PTR [edx+0x18]`), reusing the caller's 8-byte stack frame.
 */

#include "je_common.h"

class CGuiMaterial {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void SetParameter(int32_t nParamId, int32_t nValue) = 0;
};

struct CGuiRenderObject {
    uint8_t m_pad00[0x58];
    CGuiMaterial* m_pMaterial;
};

struct CGuiNode {
    uint8_t m_pad00[0x8C];
    CGuiRenderObject* m_pRenderObject;
};

class CGuiElementOwner {
public:
    virtual CGuiNode* GetGuiNode() = 0;
};

class CGuiEffectBinding {
public:
    uint8_t m_pad00[0x28];
    CGuiElementOwner* m_pOwner;

    void ApplyParameter(int32_t nUnused, int32_t nValue);
};

void CGuiEffectBinding::ApplyParameter(int32_t nUnused, int32_t nValue) {
    if (m_pOwner->GetGuiNode()->m_pRenderObject->m_pMaterial != 0) {
        m_pOwner->GetGuiNode()->m_pRenderObject->m_pMaterial->SetParameter(0xE, nValue);
    }
}
