// Function: je_render_0059d030
// Address:  0x0059d030 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:53.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d030
/*
 * Notes:
 * Pick returns the object when flags & 0x1001 equals 0x1001, and null otherwise. Both the low bit and bit 12 must be set. Other bits are ignored. This is the 0x1001 sibling of the 0x221 and 0x2001 tests. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CWide {
    unsigned int m_nFlags;
    CWide* Pick();
};

CWide* CWide::Pick()
{
    return ((m_nFlags & 0x1001) == 0x1001) ? this : 0;
}
