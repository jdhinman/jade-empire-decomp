// Function: je_res_006554d0
// Address:  0x006554d0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:18.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006554d0
/*
 * Notes:
 * Purpose: Accessor in the Resource/Scripting subsystem (Resource_Scripting.cpp) that reads a 16-bit unsigned identifier or count field (m_typeId) at offset 0x4 and returns it zero-extended to a 32-bit unsigned integer. Widely called across resource/CRT helper routines (je_res_005f5300, je_crt_00641240..je_crt_00641330).
 * Struct layout: ScriptResourceNode (size >= 0x6): offset 0x00..0x03 header/vptr or base field, offset 0x04 holds a 16-bit unsigned integer (uint16_t m_typeId).
 * Calling convention: BioWare Odyssey/Aurora C++ __thiscall member getter with zero stack arguments (this passed in ECX, zero-extended 32-bit result in EAX, plain ret). Represented as __fastcall with one pointer parameter in ECX, matching the 32-bit x86 MSVC ABI identically.
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning a uint16_t member through a 32-bit return type emits a single movzx eax, word ptr [ecx+0x4] followed by ret (5 bytes total) with frame pointer omission.
 */

#include "je_common.h"

struct ScriptResourceNode {
    uint8_t pad00[0x4];
    uint16_t m_typeId;
};

uint32_t __fastcall sub_006554d0(const ScriptResourceNode* self) {
    return self->m_typeId;
}
