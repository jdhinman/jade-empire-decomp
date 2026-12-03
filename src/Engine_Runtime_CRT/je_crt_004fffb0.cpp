// Function: je_crt_004fffb0
// Address:  0x004fffb0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:18.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fffb0
/*
 * Notes:
 * Purpose: CAnimWrapper::sub_004fffb0 acts as a pass-through __thiscall forwarding wrapper that invokes je_anim_004ff1e0 on the same object instance (preserving ecx as the this pointer) with identical parameters. Stack & Struct Layout: Total stack parameter size is 0x28 (40 bytes), cleaned by ret 0x28. Relative to entry esp, argument a (Vector4, 16 bytes, four 32-bit fields at +0x00, +0x04, +0x08, +0x0c) resides at [esp+0x04..0x13], argument b (Vector4, 16 bytes) at [esp+0x14..0x23], argument c (uint32_t) at [esp+0x24], and argument d (uint32_t) at [esp+0x28]. ABI & Codegen Rationale: Because ecx holds the live this pointer for both caller and callee under __thiscall, MSVC .NET 2003 (/O2) cannot use ecx as a scratch register during argument marshaling. With only eax and edx free, the compiler loads and pushes d and c first, then allocates 16 bytes per Vector4 (sub esp, 0x10; mov eax, esp) and copies each 4-byte field via edx before emitting the relative call and ret 0x28. Edge Cases: Using __stdcall instead of __thiscall frees ecx and causes register-interleaved loads; substituting double for (c, d) emits x87 fld/fstp; passing references alters stack cleanup size.
 */

#include "je_common.h"

struct CAnimWrapper {
    uint32_t je_anim_004ff1e0(Vector4 a, Vector4 b, uint32_t c, uint32_t d);
    uint32_t sub_004fffb0(Vector4 a, Vector4 b, uint32_t c, uint32_t d);
};

uint32_t CAnimWrapper::sub_004fffb0(Vector4 a, Vector4 b, uint32_t c, uint32_t d) {
    return je_anim_004ff1e0(a, b, c, d);
}
