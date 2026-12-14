// Function: je_crt_00406c10
// Address:  0x00406c10 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:27:10.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406c10
/*
 * Notes:
 * CExoInputMapper::HasMatchingInputPair (Engine_Runtime_CRT.cpp) tests whether two input event descriptors share at least one overlapping bit in their respective input-channel masks (channel 12 for the first descriptor and channel 15 for the second).
 * 
 * Parameters and collaborators:
 * - Implicit __thiscall receiver (this in ECX): CExoInputMapper instance providing GetInputMask(SExoInputEvent* pEvent, int nChannel).
 * - pFirst (SExoInputEvent*, stack arg [esp+0x4]): first input descriptor, queried against channel 12 (0x0C).
 * - pSecond (SExoInputEvent*, stack arg [esp+0x8]): second input descriptor, queried against channel 15 (0x0F).
 * 
 * Algorithm and edge cases:
 * - Evaluates both GetInputMask(pFirst, 12) and GetInputMask(pSecond, 15) unconditionally (bitwise AND rather than short-circuit logical AND).
 * - Combines the two returned masks with bitwise AND and normalizes any non-zero overlap to 1 (or 0 when disjoint).
 * - Both pointers are forwarded directly to GetInputMask without NULL checks; GetInputMask itself asserts on out-of-range device indices via exobase.h.
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), preserving this in ESI and the first mask in EDI across the second call, the compiler lowers "(nFirstMask & nSecondMask) != 0" to the branchless sequence "and eax, edi; neg eax; sbb eax, eax; pop edi; neg eax; pop esi; ret 8", matching all 20 instructions exactly.
 */

#include "je_common.h"

struct SExoInputEvent;

class CExoInputMapper {
public:
    int GetInputMask(SExoInputEvent* pEvent, int nChannel);
    int HasMatchingInputPair(SExoInputEvent* pFirst, SExoInputEvent* pSecond);
};

int CExoInputMapper::HasMatchingInputPair(SExoInputEvent* pFirst, SExoInputEvent* pSecond) {
    int nFirstMask = GetInputMask(pFirst, 12);
    int nSecondMask = GetInputMask(pSecond, 15);
    return (nFirstMask & nSecondMask) != 0;
}
