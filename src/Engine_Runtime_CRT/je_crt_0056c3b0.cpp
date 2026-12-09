// Function: je_crt_0056c3b0
// Address:  0x0056c3b0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:26:34.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c3b0
/*
 * Notes:
 * Tiny __cdecl comparison callback (qsort / CExoArrayList sort style): returns the signed difference of an int field at offset 0x10 of the two objects. No frame, no cookie, no callee-saved registers; EAX holds the first field so the second pointer goes to ECX.
 */

#include "je_common.h"

struct Entry {
    char m_pad0[0x10];
    int m_value;   // +0x10
};

int CompareEntries(Entry const* a, Entry const* b)
{
    return a->m_value - b->m_value;
}
