// Function: je_res_0065fcc0
// Address:  0x0065fcc0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:48.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065fcc0
/*
 * Notes:
 * Purpose: Trivial accessor in the Resource/Scripting subsystem (Resource_Scripting.cpp) that reads and returns a 32-bit integer or pointer field from the target object without modifying state. Called from je_crt_00640db0.
 * Struct layout: ScriptResourceContext (size >= 0x48): offset 0x00..0x43 opaque/padding bytes, offset 0x44 holds a 32-bit scalar or pointer member (m_field44) returned directly in EAX.
 * Calling convention: BioWare Odyssey/Aurora C++ __thiscall member getter with zero stack arguments (this passed in ECX, return value in EAX, plain ret). Represented as __fastcall with a single pointer parameter in ECX, which is ABI-identical on 32-bit x86 MSVC for 0-stack-arg member functions.
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), frame pointer omission eliminates EBP prologue/epilogue entirely, producing a minimal 4-byte leaf function (mov eax, dword ptr [ecx+0x44]; ret).
 */

#include "je_common.h"

struct ScriptResourceContext {
    uint8_t pad00[0x44];
    uint32_t m_field44;
};

uint32_t __fastcall sub_0065fcc0(const ScriptResourceContext* self) {
    return self->m_field44;
}
