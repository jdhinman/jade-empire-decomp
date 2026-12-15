// Function: je_ui_005276a0
// Address:  0x005276a0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:56:06.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005276a0
/*
 * Notes:
 * CGuiControl::SetColor (VA 0x005276A0, 56 bytes, UI_GUI_Menus.cpp) updates the 3-component floating-point color vector stored on a GUI control and propagates the updated value to its underlying render material when attached.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CGuiControl*`, ECX): GUI control instance containing `Vector3 m_vColor` (12 bytes: R/G/B floats) at `+0x20` and `CGuiRenderNode* m_pRenderNode` at `+0x34`.
 * - `vColor` (`const Vector3&`, `[esp+4]`): Reference to the 3-float color vector to assign.
 * - `CGuiRenderNode`: Contains `CGuiMaterial* m_pMaterial` at `+0x58`, whose virtual table slot 2 (`vtable+0x08`) is `SetColor(const Vector3&)`.
 * 
 * Algorithm & Side Effects:
 * 1. Performs a 3-dword aggregate assignment copying `vColor` into `this->m_vColor` (`+0x20..+0x2B`).
 * 2. Checks that `m_pRenderNode != NULL` and `m_pRenderNode->m_pMaterial != NULL`.
 * 3. If both pointers are valid, invokes `m_pRenderNode->m_pMaterial->SetColor(m_vColor)` via virtual dispatch (`call DWORD PTR [esi+0x8]`), passing `&this->m_vColor` (`edx`) as the reference argument.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` unrolls the 12-byte `Vector3` struct copy into three dword load/store pairs using `edi` and `eax` while holding `&m_vColor` in both `edx` and `esi`, then reuses `edx` directly for the virtual call argument push without recomputing `ecx+0x20`.
 */

#include "je_common.h"

class CGuiMaterial {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void SetColor(const Vector3& vColor) = 0;
};

struct CGuiRenderNode {
    uint8_t m_pad00[0x58];
    CGuiMaterial* m_pMaterial;
};

class CGuiControl {
public:
    uint8_t m_pad00[0x20];
    Vector3 m_vColor;
    uint8_t m_pad2C[0x08];
    CGuiRenderNode* m_pRenderNode;

    void SetColor(const Vector3& vColor);
};

void CGuiControl::SetColor(const Vector3& vColor) {
    m_vColor = vColor;
    if (m_pRenderNode != 0 && m_pRenderNode->m_pMaterial != 0) {
        m_pRenderNode->m_pMaterial->SetColor(m_vColor);
    }
}
