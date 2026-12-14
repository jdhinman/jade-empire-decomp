// Function: je_crt_00532860
// Address:  0x00532860 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:30:28.041Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532860
/*
 * Notes:
 * Role & Subsystem:
 * Virtual input/selection callback on the martial-arts style mapping UI panel (CGuiPanelStyleMap, associated with the "stylemap" layout containing ListBoxStyles, LabelCross, LabelDPad/LabelNameUp/Down/Left/Right, lReplace widgets, and ui_spoints_ indicators). Referenced from the panel vtable at .rdata 0x006f8e78.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiPanelStyleMap instance; +0x3A70 (uint8_t m_bStyleSlotDirty) marks that a style slot selection/replacement state is dirty/active.
 * - nControlId (int, [esp+4]): unused control/event ID from the GUI dispatcher.
 * - nDirection (int, [esp+8]): signed selection or directional input state; only 1 and -1 trigger an update.
 * 
 * Algorithm & Side Effects:
 * If nDirection is neither 1 nor -1, returns immediately with no side effects (ret 8). Otherwise, sets [this+0x3A70] = 1 and calls RefreshStyleMappingDisplay(1, 1) (at 0x00532220) to refresh slot preview labels, "ui_spoints_" icons, and replacement comparison text for slot 1.
 * 
 * Edge Cases & Codegen:
 * Because both methods share the exact __thiscall (int, int) -> void ABI (8-byte callee stack cleanup), MSVC 7.1 /O2 emits a sibling tail call: overwriting [esp+8] and [esp+4] in place with 1 and jumping directly to the callee without creating a stack frame.
 */

#include "je_common.h"

class CGuiPanelStyleMap {
public:
    unsigned char m_pad00[0x3A70];
    unsigned char m_bStyleSlotDirty;

    void RefreshStyleMappingDisplay(int nSlotIndex, int bShowReplacePrompt);
    void OnStyleSlotSelection(int nControlId, int nDirection);
};

void CGuiPanelStyleMap::OnStyleSlotSelection(int nControlId, int nDirection) {
    (void)nControlId;
    if (nDirection == 1 || nDirection == -1) {
        m_bStyleSlotDirty = 1;
        RefreshStyleMappingDisplay(1, 1);
    }
}
