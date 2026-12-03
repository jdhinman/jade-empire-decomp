// Function: je_render_005dbff0
// Address:  0x005dbff0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:02.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbff0
/*
 * Notes:
 * Purpose: Trivial 16-bit accessor in the Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9.cpp) that reads and returns a 16-bit integer/flags field (such as a render state index, resource type ID, or bitmask) from the target render object without modifying state.
 * Struct layout: AuroraRenderObject (size >= 0x4A): offset 0x00..0x47 opaque/padding bytes, offset 0x48 holds a 16-bit scalar field (m_flagsOrId) returned directly in AX.
 * Calling convention: BioWare Odyssey/Aurora C++ __thiscall member getter with zero stack arguments (this passed in ECX, 16-bit return value in AX, plain ret). Represented as __fastcall with a single pointer argument in ECX, which produces identical 32-bit x86 MSVC ABI codegen for 0-stack-arg member functions.
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning a uint16_t loads directly into AX using the 66-prefixed mov ax, word ptr [ecx+0x48] instruction without zero-extension into EAX, yielding a 5-byte leaf function.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t pad00[0x48];
    uint16_t m_flagsOrId;
};

uint16_t __fastcall sub_005dbff0(const AuroraRenderObject* self) {
    return self->m_flagsOrId;
}
