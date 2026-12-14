// Function: je_render_00614ae0
// Address:  0x00614ae0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:49.425Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614ae0
/*
 * Notes:
 * Bind takes another object and calls its method with the address of the int at +0x34. The field is passed by pointer, not by value. The callee pops the pointer. Three nearby functions do the same thing at +0x28, +0x34, and +0x40. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct COther { void Method(void* p); };
struct CHost {
    char m_pad0[0x34];
    int m_nField;
    void Bind(COther* pOther);
};
void CHost::Bind(COther* pOther)
{
    pOther->Method(&m_nField);
}
