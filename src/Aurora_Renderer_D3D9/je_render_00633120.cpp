// Function: je_render_00633120
// Address:  0x00633120 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:08.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633120
/*
 * Notes:
 * Purpose: Compiler-generated vector deleting destructor for a 0x8c-byte (140-byte) D3D9 renderer object in Aurora_Renderer_D3D9.cpp. Struct offsets: sizeof(object) == 0x8c; for heap-allocated arrays (flags & 2), the 4-byte element count cookie sits at [this - 0x4], so the raw allocation base returned and passed to operator delete is (uint8_t*)this - 4. ABI & codegen: Defined as a non-static member method (implicit __thiscall, ECX=this, 1 stack arg, ret 0x4). MSVC optimizes bitmask tests on flags by loading the low byte (mov bl, BYTE PTR [esp+0x8]). Bit 1 (0x2) selects array teardown via __stdcall __ehvec_dtor (je_crt_006b2816) with element size 0x8c and destructor je_render_0059ce00; otherwise it invokes je_render_0059ce00 directly on ECX=this. Bit 0 (0x1) conditionally calls __cdecl operator delete (je_crt_006b2306) on the allocation base (this - 4 for arrays, this for scalars) and returns that pointer in EAX. Edge cases: flags=0 runs scalar dtor without freeing; flags=1 destroys and frees scalar; flags=2 runs array dtors without freeing; flags=3 destroys array and frees cookie-prefixed block.
 */

#include "je_common.h"

extern "C" {
void __stdcall je_crt_006b2816(void* ptr, uint32_t size, int32_t count, void (__fastcall *dtor)(void*));
void __cdecl je_crt_006b2306(void* ptr);
void __fastcall je_render_0059ce00(void* self);
}

struct AuroraObj {
    uint8_t data[0x8c];
    void* sub_00633120(uint32_t flags);
};

void* AuroraObj::sub_00633120(uint32_t flags) {
    if (flags & 2) {
        uint32_t* header = (uint32_t*)((uint8_t*)this - 4);
        je_crt_006b2816(this, 0x8c, (int32_t)(*header), je_render_0059ce00);
        if (flags & 1) {
            je_crt_006b2306(header);
        }
        return header;
    } else {
        je_render_0059ce00(this);
        if (flags & 1) {
            je_crt_006b2306(this);
        }
        return this;
    }
}
