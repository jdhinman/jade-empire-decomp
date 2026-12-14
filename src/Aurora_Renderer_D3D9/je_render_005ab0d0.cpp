// Function: je_render_005ab0d0
// Address:  0x005ab0d0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:33.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab0d0
/*
 * Notes:
 * Return the 12-byte row at index from the table at +0x124 of the object at +4. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CRow { int m_a, m_b, m_c; };
struct CInner { char m_pad0[0x124]; CRow* m_pRows; };
struct COuter {
    char m_pad0[4];
    CInner* m_pInner;
    CRow* At(int nIndex);
};
CRow* COuter::At(int nIndex)
{
    return m_pInner->m_pRows + nIndex;
}
