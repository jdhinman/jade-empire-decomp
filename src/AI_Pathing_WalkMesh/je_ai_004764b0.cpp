// Function: je_ai_004764b0
// Address:  0x004764b0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T18:27:58.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004764b0
/*
 * Notes:
 * je_ai_004764b0 is a tiny __fastcall object initializer/constructor. The self pointer arrives in ECX; the compiler copies it to EAX for the return value (returning self), clears ECX with xor to obtain a shared zero, then stores: [eax] = 0, [eax+4] = 0, [eax+0xc] = -1 (0xffffffff sentinel), [eax+8] = 0, and returns. The observed store order (0, 4, 0xc, 8) is significant because it places the -1 sentinel store before the final zero field while reusing the single xor-cleared zero register in ecx. The function touches no external memory, makes no calls, and is safe for a caller to chain from a returning constructor. Matching relies on writing the fields in the target order rather than the natural declaration order so c2 does not reorder the shared-zero stores. 20 bytes, 7 instructions.
 */

#include "je_common.h"

extern "C" int __fastcall je_ai_004764b0(void* self, void* edx_unused)
{
    int* p = static_cast<int*>(self);
    p[0] = 0;
    p[1] = 0;
    p[3] = -1;
    p[2] = 0;
    return reinterpret_cast<int>(p);
}
