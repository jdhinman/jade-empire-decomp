// Function: je_crt_00451ad0
// Address:  0x00451ad0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:31:38.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451ad0
/*
 * Notes:
 * Combat style-move list accessor (__thiscall, 1 stack arg, ret 0x4) in the Combat/Damage sector. Resolves one 64-byte style record by index: returns null when idx is negative or >= count at +0x0, otherwise base pointer at +0x8 plus idx shifted left 6 (multiply by 64, the fixed stride of a style-move entry carrying animation ids, damage scalars and timing windows). Field +0x4 is padding or a companion counter never touched on this path. The winning C++ spelling uses a single return with a pre-zeroed result local, which is what lets MSVC 2003 /O2 hoist xor eax,eax ahead of both bounds tests and keep the index live in EDX through shl/add before the final mov eax,edx. Frameless leaf: no pushes, no EBP frame, no stack locals, no CRT helpers, plain ret 0x4. Calling convention is a non-static member function so this stays in ECX without any explicit annotation, and all types are standard fixed-width or plain pointers with no decompiler placeholders.
 */

#include "je_common.h"
struct StyleMoveList {
 int32_t count;
 int32_t field4;
 char* items;
 void* Get(int32_t idx);
};
void* StyleMoveList::Get(int32_t idx) {
 void* r = 0;
 if (idx >= 0 && idx < count) r = items + (idx << 6);
 return r;
}
