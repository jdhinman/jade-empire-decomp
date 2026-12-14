// Function: je_render_005a2720
// Address:  0x005a2720 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:46.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2720
/*
 * Notes:
 * Pick masks off the high bit of the state byte at +0x4C and returns the object only when the remaining value is exactly 2. Any other state, including 2 with the high bit as the only match, returns null. Callers treat the result as the object or as not-ready. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CSel {
    char m_pad0[0x4C];
    unsigned char m_nState;
    CSel* Pick();
};

CSel* CSel::Pick()
{
    return ((m_nState & 0x7F) == 2) ? this : 0;
}
