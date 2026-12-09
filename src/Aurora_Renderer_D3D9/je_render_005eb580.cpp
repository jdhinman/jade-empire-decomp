// Function: je_render_005eb580
// Address:  0x005eb580 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:13:58.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb580
/*
 * Notes:
 * Propagates a state update or query across all dynamic and static child nodes managed by a render node group, returning non-zero only if every child succeeds.
 * 
 * Subsystem & Role:
 * Part of the scene-graph / rendering hierarchy (`CRenderNodeGroup::PropagateStateToAllNodes`). Broadcasts a five-parameter operation (plus a fixed zero flag) to every child node in both the dynamic and static child arrays without short-circuiting on failure.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderNodeGroup*` containing:
 *   - `+0x7c`: `IRenderChildNode** m_pStaticNodes` (array pointer)
 *   - `+0x80`: `int m_nStaticNodeCount`
 *   - `+0x84`: `IRenderChildNode** m_pDynamicNodes` (array pointer)
 *   - `+0x88`: `int m_nDynamicNodeCount`
 * - `nArg1..nArg5`: five 32-bit parameters forwarded in order to each child's virtual method at vtable offset `+0x18`, followed by a sixth argument `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bool bAllOk = true`.
 * 2. Loops `i` from `0` to `m_nDynamicNodeCount - 1`, unconditionally calling `m_pDynamicNodes[i]->PropagateState(nArg1..nArg5, 0)` and updating `bAllOk = bAllOk && (nRes != 0)`.
 * 3. Loops `i` from `0` to `m_nStaticNodeCount - 1`, performing the identical unconditional virtual call and boolean accumulation on `m_pStaticNodes[i]`.
 * 4. Returns `1` if `bAllOk` remains true, otherwise `0`.
 * 
 * Edge Cases & Invariants:
 * - Empty node lists (`count <= 0`) skip their loops and return `1`.
 * - Because `nRes` is evaluated before the logical AND, every child receives the call even after an earlier child returns `0`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 keeps `bAllOk` in `bl`, caches `nArg5` in `ebp`, uses `edi` as the loop index for both loops, and emits `xor eax, eax; test bl, bl; setne al` for the integer return value.
 */

struct IRenderChildNode {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual int PropagateState(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nFlag) = 0;
};

class CRenderNodeGroup {
public:
    unsigned char m_pad00[0x7c];
    IRenderChildNode** m_pStaticNodes;
    int m_nStaticNodeCount;
    IRenderChildNode** m_pDynamicNodes;
    int m_nDynamicNodeCount;

    int PropagateStateToAllNodes(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5);
};

int CRenderNodeGroup::PropagateStateToAllNodes(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5) {
    bool bAllOk = true;
    int i;
    for (i = 0; i < m_nDynamicNodeCount; ++i) {
        int nRes = m_pDynamicNodes[i]->PropagateState(nArg1, nArg2, nArg3, nArg4, nArg5, 0);
        bAllOk = bAllOk && (nRes != 0);
    }
    for (i = 0; i < m_nStaticNodeCount; ++i) {
        int nRes = m_pStaticNodes[i]->PropagateState(nArg1, nArg2, nArg3, nArg4, nArg5, 0);
        bAllOk = bAllOk && (nRes != 0);
    }
    return bAllOk ? 1 : 0;
}
