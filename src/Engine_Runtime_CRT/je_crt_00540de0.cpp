// Function: je_crt_00540de0
// Address:  0x00540de0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:40:38.417Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540de0
/*
 * Notes:
 * CGuiPanel::GetEffectiveHeight is a GUI layout helper in Engine_Runtime_CRT.cpp that resolves the vertical height (in virtual 640x480 GUI coordinates) of a panel or control, falling back to the standard 480-pixel screen height when the panel is unparented or lacks a custom-bounds flag.
 * 
 * Parameters and layout: uses __thiscall with the CGuiPanel pointer in ECX and zero stack arguments, returning int32_t height in EAX. Offset +0x00 holds the polymorphic vtable pointer (with virtual slot 16 at +0x40 querying whether the panel has an active parent/container), offset +0xDC holds int32_t m_nHeight, and offset +0x10C holds uint32_t m_nFlags (bit 1 / mask 0x2 indicating that m_nHeight overrides the default 480-pixel screen height).
 * 
 * Algorithm and invariants: initializes nHeight to 480 (0x1E0), invokes virtual slot 16 (GetParent), and checks both that the result is non-null and that bit 0x2 of m_nFlags (+0x10C) is set. Only when both conditions hold does it return m_nHeight (+0xDC); otherwise it returns 480. No fields are modified.
 * 
 * Codegen: compiled as a 41-byte __thiscall saving ESI (this) and EDI (default height 0x1E0 across the virtual call). MSVC 7.1 loads 0x1E0 into EDI before calling [eax+0x40], short-circuits both branches to the fallback epilogue, and tail-duplicates POP EDI / POP ESI / RET on the override path.
 */

#include "je_common.h"

class CGuiPanel {
public:
    uint8_t m_pad04[0xD8];
    int32_t m_nHeight;
    uint8_t m_padE0[0x2C];
    uint32_t m_nFlags;

    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void* GetParent() { return 0; }

    int32_t GetEffectiveHeight();
};

int32_t CGuiPanel::GetEffectiveHeight() {
    int32_t nHeight = 480;
    if (GetParent() != 0 && (m_nFlags & 0x2) != 0) {
        nHeight = m_nHeight;
    }
    return nHeight;
}
