// Function: je_render_0067e710
// Address:  0x0067e710 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:18:23.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067e710
/*
 * Notes:
 * Positive test so the zero return sits after the setne. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.Positive test so the zero return sits after the setne. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.
 */

struct CBoth {
    char m_pad0[0x44];
    void* m_pA;
    void* m_pB;
    int Ready();
};
int CBoth::Ready()
{
    if (m_pA)
        return m_pB != 0;
    return 0;
}
