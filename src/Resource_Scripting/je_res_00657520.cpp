// Function: je_res_00657520
// Address:  0x00657520 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-20T22:55:04.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657520
/*
 * Notes:
 * Sub_00657520 (VA 0x00657520, 23 bytes) is a small __stdcall predicate over one integer resource handle. It forwards the handle to sub_6555B0, which resolves the resource state and returns an integer status code: 3 means the resource object exists and is flagged loaded, 2 means the stream object reports pending/virtual status, 1 means the handle is queued, and -1 is returned on an unrecognized state (after logging a Mystery Rim State message from exoresman.cpp). The predicate returns a BOOL-style int equal to 1 only when that state is 3, letting the CExoResMan resource manager test whether a resource is fully resident. Codegen notes: a plain int comparison result returned from a __stdcall function makes MSVC .NET 2003 emit mov eax,[esp+4] / push eax / call / xor ecx,ecx / cmp eax,3 / sete cl / mov eax,ecx / ret 4, and no stack frame is needed because there are no locals.
 */

#include "je_common.h"

int __stdcall sub_6555B0(int a1);

int __stdcall sub_00657520(int a1)
{
    return sub_6555B0(a1) == 3;
}
