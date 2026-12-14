// Function: je_render_0059de20
// Address:  0x0059de20 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:32.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de20
/*
 * Notes:
 * OR in 1 shifted by the argument, at +0x9C. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CShift {
    char m_pad0[0x9c];
    unsigned int m_nBits;
    void Set(int nBit);
};
void CShift::Set(int nBit)
{
    m_nBits |= 1u << nBit;
}
