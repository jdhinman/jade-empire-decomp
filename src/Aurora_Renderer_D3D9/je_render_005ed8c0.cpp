// Function: je_render_005ed8c0
// Address:  0x005ed8c0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:11:04.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ed8c0
/*
 * Notes:
 * Purpose: Clears and deallocates the per-entry dynamic 32-bit array (`indexList`) for every entry in a D3D9 renderer container in Aurora_Renderer_D3D9.cpp (VA 0x005ed8c0, 130 bytes, called from je_render_005f0e00). Struct offsets: `RenderContainer` has `RenderEntry** entries` at +0x48c and `int32_t entryCount` at +0x490; each `RenderEntry` embeds a `RenderIntList` (BioWare dynamic array header) at +0x6c with `uint32_t* data` at +0x6c (+0x00) and `int32_t count` at +0x70 (+0x04). Calling convention: 32-bit x86 __thiscall (`this` in ECX, 0 stack arguments, plain `ret`), calling __cdecl deallocator `je_crt_006b2306` (`operator delete[]` / `free`) for each non-null buffer. VC7.1 codegen idioms: Inlining `Resize(0)` under MSVC .NET 2003 (/O2 /Ob2 /Oy) folds `min(oldCount, 0)` into the branchless `xor edx,edx; test ecx,ecx; setg dl; sub edx,1; and edx,ecx` idiom, retains the copy loop (unreachable for positive counts, only executing if `oldCount < 0`), spills `this` across the inner loop, and aligns the outer loop header with `lea esp,[esp+0]; mov edi,edi`.
 */

#include "je_common.h"

extern "C" void FreeBlock(void* ptr);

struct RenderIntList {
    uint32_t* data;
    int32_t count;

    void Resize(int32_t newCount) {
        int32_t oldCount = count;
        uint32_t* oldData = data;
        count = newCount;
        data = 0;
        int32_t copyCount = (oldCount > newCount) ? newCount : oldCount;
        for (int32_t j = 0; j < copyCount; ++j) {
            data[j] = oldData[j];
        }
        if (oldData) {
            FreeBlock(oldData);
        }
    }
};

struct RenderEntry {
    uint8_t pad00[0x6c];
    RenderIntList indexList;
};

struct RenderContainer {
    uint8_t pad00[0x48c];
    RenderEntry** entries;
    int32_t entryCount;

    void sub_005ed8c0();
};

void RenderContainer::sub_005ed8c0() {
    for (int32_t i = 0; i < entryCount; ++i) {
        entries[i]->indexList.Resize(0);
    }
}
