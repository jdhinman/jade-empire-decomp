// Function: je_ai_00476b10
// Address:  0x00476b10 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T23:24:31.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476b10
/*
 * Notes:
 * AI pathing blocked-map accessor (AI_Pathing_WalkMesh.cpp): this points to a path record with a byte cost array at +0x14 and an optional blocked bitmap at +0x18. Get(idx) returns the 0xfe blocked sentinel when the bit for idx is set (word idx>>5, bit idx&31), otherwise the raw cost byte from the parallel array. Callers treat 0xfe and 0xff as impassable. Plain ret 0x4 means one stack argument and callee cleanup.
 */

struct CBitmap
{
    char m_pad[0x14];
    unsigned char* m_pData;
    unsigned int*  m_pBits;

    int Get(unsigned idx);
};

int CBitmap::Get(unsigned idx)
{
    if (m_pBits ? (m_pBits[idx >> 5] & (1u << (idx & 0x1f))) != 0 : false)
        return 0xfe;
    return m_pData[idx];
}
