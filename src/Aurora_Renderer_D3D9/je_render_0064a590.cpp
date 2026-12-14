// Function: je_render_0064a590
// Address:  0x0064a590 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:36.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a590
/*
 * Notes:
 * Store the word argument at +0x10 of items[index]. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CItem { char m_pad0[0x10]; unsigned short m_wValue; };
struct CHost {
    char m_pad0[0x24];
    CItem** m_ppItems;
    void Set(int nIndex, unsigned short nValue);
};
void CHost::Set(int nIndex, unsigned short nValue)
{
    m_ppItems[nIndex]->m_wValue = nValue;
}
