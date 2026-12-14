// Function: je_render_005ff970
// Address:  0x005ff970 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:35.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff970
/*
 * Notes:
 * Return 1 when the object at +0xC exists and its int at +0x30 is not 4. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CInner { char m_pad0[0x30]; int m_nKind; };
struct COuter {
    char m_pad0[0xc];
    CInner* m_pInner;
    int Active();
};
int COuter::Active()
{
    if (m_pInner && m_pInner->m_nKind != 4)
        return 1;
    return 0;
}
