// Function: je_render_005f4b20
// Address:  0x005f4b20 (517 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:13.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4b20
/*
 * Notes:
 * Purpose: Formats and appends six 32-byte string entries from a D3D9 renderer material/state object in Aurora_Renderer_D3D9.cpp onto a caller-provided destination string buffer, then delegates to je_render_005f4210(outBuffer) to append remaining base/shared state text. Struct layout: this+0x00..0x5F is preceding object state; this+0x60, +0x80, +0xA0, +0xC0, +0xE0, and +0x100 are six contiguous 32-byte (0x20) char buffers (spanning 0x60..0x11F). ABI & codegen: MSVC .NET 2003 __thiscall member (ecx=this, 1 stack arg char* outBuffer, ret 0x4). Declaring char temp[0x40] enables /GS stack cookie protection (sub esp, 0x44; security cookie at [esp+0x50]; __security_check_cookie via je_crt_006b2a40). Each formatting step invokes __cdecl helper je_render_005d5030(temp, 0x40, fmt, entry) with caller cleanup (add esp, 0x10), followed by /Oi-inlined strcat(outBuffer, temp) emitting strlen/null-scan loops, rep movsd/rep movsb copies, and 16-byte loop-alignment padding. Edge cases: outBuffer must already be null-terminated before calling and sized generously enough for all six chunks plus je_render_005f4210 output, because strcat performs no total-capacity check even though each temp chunk is capped at 0x40 bytes.
 */

#include "je_common.h"
#include <string.h>

extern "C" int __cdecl je_render_005d5030(char* dst, int size, const char* fmt, ...);

struct AuroraD3D9MaterialState {
    uint8_t pad_00[0x60];
    char entry0[0x20];
    char entry1[0x20];
    char entry2[0x20];
    char entry3[0x20];
    char entry4[0x20];
    char entry5[0x20];

    void je_render_005f4210(char* outBuffer);
    void sub_005f4b20(char* outBuffer);
};

void AuroraD3D9MaterialState::sub_005f4b20(char* outBuffer) {
    char temp[0x40];
    je_render_005d5030(temp, 0x40, "f0:%s", this->entry0);
    strcat(outBuffer, temp);
    je_render_005d5030(temp, 0x40, "f1:%s", this->entry1);
    strcat(outBuffer, temp);
    je_render_005d5030(temp, 0x40, "f2:%s", this->entry2);
    strcat(outBuffer, temp);
    je_render_005d5030(temp, 0x40, "f3:%s", this->entry3);
    strcat(outBuffer, temp);
    je_render_005d5030(temp, 0x40, "f4:%s", this->entry4);
    strcat(outBuffer, temp);
    je_render_005d5030(temp, 0x40, "f5:%s", this->entry5);
    strcat(outBuffer, temp);
    this->je_render_005f4210(outBuffer);
}
