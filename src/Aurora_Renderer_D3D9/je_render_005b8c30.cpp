// Function: je_render_005b8c30
// Address:  0x005b8c30 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:03.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8c30
/*
 * Notes:
 * BioWare CExoArrayList<T>::Insert implementation in Aurora_Renderer_D3D9.cpp at VA 0x005b8c30 (130 bytes) for a 40-byte (0x28, 10 DWORDs) POD renderer entry struct. Uses __thiscall (this in ECX, 2 stack args: const RenderEntry& item at [esp+0x14] and int32_t index at [esp+0x18], callee-cleaned via ret 0x8). Layout of RenderArrayList: +0x00 RenderEntry* element, +0x04 int32_t num, +0x08 int32_t array_size. First checks if needed = num + 1 exceeds array_size; if so, doubles capacity (starting at 8 when array_size == 0) until newSize >= needed and calls Allocate(newSize) (je_render_005b7680). Then increments num, shifts elements [index..old_num-1] upward by one slot using a backward loop with rep movsd (ecx=0xa), and copies item into element[index] via rep movsd. Caching needed = num + 1 in a local lets MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Oy) keep needed in EAX and newSize in ECX without reloading [ebx+0x4] or inserting loop alignment NOPs.
 */

#include "je_common.h"

struct RenderEntry {
    uint32_t data[10];
};

struct RenderArrayList {
    RenderEntry* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t newSize);
    void sub_005b8c30(const RenderEntry& item, int32_t index);
};

void RenderArrayList::sub_005b8c30(const RenderEntry& item, int32_t index) {
    int32_t needed = this->num + 1;
    if (needed > this->array_size) {
        int32_t newSize;
        if (this->array_size != 0) {
            newSize = this->array_size * 2;
        } else {
            newSize = 8;
        }
        while (newSize < needed) {
            newSize *= 2;
        }
        this->Allocate(newSize);
    }

    int32_t cur = this->num;
    this->num = cur + 1;
    for (int32_t i = cur; i > index; --i) {
        this->element[i] = this->element[i - 1];
    }
    this->element[index] = item;
}
