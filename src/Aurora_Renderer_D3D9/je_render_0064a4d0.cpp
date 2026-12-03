// Function: je_render_0064a4d0
// Address:  0x0064a4d0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:21.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a4d0
/*
 * Notes:
 * Purpose: Trivial member address accessor in Aurora_Renderer_D3D9.cpp (VA 0x0064a4d0, 4 bytes) that returns a pointer to an embedded sub-object or member structure located at offset 0x44 within the owning Aurora D3D9 renderer object.
 * Struct layout: offset 0x00..0x43 is opaque preceding state (pad00[0x44]); offset 0x44 is the embedded sub-object whose address is returned directly to the caller.
 * Calling convention: 32-bit x86 __thiscall (non-static C++ member function) taking `this` in ECX with zero stack parameters and returning the computed pointer in EAX via plain `ret`.
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), taking the address of a member at a fixed non-zero offset from `this` lowers directly to `lea eax, [ecx+0x44]` followed by `ret`, requiring no stack frame or register saves.
 */

#include "je_common.h"

struct AuroraD3D9SubObject {
    uint32_t m_reserved;
};

class CAuroraD3D9Object {
public:
    uint8_t pad00[0x44];
    AuroraD3D9SubObject m_subObject;

    AuroraD3D9SubObject* sub_0064a4d0();
};

AuroraD3D9SubObject* CAuroraD3D9Object::sub_0064a4d0() {
    return &this->m_subObject;
}
