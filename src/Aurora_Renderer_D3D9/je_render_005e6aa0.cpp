// Function: je_render_005e6aa0
// Address:  0x005e6aa0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:42.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6aa0
/*
 * Notes:
 * Aurora D3D9 renderer embedded-member address getter at VA 0x005e6aa0 (Aurora_Renderer_D3D9.cpp). Uses 32-bit x86 __thiscall / __fastcall ABI with the object pointer passed in ECX and zero stack parameters. Computes and returns the pointer to an embedded member (or secondary base subobject) located at offset 0x04 immediately following the 4-byte vtable pointer or header word at offset 0x00, returning &self->m_subObject in EAX. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy /EHsc- /GR-, address-of-member arithmetic folds into a single lea eax, [ecx+0x4] followed by ret, with frame pointer omission (/Oy) stripping the prologue. Modders can access this embedded renderer subobject directly at offset +0x04 from the owning instance.
 */

#include "je_common.h"

struct AuroraRenderSubObject {
    uint32_t m_flags;
};

struct AuroraRenderOwner {
    uint8_t pad00[0x04];
    AuroraRenderSubObject m_subObject;
};

AuroraRenderSubObject* __fastcall sub_005e6aa0(AuroraRenderOwner* self) {
    return &self->m_subObject;
}
