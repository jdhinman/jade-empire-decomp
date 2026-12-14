// Function: je_render_0064a110
// Address:  0x0064a110 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:51.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a110
/*
 * Notes:
 * Set writes the first stack argument into the int at +0x20 of the item selected by the second argument. The item table pointer lives at +0x24 and each entry is a pointer. There is no null or bounds check. A bad index or a null item crashes on the store. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CItem { char m_pad0[0x20]; int m_nValue; };
struct CList {
    char m_pad0[0x24];
    CItem** m_ppItems;
    void Set(int nValue, int nIndex);
};
void CList::Set(int nValue, int nIndex)
{
    m_ppItems[nIndex]->m_nValue = nValue;
}
