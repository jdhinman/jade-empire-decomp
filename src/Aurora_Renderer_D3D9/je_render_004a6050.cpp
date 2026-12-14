// Function: je_render_004a6050
// Address:  0x004a6050 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:37.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a6050
/*
 * Notes:
 * Call the helper, store 1 at +0x10 and +0xC, and return this. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CNode {
    char m_pad0[0xc];
    int m_nA;
    int m_nB;
    void Reset();
    CNode* Init();
};
CNode* CNode::Init()
{
    Reset();
    m_nB = 1;
    m_nA = 1;
    return this;
}
