// Function: je_crt_0051c5f0
// Address:  0x0051c5f0 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:10:13.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c5f0
/*
 * Notes:
 * RefreshListBoxControlBounds (GUI list-box layout subsystem) iterates over every item in a CGuiListBox and re-applies each control's layout bounds via virtual ApplyBounds for either button controls or label controls.
 * 
 * Parameters & Key Struct Offsets:
 * - pListBox ([esp+0x10] after prologue, cdecl): CGuiListBox* containing m_nItemCount at +0x4F0 and item accessor GetItem(int32_t) at 0x521BD0.
 * - CGuiListItem: virtual +0x40 AsLabelControl(), virtual +0x48 AsButtonControl().
 * - CGuiControlBase: +0x04 SControlBounds m_bounds; virtual +0x6C ApplyBounds(SControlBounds* pBounds, CGuiControlBase* pSource).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i = 0 .. pListBox->m_nItemCount - 1 (skipping the loop and callee-saved pushes of ebx/ebp if count <= 0).
 * 2. Tests pListBox->GetItem(i)->AsButtonControl(). If non-null, calls ApplyBounds(GetBounds(), self) on the button control (re-fetching GetItem(i) and AsButtonControl() for receiver and both arguments).
 * 3. Otherwise tests pListBox->GetItem(i)->AsLabelControl(). If non-null, invokes the same ApplyBounds(GetBounds(), self) sequence on the label control.
 * 
 * Compiler Codegen Notes:
 * Using an inline SControlBounds* GetBounds() { return &m_bounds; } getter reproduces the exact MSVC 7.1 virtual-call argument evaluation order (receiver As* first, arg1 As* second, arg2 As* third), exact spill reuse of the dead pListBox stack slot [esp+0x18], and shared virtual tail dispatch at [eax+0x6C].
 */

#include "je_common.h"

struct SControlBounds {
    int32_t m_nLeft;
};

class CGuiControlBase {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26();
    virtual void ApplyBounds(SControlBounds* pBounds, CGuiControlBase* pSource);

    SControlBounds m_bounds;
    SControlBounds* GetBounds() { return &m_bounds; }
};

class CGuiListItem {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual CGuiControlBase* AsLabelControl();
    virtual void V17();
    virtual CGuiControlBase* AsButtonControl();
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x4F0];
    int32_t m_nItemCount;

    CGuiListItem* GetItem(int32_t nIndex);
};

void RefreshListBoxControlBounds(CGuiListBox* pListBox) {
    for (int32_t i = 0; i < pListBox->m_nItemCount; ++i) {
        if (pListBox->GetItem(i)->AsButtonControl()) {
            pListBox->GetItem(i)->AsButtonControl()->ApplyBounds(
                pListBox->GetItem(i)->AsButtonControl()->GetBounds(),
                pListBox->GetItem(i)->AsButtonControl());
        } else if (pListBox->GetItem(i)->AsLabelControl()) {
            pListBox->GetItem(i)->AsLabelControl()->ApplyBounds(
                pListBox->GetItem(i)->AsLabelControl()->GetBounds(),
                pListBox->GetItem(i)->AsLabelControl());
        }
    }
}
