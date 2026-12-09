// Function: je_ai_00475c50
// Address:  0x00475c50 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:18:03.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475c50
/*
 * Notes:
 * Buffer-clearing helper in the AI pathing code. It reads a pointer at this+0x18 and, when non-null, fills ((m_nSize + 31) >> 5) * 4 bytes with the low byte of the single stack argument. The rounding treats the buffer as an array of 32-bit words: the byte length is the rounded-up word count times four. The target's arithmetic shift (sar) on the size proves it is a signed int, and the classic MSVC memset expansion appears: replicate the fill byte into bx (bl=bh), build the 32-bit pattern (bx<<16|bx), rep stosd for whole dwords, rep stosb for the remainder. The argument is loaded with movzx from [esp+8], so it is an unsigned char parameter.
 */

#include "je_common.h"
#include <string.h>

struct Base {
    char m_pad0[0x10];
    int m_nSize;              // +0x10
    char m_pad14[4];
    unsigned char *m_pBuffer; // +0x18

    void Method(unsigned char fill);
};

void Base::Method(unsigned char fill)
{
    if (m_pBuffer) {
        memset(m_pBuffer, fill, ((m_nSize + 0x1F) >> 5) * 4);
    }
}
