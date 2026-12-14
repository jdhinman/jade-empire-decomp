// Function: je_crt_00588960
// Address:  0x00588960 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:24:54.671Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00588960
/*
 * Notes:
 * Role & Subsystem:
 * Directional input callback member function on a 5x5 grid GUI panel (CGuiGridPanel, a CGuiPanel subclass) in the BioWare Aurora GUI input-dispatch subsystem. Registered during panel initialization via CGuiPanel::RegisterInputCallback (at 0x51d270) for input action ID 0x0d (Down navigation), alongside sibling handlers for Left (0x588900, ID 0x12), Right (0x588920, ID 0x16), and Up (0x588940, ID 0x19).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiGridPanel instance (grid selection coordinates m_nGridCol at offset +0x3128 and m_nGridRow at offset +0x312c, each wrapping across 0..4).
 * - nInputId ([esp+0x4]): Input event/action identifier forwarded by the GUI input dispatcher (unused by the handler body).
 * - nDirection ([esp+0x8]): Signed axis/trigger state (-1 for downward deflection/press, +1 for opposite, 0 for release).
 * 
 * Algorithm & Side Effects:
 * Checks whether nDirection == -1. If so, dispatches MoveGridSelection(0, 1) (at 0x588600), which plays GUI navigation sound ID 4 via the global audio manager, clamps deltas to [-1, 1], and advances the panel's row selection downward by one cell with wraparound in [0, 4]. When nDirection != -1, the callback returns immediately without side effects.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) compiles the guarded single-statement member call as an in-place tail call: it overwrites the incoming stack slots [esp+0x8] = 1 and [esp+0x4] = 0, preserves ECX (this), and jumps directly to MoveGridSelection, leaving the callee to clean the 8-byte argument frame (ret 0x8).
 */

class CGuiGridPanel {
public:
    void MoveGridSelection(int nDeltaX, int nDeltaY);
    void OnInputMoveDown(int nInputId, int nDirection);
};

void CGuiGridPanel::OnInputMoveDown(int nInputId, int nDirection) {
    if (nDirection == -1) {
        MoveGridSelection(0, 1);
    }
}
