// Function: je_render_005b2b40
// Address:  0x005b2b40 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:24.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2b40
/*
 * Notes:
 * Purpose: AuroraRendererD3D9::sub_005b2b40 queries a renderer collection into a temporary local CExoArrayList<RenderEntry*> via the __thiscall helper je_render_005b0380, iterates over every returned entry pointer, and computes the maximum float value stored at offset +0x50 of each entry (floored at 0.0f).
 * 
 * Struct Layouts & Offsets:
 * - CExoArrayList<T> (12 bytes): +0x00 T* element (heap buffer freed via operator delete[] / je_crt_006b2306), +0x04 int32_t num (active item count), +0x08 int32_t array_size (allocated capacity).
 * - RenderEntry: +0x50 float max_value (32-bit IEEE 754 float compared against the running maximum).
 * 
 * ABI & Codegen Rationale:
 * - Calling convention is MSVC __thiscall (this passed in ECX, 0 stack arguments, float returned on the x87 FPU stack ST(0)). ECX is preserved intact into the __thiscall invocation of je_render_005b0380(&entries).
 * - Under /EHsc /O2, declaring float max_val = 0.0f before CExoArrayList<RenderEntry*> entries produces the exact 0x10-byte local stack frame (max_val at [esp+0x0c], entries at [esp+0x10..0x18]) and registers an fs:0x0 SEH unwind frame (state 0 across the potentially throwing CollectEntries call, reset to -1 before inlined destruction).
 * - Initializing num, array_size, and element in that order in the CExoArrayList constructor matches the three zero-stores from ebx, and guarding delete[] element with an explicit null check matches cmp edi, ebx / je around je_crt_006b2306.
 * - Direct comparison and reassignment (entries.element[i]->max_value > max_val) reproduces the x87 fld/fcomp/fnstsw/test ah,0x41 branch and integer-register float copy into [esp+0x0c], as well as the 3-byte lea ecx,[ecx+0x0] loop alignment.
 * 
 * Edge Cases:
 * - If entries.num <= 0, the loop is bypassed via jle and 0.0f is returned.
 * - Entries with values <= 0.0f or NaN fail the strict greater-than test (C3=0 and C0=0), preserving the initial 0.0f floor.
 * - If entries.element remains NULL (no allocation occurred), the destructor skips the deallocation call safely.
 */

#include "je_common.h"

struct RenderEntry {
    uint8_t pad_00[0x50];
    float max_value;
};

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }
};

class AuroraRendererD3D9 {
public:
    void CollectEntries(CExoArrayList<RenderEntry*>* out_list);
    float sub_005b2b40();
};

float AuroraRendererD3D9::sub_005b2b40() {
    float max_val = 0.0f;
    CExoArrayList<RenderEntry*> entries;
    CollectEntries(&entries);
    for (int32_t i = 0; i < entries.num; ++i) {
        if (entries.element[i]->max_value > max_val) {
            max_val = entries.element[i]->max_value;
        }
    }
    return max_val;
}
