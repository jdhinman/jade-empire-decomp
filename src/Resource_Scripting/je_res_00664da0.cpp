// Function: je_res_00664da0
// Address:  0x00664da0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:27.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664da0
/*
 * Notes:
 * Getter accessor in Resource_Scripting.cpp (VA 0x00664da0, 4 bytes) that reads a 32-bit member field at offset 0x30 from the object pointer passed in ECX and returns it in EAX. Uses standard 32-bit x86 __thiscall / __fastcall register convention (this pointer in ECX, no stack parameters, plain ret). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, frame pointer omission strips any stack prologue and emits a single 3-byte load (mov eax, DWORD PTR [ecx+0x30]) followed by ret. Called by renderer and runtime/CRT helpers such as je_render_00402dd0 and je_crt_00641860 to inspect the cached resource/script handle or property value stored at +0x30.
 */

#include "je_common.h"

struct ScriptResourceContext {
    uint8_t pad00[0x30];
    uint32_t m_value;
};

uint32_t __fastcall sub_00664da0(const ScriptResourceContext* self) {
    return self->m_value;
}
