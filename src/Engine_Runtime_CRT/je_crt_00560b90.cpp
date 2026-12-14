// Function: je_crt_00560b90
// Address:  0x00560b90 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:51.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560b90
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CPanelConversationReply::SetSelectedReply` in the GUI conversation reply panel subsystem (adjacent to `lti_convorep`, `ListBoxReply`, `LabelArrowLeft`, and `LabelArrowRight` UI widget references). It updates the active reply index when changed and refreshes the reply display.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CPanelConversationReply*`) passed in `ecx` and two 32-bit integer parameters `nReplyIndex` (`[esp+0x4]`) and `bUpdate` (`[esp+0x8]`), cleaned up by the callee (`ret 0x8`).
 * - `this + 0xA20`: `int m_nSelectedReply` (currently selected reply list index).
 * 
 * Algorithm and side effects:
 * 1. Compares `nReplyIndex` against `m_nSelectedReply` at `[ecx+0xA20]`.
 * 2. If unchanged (`je`), returns immediately without modifying state or refreshing UI widgets.
 * 3. Otherwise updates `m_nSelectedReply` to `nReplyIndex`, pushes `bUpdate`, and calls `CPanelConversationReply::RefreshReplyDisplay(bUpdate)` (at VA 0x0055E5D0).
 * 
 * Edge cases and compiler codegen:
 * Selecting the already-active reply index is a no-op. Under MSVC 7.1 `/O2 /Oy`, `ecx` is preserved directly for the callee without saving any callee-saved registers, emitting a frameless 8-instruction function.
 */

class CPanelConversationReply {
public:
    unsigned char m_pad00[0xA20];
    int m_nSelectedReply;

    void RefreshReplyDisplay(int bUpdate);
    void SetSelectedReply(int nReplyIndex, int bUpdate);
};

void CPanelConversationReply::SetSelectedReply(int nReplyIndex, int bUpdate) {
    if (nReplyIndex != m_nSelectedReply) {
        m_nSelectedReply = nReplyIndex;
        RefreshReplyDisplay(bUpdate);
    }
}
