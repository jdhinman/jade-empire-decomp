// Function: je_render_00403190
// Address:  0x00403190 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:51.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403190
/*
 * Notes:
 * Clear writes zero through two 3-int groups, first the triple at +0x5C and then the triple at +0x50. They are plain ints, not floats in this function, even if the caller treats them as vectors. No other field is touched. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CVecs {
    char m_pad0[0x50];
    int m_x1, m_y1, m_z1;
    int m_x2, m_y2, m_z2;
    void Clear();
};
void CVecs::Clear()
{
    m_x2 = 0; m_y2 = 0; m_z2 = 0;
    m_x1 = 0; m_y1 = 0; m_z1 = 0;
}
