// Function: je_crt_00407140
// Address:  0x00407140 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:42.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00407140
/*
 * Notes:
 * CEngineNode::UnregisterNode (0x00407140, 19 B) decrements a global active-node counter and conditionally tail-calls a cleanup routine when bit 1 of the node's flags byte is set.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine core runtime object lifecycle management. Tracks active instances via `g_nActiveNodeCount` (0x0076ac5c) and dispatches to `CleanupFlaggedNode` (0x004065f0) only for nodes carrying flag bit `0x02`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CEngineNode` instance.
 * - `this + 0x1e` (`m_nFlags`): `unsigned char` bitmask; bit 1 (`0x02`) enables the tail-call cleanup path.
 * - Global `g_nActiveNodeCount` at VA 0x0076ac5c.
 * 
 * Algorithm & Side Effects:
 * 1. Decrements `g_nActiveNodeCount` by 1.
 * 2. Tests `m_nFlags & 0x02`; if non-zero, tail-jumps to `CleanupFlaggedNode()` with `this` preserved in `ecx`.
 * 3. Otherwise returns immediately.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /G7` emits `sub DWORD PTR ds:[addr], 1` instead of `dec`, followed by `test BYTE PTR [ecx+0x1e], 2; je; jmp <rel>; ret` (5 instructions, 19 bytes).
 */

extern int g_nActiveNodeCount;

class CEngineNode {
public:
    unsigned char m_pad00[0x1e];
    unsigned char m_nFlags;

    void CleanupFlaggedNode();
    void UnregisterNode();
};

void CEngineNode::UnregisterNode() {
    g_nActiveNodeCount--;
    if ((m_nFlags & 0x02) != 0) {
        CleanupFlaggedNode();
    }
}
