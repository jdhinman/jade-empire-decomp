// Function: je_ui_0052cb40
// Address:  0x0052cb40 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:03:03.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052cb40
/*
 * Notes:
 * Role & Subsystem: Composite GUI control update/dispatch method in UI_GUI_Menus.cpp that conditionally propagates a state/context parameter to an embedded child widget before delegating to the base GUI control implementation.
 * 
 * Parameters & Struct Layout: Standard __thiscall (control instance in ECX, single 32-bit context/parameter pContext on stack, callee cleans 4 bytes via ret 0x4). Inspects bit 0 of the flags field m_nFlags at offset +0x38 and accesses an embedded polymorphic CGuiChildWidget subobject at offset +0xA8 (with vtable pointer at +0xA8 and virtual method UpdateState at vtable slot 3, offset +0xC).
 * 
 * Algorithm & Side Effects: Tests bit 0 of m_nFlags (+0x38). When set, dispatches virtual UpdateState(pContext) on the embedded child widget at +0xA8 (this + 0xA8). Regardless of the flag state, then calls the non-virtual base method UpdateBase(pContext) (at 0x51efe0) on the control itself.
 * 
 * Edge Cases & Invariants: Because m_ChildWidget is embedded directly inside CGuiCompositeControl rather than heap-allocated, no null check is needed on +0xA8; however, its vtable at +0xA8 must be initialized whenever bit 0 of m_nFlags is set. Base UpdateBase always executes even if the child widget is inactive.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) preserves this in ESI and pContext in EDI across both calls, narrows (m_nFlags & 1) to a single byte test (test BYTE PTR [esi+0x38], 0x1) interleaved with push edi / mov edi, [esp+0xc] before je, computes the subobject this pointer via lea ecx, [esi+0xa8], and finishes with pop edi, pop esi, ret 0x4.
 */

#include "je_common.h"

class CGuiChildWidget {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void UpdateState(void* pContext);
};

class CGuiBaseControl {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;            // +0x38
    unsigned char m_pad3C[0x6C];

    void UpdateBase(void* pContext);
};

class CGuiCompositeControl : public CGuiBaseControl {
public:
    CGuiChildWidget m_ChildWidget; // +0xA8

    void UpdateComposite(void* pContext);
};

void CGuiCompositeControl::UpdateComposite(void* pContext) {
    if (m_nFlags & 1) {
        CGuiChildWidget* pChild = &m_ChildWidget;
        pChild->UpdateState(pContext);
    }
    UpdateBase(pContext);
}
