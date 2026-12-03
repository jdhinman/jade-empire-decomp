// Function: je_ui_005354f0
// Address:  0x005354f0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:34.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005354f0
/*
 * Notes:
 * Compiler-generated MSVC 2003 vector deleting destructor (sub_005354f0) for a 0x38c-byte (908-byte) UI menu class in UI_GUI_Menus.cpp. Uses __thiscall (this in ECX, one 32-bit flags parameter on stack, callee cleanup ret 0x4). Bit 1 (flags & 2) distinguishes array deletion from scalar deletion: in array mode, the element count is read from the 4-byte cookie at offset -0x4 ([esi-4]) and passed with element size 0x38c and member destructor &CUIMenu::Destroy (je_ui_00535480) to __stdcall __ehvec_dtor (je_crt_006b2816), returning the base allocation pointer (this - 4). In scalar mode, Destroy() is invoked directly on this. Bit 0 (flags & 1) controls deallocation via __cdecl operator delete (je_crt_006b2306) on either the array cookie base or this, allowing non-freeing stack or placement-new teardown when bit 0 is clear.
 */

#include "je_common.h"

struct CUIMenu {
    uint8_t m_pad[0x38c];
    void Destroy();
    void* sub_005354f0(uint32_t flags);
};

extern "C" void __stdcall ehvec_dtor(void* ptr, uint32_t size, int count, void (CUIMenu::*dtor)());
extern "C" void __cdecl crt_free(void* ptr);

void* CUIMenu::sub_005354f0(uint32_t flags) {
    if (flags & 2) {
        uint32_t* header = ((uint32_t*)this) - 1;
        ehvec_dtor(this, 0x38c, *header, &CUIMenu::Destroy);
        if (flags & 1) {
            crt_free(header);
        }
        return header;
    }
    Destroy();
    if (flags & 1) {
        crt_free(this);
    }
    return this;
}
