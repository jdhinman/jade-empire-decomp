// Function: je_crt_0055c260
// Address:  0x0055c260 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:30:37.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c260
/*
 * Notes:
 * CGuiDialogHandler::OnControlHighlight handles a GUI control highlight/focus callback by resolving the control to a text-bearing label and applying a light-gray RGB highlight tint (0.91, 0.91, 0.91) to its embedded text element.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (incoming ECX unused; two 32-bit stack parameters cleaned via ret 0x8).
 * - pControl (CGuiControl*): Source GUI control whose vtable slot at +0x44 (AsLabel) returns a CGuiLabel* or null if unsupported.
 * - pUserData (void*): Unused callback context parameter.
 * - CGuiLabel::m_text (CGuiText) resides at offset +0x1B8; CGuiText::SetColor(const Vector3&) writes the 3-float RGB color into its color field at +0x20 and refreshes its renderable node at +0x34.
 * 
 * Algorithm and side effects:
 * - Invokes pControl->AsLabel() through vtable offset +0x44.
 * - If non-null, constructs a local 12-byte Vector3 initialized to (0.91f, 0.91f, 0.91f) (IEEE-754 0x3F68F5C3) and passes it by reference to pLabel->m_text.SetColor(vColor).
 * 
 * Edge cases and invariants:
 * - Assumes pControl is non-null before dispatching its virtual call; safely no-ops when AsLabel() returns null.
 * 
 * Compiler codegen details:
 * - Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), the 12-byte local Vector3 is allocated via `sub esp, 0xc`, pushed by address before initializing its three fields as immediate 32-bit stores (`0x3f68f5c3`) at `[esp+4]`, `[esp+8]`, and `[esp+0xc]`, avoiding x87 FPU loads.
 */

#include "je_common.h"

struct CGuiText {
    void SetColor(const Vector3& vColor);
};

struct CGuiLabel {
    unsigned char m_pad000[0x1B8];
    CGuiText m_text;
};

class CGuiControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual CGuiLabel* AsLabel() = 0;
};

class CGuiDialogHandler {
public:
    void OnControlHighlight(CGuiControl* pControl, void* pUserData);
};

void CGuiDialogHandler::OnControlHighlight(CGuiControl* pControl, void* pUserData) {
    CGuiLabel* pLabel = pControl->AsLabel();
    if (pLabel) {
        Vector3 vColor;
        vColor.x = 0.91f;
        vColor.y = 0.91f;
        vColor.z = 0.91f;
        pLabel->m_text.SetColor(vColor);
    }
}
