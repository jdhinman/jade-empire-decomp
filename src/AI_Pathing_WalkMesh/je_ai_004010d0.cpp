// Function: je_ai_004010d0
// Address:  0x004010d0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:21.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004010d0
/*
 * Notes:
 * MSVC vector constructor iterator: walks an array of count elements, calling the element constructor on each. Arguments are base pointer, element stride in bytes, signed count, and a thiscall constructor pointer. A non-positive count returns immediately with no register saves. Otherwise the iterator saves ebx/ebp/esi/edi, parks the constructor in ebx, stride in ebp, cursor in esi, and the restored count in edi, then loops mov ecx,esi / call ebx / add esi,ebp / sub edi,1. Callers include renderer array allocators such as 0x004036f0 and 0x00403d80. Changing the calling convention or treating the constructor as cdecl breaks every new T[n] site that currently passes the ctor address as the fourth stdcall argument.
 */

void __stdcall vector_constructor_iterator(
    void* ptr,
    unsigned int size,
    int count,
    void (__fastcall *ctor)(void*))
{
    while (--count >= 0) {
        ctor(ptr);
        ptr = (char*)ptr + size;
    }
}
