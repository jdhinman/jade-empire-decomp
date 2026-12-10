// Function: je_crt_00539e80
// Address:  0x00539e80 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:33:04.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539e80
/*
 * Notes:
 * Array release helper: reads the T* at this+0x8 and, when non-null, runs the MSVC delete[] expansion for an element type of exactly 0x14 (20) bytes with a non-trivial destructor. The count comes from the allocation cookie at p-4; __ehvec_dtor destroys each element, then cdecl operator delete frees the block starting at the cookie (p-4) and the caller cleans its 4-byte argument (add esp,4). this arrives in ECX and the function uses plain ret (thiscall, no stack args). Modding: the +0x8 pointer is the array base passed to callers; never free the user pointer directly - the header at p-4 is the allocation start, and the cookie is the element count used by the dtor loop.
 */

#include "je_common.h"

struct Elem20 {
    int a, b, c, d, e;   // 20 bytes
    ~Elem20();
};

struct Holder {
    char pad[8];
    Elem20* m_pArray;   // +8
    void Release();
};

void Holder::Release()
{
    delete[] m_pArray;
}
