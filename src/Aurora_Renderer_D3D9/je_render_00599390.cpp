// Function: je_render_00599390
// Address:  0x00599390 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:08:03.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599390
/*
 * Notes:
 * CPick::Get returns the integer at offset 0x68 when the byte at offset 0x54 is nonzero, and returns the constant 7 when that byte is zero. The zero case is the branch target; the member load is the fall-through. 7 is a sentinel, not a count of elements. Mods that force the flag byte on will start receiving whatever sits at +0x68, which may be an index, a handle, or a small enum. The bytes between +0x55 and +0x67 are not read. A flag of any nonzero value, not just 1, selects the member.
 */

struct CPick {
    char m_pad0[0x54];
    unsigned char m_nFlag;
    char m_pad55[0x68 - 0x55];
    int m_nValue;
    int Get();
};

int CPick::Get()
{
    if (m_nFlag != 0)
        return m_nValue;
    return 7;
}
