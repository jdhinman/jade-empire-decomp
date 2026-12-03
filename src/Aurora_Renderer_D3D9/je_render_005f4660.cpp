// Function: je_render_005f4660
// Address:  0x005f4660 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:22:37.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4660
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005F4660, 132 bytes, 2 stack args, ret 0x8, local frame 0x18) that formats a 32-bit value into a 20-byte (0x14) stack character buffer using the __cdecl bounded formatter je_render_005d5030(buf, 0x14, fmt, value) and then applies the formatted string to one of four D3D9 renderer target/slot objects via je_render_0059ccb0(target, buf). Struct layout: the object instance (ecx, saved in esi) stores four consecutive 4-byte handle/pointer fields at +0x3c (case 0), +0x40 (case 1), +0x44 (case 2), and +0x48 (case 3). ABI and codegen rationale: taking the address of a 20-byte local char array activates MSVC .NET 2003 /GS stack protection, allocating 0x18 bytes (0x14 buffer + 0x4 security cookie verified via je_crt_006b2a40 / __security_check_cookie). The dense 4-case switch compiles to an unsigned bounds check (cmp eax, 3; ja exit) plus a 4-entry jump table; MSVC allocates eax, edx, ecx, eax across cases 0..3, allowing case 0 to tail-merge with case 3 at the buffer address setup while cases 1 and 2 tail-merge at the call site. Edge cases: any slot index outside 0..3 (including negative values) still executes the bounded string formatting call into the 20-byte stack buffer, then bypasses je_render_0059ccb0 and returns cleanly after cookie verification.
 */

#include "je_common.h"

extern "C" int __cdecl FormatString(char *dst, int maxLen, const char *fmt, ...);
extern "C" void __cdecl ApplyFormattedSlot(void *target, const char *text);

struct AuroraD3D9RenderState {
    uint8_t m_pad00[0x3c];
    void *m_pSlot0;
    void *m_pSlot1;
    void *m_pSlot2;
    void *m_pSlot3;

    void sub_005f4660(int32_t value, int32_t slot);
};

void AuroraD3D9RenderState::sub_005f4660(int32_t value, int32_t slot) {
    char buffer[20];
    FormatString(buffer, 20, "%d", value);
    switch (slot) {
    case 0:
        ApplyFormattedSlot(m_pSlot0, buffer);
        break;
    case 1:
        ApplyFormattedSlot(m_pSlot1, buffer);
        break;
    case 2:
        ApplyFormattedSlot(m_pSlot2, buffer);
        break;
    case 3:
        ApplyFormattedSlot(m_pSlot3, buffer);
        break;
    }
}
