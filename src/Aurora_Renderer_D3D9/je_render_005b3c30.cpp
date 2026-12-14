// Function: je_render_005b3c30
// Address:  0x005b3c30 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:10.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3c30
/*
 * Notes:
 * Forward the argument, store 9 at offset 0, and return this. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CBox {
    int m_nKind;
    void Apply(int n);
    CBox* Make(int n);
};
CBox* CBox::Make(int n)
{
    Apply(n);
    m_nKind = 9;
    return this;
}
