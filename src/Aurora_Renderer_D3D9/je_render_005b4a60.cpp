// Function: je_render_005b4a60
// Address:  0x005b4a60 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:47.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4a60
/*
 * Notes:
 * Test ANDs the mask argument with the dword at +0x14 and returns 1 when the result is nonzero, otherwise 0. It does not return the object pointer. A zero mask always returns 0. The argument is a thiscall stack argument and is popped with ret 4. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CMask {
    char m_pad0[0x14];
    unsigned int m_nBits;
    int Test(unsigned int nMask);
};
int CMask::Test(unsigned int nMask)
{
    return (m_nBits & nMask) != 0;
}
