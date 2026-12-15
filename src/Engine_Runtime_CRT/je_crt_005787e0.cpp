// Function: je_crt_005787e0
// Address:  0x005787e0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:36:03.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005787e0
/*
 * Notes:
 * Role and subsystem:
 * UI/panel action callback `CEquipmentSwapPanel::OnSwapAction` (Engine_Runtime_CRT.cpp) that swaps the slot value at `+0x4C` between the currently selected slot control and an embedded default slot control, refreshes the display if values changed, and restores focus on the display controller.
 * 
 * Struct layout and offsets (`CEquipmentSwapPanel`):
 * - +0x28 (4 bytes): `CSlotDisplayController* m_pDisplayController` — receives `SetActiveFocus(m_nDefaultFocusId)` (0x0051da10) at the end of every invocation.
 * - +0x2C (4 bytes): `CEquipmentSlotControl* m_pSelectedSlot` — pointer to the currently selected slot control.
 * - +0xFD0: `CEquipmentSlotControl m_DefaultSlot` — embedded default slot control with `int m_nSlotValue` at offset `+0x4C` (panel offset `+0x101C`).
 * - +0x4F8C (4 bytes): `int m_bSwapEnabled` — non-zero gate enabling slot swapping.
 * - +0x4F94 (4 bytes): `int m_nDefaultFocusId` — focus identifier passed to `m_pDisplayController->SetActiveFocus`.
 * 
 * Parameters (`__thiscall`, `ret 0x8`):
 * - `nEventId` (esp+0x04, `int`), `nEventData` (esp+0x08, `int`): Standard 2-argument event callback parameters (unused in body).
 * 
 * Compiler codegen details:
 * Caching `pSelected = m_pSelectedSlot` and `pDefault = &m_DefaultSlot` in local pointers inside `if (m_bSwapEnabled != 0)` causes MSVC 7.1 (/O2) to emit `cmp DWORD PTR [edi+0x4f8c], 0`, compute `lea ecx, [edi+0xfd0]`, access both slot values via `[ecx+0x4c]` and `[eax+0x4c]`, and shrink-wrap `push esi`/`pop esi` around the swap comparison block.
 */

#include "je_common.h"

class CSlotDisplayController
{
public:
    void SetActiveFocus(int nFocusId);
};

struct CEquipmentSlotControl
{
    unsigned char m_pad00[0x4C];
    int m_nSlotValue;
};

class CEquipmentSwapPanel
{
public:
    unsigned char m_pad00[0x28];
    CSlotDisplayController* m_pDisplayController;
    CEquipmentSlotControl* m_pSelectedSlot;
    unsigned char m_pad30[0xFA0];
    CEquipmentSlotControl m_DefaultSlot;
    unsigned char m_pad1020[0x3F6C];
    int m_bSwapEnabled;
    int m_nReserved;
    int m_nDefaultFocusId;

    void RefreshSlotDisplay();
    void OnSwapAction(int nEventId, int nEventData);
};

void CEquipmentSwapPanel::OnSwapAction(int nEventId, int nEventData)
{
    if (m_bSwapEnabled != 0)
    {
        CEquipmentSlotControl* pSelected = m_pSelectedSlot;
        CEquipmentSlotControl* pDefault = &m_DefaultSlot;
        if (pSelected != pDefault)
        {
            int nDefaultVal = pDefault->m_nSlotValue;
            int nSelectedVal = pSelected->m_nSlotValue;
            if (nSelectedVal != nDefaultVal)
            {
                pSelected->m_nSlotValue = nDefaultVal;
                pDefault->m_nSlotValue = nSelectedVal;
                RefreshSlotDisplay();
            }
        }
    }
    m_pDisplayController->SetActiveFocus(m_nDefaultFocusId);
}
