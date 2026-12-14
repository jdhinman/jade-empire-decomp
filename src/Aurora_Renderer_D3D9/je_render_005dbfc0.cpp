// Function: je_render_005dbfc0
// Address:  0x005dbfc0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:07:54.870Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbfc0
/*
 * Notes:
 * The byte at offset 0x4A is a packed mode field. SetLow keeps only bits 0-2 (mask 0x07) and ORs in the caller byte. SetMid keeps only bits 3-5 (mask 0x38) and ORs in the caller byte. Both are thiscall with one stack argument and ret 4. The argument is taken as a byte even though it arrives in a stack slot. Bits the mask clears are replaced by the argument, so the caller is expected to pass only the bits that belong in the cleared positions. Calling SetLow with a value that also has bits 3-7 set will overwrite those bits. The rest of the object is untouched.
 */

struct CByte {
    char m_pad0[0x4a];
    unsigned char m_nMode;
    void SetMid(unsigned char nBits);
};

void CByte::SetMid(unsigned char nBits)
{
    m_nMode = (m_nMode & 0x38) | nBits;
}
