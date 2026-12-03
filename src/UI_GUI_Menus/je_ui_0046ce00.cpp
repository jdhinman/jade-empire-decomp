// Function: je_ui_0046ce00
// Address:  0x0046ce00 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:41:46.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046ce00
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall vector deleting destructor (VA 0x0046CE00, 84 bytes, ret 0x4) for a 44-byte (0x2C) menu class. Takes a bitmask flags argument on the stack (read via byte load into BL) with `this` in ECX/ESI. When bit 1 (`flags & 2`, array delete) is set, it reads the 32-bit element-count cookie at `[this - 0x4]` (`esi - 4`), computes the base allocation pointer `base = (char*)this - 4` in EDI, and calls the __stdcall CRT array destructor helper `je_crt_006b2816` (`__ehvec_dtor`) with `(this, 0x2C, count, &elem_dtor)`. Because `__ehvec_dtor` is __stdcall (callee cleans 16 bytes), no `add esp` follows the call. If bit 0 (`flags & 1`) is also set, it frees `base` via __cdecl `je_crt_006b2306` (`operator delete`) and returns `base`. When bit 1 is clear (scalar delete), it invokes the __thiscall destructor `je_game_00453c60` on `this`, conditionally frees `this` via `je_crt_006b2306` when `flags & 1` is set, and returns `this`. Edge cases: `flags=0` runs scalar destruction without freeing; `flags=1` runs scalar destruction and frees `this`; `flags=2` destroys array elements without freeing `this - 4`; `flags=3` destroys array elements and frees `this - 4`.
 */

#include "je_common.h"

extern "C" {
void __stdcall ehvec_dtor(void *ptr, uint32_t size, int32_t count, void (*dtor)());
void __cdecl free_mem(void *ptr);
void elem_dtor();
}

struct UIMenuItem {
    uint8_t data[0x2c];
    void Destroy();
    void *sub_0046ce00(uint32_t flags);
};

void *UIMenuItem::sub_0046ce00(uint32_t flags) {
    if (flags & 2) {
        uint32_t *base = (uint32_t *)((char *)this - 4);
        ehvec_dtor(this, 0x2c, *base, &elem_dtor);
        if (flags & 1) {
            free_mem(base);
        }
        return base;
    }
    Destroy();
    if (flags & 1) {
        free_mem(this);
    }
    return this;
}
