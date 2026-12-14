// Function: je_render_005c8f80
// Address:  0x005c8f80 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:48.200Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8f80
/*
 * Notes:
 * SetSlot writes the second cdecl argument into a global int array indexed by the first argument. There is no bounds check. A bad index stores through an arbitrary dword in the table's scale. The table is an array of 4-byte slots, not pointers. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

extern int g_table[];
void __cdecl SetSlot(int nIndex, int nValue)
{
    g_table[nIndex] = nValue;
}
