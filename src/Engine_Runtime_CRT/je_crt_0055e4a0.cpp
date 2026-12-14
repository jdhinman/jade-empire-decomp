// Function: je_crt_0055e4a0
// Address:  0x0055e4a0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:50.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e4a0
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CPanelConversationEntry::SetSelectedEntry` in the GUI conversation panel subsystem (adjacent to `lti_convoent` and `lbMain` UI widget references). It updates the active conversation entry index when changed and triggers a display refresh.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CPanelConversationEntry*`) passed in `ecx` and two 32-bit integer parameters `nEntryIndex` (`[esp+0x4]`) and `bUpdate` (`[esp+0x8]`), cleaned up by the callee (`ret 0x8`).
 * - `this + 0x628`: `int m_nSelectedEntry` (currently selected conversation entry index).
 * 
 * Algorithm and side effects:
 * 1. Compares `nEntryIndex` against `m_nSelectedEntry` at `[ecx+0x628]`.
 * 2. If equal (`je`), returns immediately without side effects.
 * 3. Otherwise stores `nEntryIndex` into `m_nSelectedEntry`, pushes `bUpdate`, and invokes `CPanelConversationEntry::RefreshEntryDisplay(bUpdate)` (at VA 0x0055E260) on `this`.
 * 
 * Edge cases and compiler codegen:
 * Redundant selection updates with the same index are short-circuited cleanly. Under MSVC 7.1 `/O2 /Oy`, `this` stays in `ecx` directly into the member call, producing a frameless 8-instruction function.
 */

class CPanelConversationEntry {
public:
    unsigned char m_pad00[0x628];
    int m_nSelectedEntry;

    void RefreshEntryDisplay(int bUpdate);
    void SetSelectedEntry(int nEntryIndex, int bUpdate);
};

void CPanelConversationEntry::SetSelectedEntry(int nEntryIndex, int bUpdate) {
    if (nEntryIndex != m_nSelectedEntry) {
        m_nSelectedEntry = nEntryIndex;
        RefreshEntryDisplay(bUpdate);
    }
}
