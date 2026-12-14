// Function: je_render_0059d010
// Address:  0x0059d010 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:52.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d010
/*
 * Notes:
 * Pick returns the object when flags & 0x221 equals 0x221, and null otherwise. The field is a full dword at offset 0. Bits outside 0x221 do not matter. Missing any of those bits returns null. The sequence is branchless. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CWide {
    unsigned int m_nFlags;
    CWide* Pick();
};

CWide* CWide::Pick()
{
    return ((m_nFlags & 0x221) == 0x221) ? this : 0;
}
