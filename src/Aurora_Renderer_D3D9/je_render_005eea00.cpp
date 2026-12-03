// Function: je_render_005eea00
// Address:  0x005eea00 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:46.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eea00
/*
 * Notes:
 * Function sub_005eea00 (je_render_005eea00 in Aurora_Renderer_D3D9.cpp, called by je_render_005f0ff0) is the deep copy assignment operator for a nested BioWare Aurora/Odyssey dynamic array (CExoArrayList<CExoArrayList<uint32_t>>, or any 4-byte scalar/pointer element type). Both outer and inner array containers share a 12-byte (0x0c) layout: offset +0x00 holds the heap buffer pointer (element), offset +0x04 holds the signed 32-bit element count (num), and offset +0x08 holds the allocated capacity (array_size). The method uses standard MSVC __thiscall (this in ECX, const reference parameter at [esp+4], callee cleans 4 bytes via ret 0x4, returning *this in EAX). Caching int32_t count = other.num before setting num = 0 and invoking out-of-line Allocate(count) (je_render_005ee8c0 for the outer list, je_render_0059a2d0 for each inner list) ensures MSVC .NET 2003 (/O2 /Ob2 /Oy) keeps count in a callee-saved register (EDI outer, EBX inner) across the Allocate call without memory reloads, schedules the num = count store alongside the count <= 0 guard, strength-reduces the outer loop into a countdown in [esp+0x10] with a 0x0c-byte stride in EBP, and keeps the inlined inner copy loop indexed by eax*4. Edge cases: when outer num <= 0 the function takes an early exit before pushing EBX and returns this directly; inner lists with num <= 0 skip the 4-byte element copy loop and advance to the next 12-byte slot. Because num is zeroed before Allocate without an explicit this == &other guard, self-assignment assumes Allocate preserves existing storage when capacity already satisfies count.
 */

#include "je_common.h"

class InnerArrayList {
public:
    uint32_t* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t size);

    InnerArrayList& operator=(const InnerArrayList& other) {
        int32_t count = other.num;
        num = 0;
        Allocate(count);
        num = count;
        for (int32_t i = 0; i < count; ++i) {
            element[i] = other.element[i];
        }
        return *this;
    }
};

class OuterArrayList {
public:
    InnerArrayList* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t size);

    OuterArrayList& sub_005eea00(const OuterArrayList& other);
};

OuterArrayList& OuterArrayList::sub_005eea00(const OuterArrayList& other) {
    int32_t count = other.num;
    num = 0;
    Allocate(count);
    num = count;
    for (int32_t i = 0; i < count; ++i) {
        element[i] = other.element[i];
    }
    return *this;
}
