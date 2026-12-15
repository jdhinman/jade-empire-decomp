// Function: je_crt_0055cd00
// Address:  0x0055cd00 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:34:21.963Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cd00
/*
 * Notes:
 * CGuiContainer::SetExtent is a virtual UI layout override in Engine_Runtime_CRT.cpp (69 bytes, VA 0x0055cd00, __thiscall taking const CGuiExtent* pExtent with ret 0x4). It updates the container's own bounding extent via its base CGuiControl implementation and then resizes an embedded child control to fill the container in local (0, 0)-origin coordinates.
 * 
 * Parameters, layout, and behavior:
 * - pExtent (stack arg +0x4): pointer to a 16-byte CGuiExtent struct { int32_t m_nLeft (+0x0), m_nTop (+0x4), m_nWidth (+0x8), m_nHeight (+0xc) }.
 * - Calls base CGuiControl::SetExtent(pExtent) (0x0051b8c0), which copies all four 32-bit fields into the control's extent member at this+0x04.
 * - Allocates a 16-byte local CGuiExtent on the stack (sub esp, 0x10), initializes m_nLeft = 0 and m_nTop = 0, and copies m_nWidth (pExtent+0x8) and m_nHeight (pExtent+0xc).
 * - Dispatches a virtual call through vtable slot 1 (+0x04, SetExtent) on the embedded child CGuiControl subobject located at this+0xd4, passing &childExtent.
 * 
 * MSVC 7.1 (/O2) codegen: MSVC preserves virtual dispatch on embedded member subobjects (loading the vtable pointer from [esi+0xd4] before passing lea ecx, [esi+0xd4]), reuses a single xor eax, eax to zero both m_nLeft and m_nTop, and interleaves the pExtent->m_nHeight load into ECX with the vtable fetch for zero-stall scheduling.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void SetExtent(const CGuiExtent* pExtent);

    uint8_t m_pad04[0xd0];
};

class CGuiContainer : public CGuiControl {
public:
    CGuiControl m_childControl;

    virtual void SetExtent(const CGuiExtent* pExtent);
};

void CGuiContainer::SetExtent(const CGuiExtent* pExtent) {
    CGuiControl::SetExtent(pExtent);

    CGuiExtent childExtent;
    childExtent.m_nLeft = 0;
    childExtent.m_nTop = 0;
    childExtent.m_nWidth = pExtent->m_nWidth;
    childExtent.m_nHeight = pExtent->m_nHeight;
    m_childControl.SetExtent(&childExtent);
}
