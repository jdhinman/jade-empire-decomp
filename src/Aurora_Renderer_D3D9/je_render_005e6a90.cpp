// Function: je_render_005e6a90
// Address:  0x005e6a90 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:54.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6a90
/*
 * Notes:
 * Simple embedded-member pointer getter in Aurora_Renderer_D3D9.cpp (VA 0x005e6a90, 4 bytes). Purpose: Computes and returns the address of an embedded subobject or field located at offset +0x08 within a D3D9 renderer node or container object (for example, returning a pointer/reference to an embedded Vector3, Matrix4, CExoString, or nested descriptor). Calling convention: BioWare Aurora/Odyssey __thiscall with zero stack arguments (this passed in ECX, pointer return value in EAX, plain RET), represented via __fastcall for direct free-function symbol matching. Struct layout: offset 0x00..0x07 opaque header/fields; offset 0x08 start of embedded m_subobject. VC7.1 codegen idiom: Under MSVC .NET 2003 (/O2 /Oy), taking the address of a struct member at a small non-zero constant offset compiles directly to lea eax, [ecx+0x8] followed by ret.
 */

#include "je_common.h"

struct AuroraRendererNode {
    uint8_t pad00[0x8];
    uint32_t m_subobject;
};

uint32_t* __fastcall sub_005e6a90(AuroraRendererNode* node) {
    return &node->m_subobject;
}
