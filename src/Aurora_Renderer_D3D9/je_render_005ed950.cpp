// Function: je_render_005ed950
// Address:  0x005ed950 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:50.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ed950
/*
 * Notes:
 * Node sub-array cleanup method in Aurora_Renderer_D3D9.cpp at VA 0x005ed950 (130 bytes, called from je_render_005f0e00). Uses __thiscall (this in ECX, 0 stack arguments). RenderManager holds an array of RenderNode* pointers at +0x48c (nodes) and a signed 32-bit count at +0x490 (nodeCount). Each RenderNode embeds a two-field dynamic array (RenderSubArray: +0x00 uint32_t* element, +0x04 int32_t array_size) at offset +0x64. Iterates i = 0 .. nodeCount - 1 and invokes the inlined Allocate(0) helper on each node sub-array, resetting array_size and element to 0 and freeing the old buffer via CRT free/delete (je_crt_006b2306) when non-null. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Ob2 /Oy), inlining Allocate(0) eliminates the new[] branch while retaining the branchless min(oldSize, 0) idiom (test ecx,ecx; setg dl; sub edx,1; and edx,ecx), the unreachable copy loop, the EBP spill/reload for this across the inner loop, and the 16-byte loop-header alignment NOPs (lea esp,[esp+0]; mov edi,edi).
 */

#include "je_common.h"

extern "C" void free(void* ptr);

struct RenderSubArray {
    uint32_t* element;
    int32_t array_size;

    void Allocate(int32_t newSize) {
        uint32_t* oldElement = this->element;
        int32_t oldSize = this->array_size;
        this->array_size = newSize;
        if (newSize > 0) {
            this->element = new uint32_t[newSize];
        } else {
            this->element = 0;
        }
        int32_t copyCount = (oldSize > newSize) ? newSize : oldSize;
        for (int32_t j = 0; j < copyCount; ++j) {
            this->element[j] = oldElement[j];
        }
        if (oldElement != 0) {
            free(oldElement);
        }
    }
};

struct RenderNode {
    uint8_t pad00[0x64];
    RenderSubArray entries;
};

struct RenderManager {
    uint8_t pad00[0x48c];
    RenderNode** nodes;
    int32_t nodeCount;

    void sub_005ed950();
};

void RenderManager::sub_005ed950() {
    for (int32_t i = 0; i < this->nodeCount; ++i) {
        this->nodes[i]->entries.Allocate(0);
    }
}
