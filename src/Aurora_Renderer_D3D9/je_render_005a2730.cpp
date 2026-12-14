// Function: je_render_005a2730
// Address:  0x005a2730 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:47.065Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2730
/*
 * Notes:
 * Pick masks off the high bit of the state byte at +0x4C and returns the object only when the remaining value is exactly 5. Neighbor functions test 2 and 5 on the same byte. Other values return null. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CSel {
    char m_pad0[0x4C];
    unsigned char m_nState;
    CSel* Pick();
};

CSel* CSel::Pick()
{
    return ((m_nState & 0x7F) == 5) ? this : 0;
}
