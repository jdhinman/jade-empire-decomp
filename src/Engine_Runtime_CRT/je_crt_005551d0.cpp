// Function: je_crt_005551d0
// Address:  0x005551d0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:11:43.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005551d0
/*
 * Notes:
 * CGuiFilterPanel confirm-event thunk at VA 0x005551d0 (26 bytes). Thiscall method with two stack arguments: unused sender/control in the first slot and an event code in the second. The handler fires only when the event code equals 1 (standard click/confirm) or the address-valued GUI confirm tag. On a match it calls CycleFilterMode(1) on the same panel, which advances or refreshes the category filter. Any other event returns immediately. Changing the accepted event codes or the CycleFilterMode argument would retarget this panel's confirm path; the unused first argument is part of the shared GUI callback signature and must stay for ret 0x8.
 */

#include "je_common.h"

extern int g_msgAddr;

struct CGuiFilterPanel {
    void CycleFilterMode(int32_t bAdvance);
    void OnConfirmEvent(int32_t nUnused, int32_t nEvent);
};

void CGuiFilterPanel::OnConfirmEvent(int32_t nUnused, int32_t nEvent)
{
    if (nEvent == 1 || nEvent == (int32_t)&g_msgAddr) {
        CycleFilterMode(1);
    }
}
