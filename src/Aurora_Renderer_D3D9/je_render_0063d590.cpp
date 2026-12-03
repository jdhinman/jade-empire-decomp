// Function: je_render_0063d590
// Address:  0x0063d590 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:54.469Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d590
/*
 * Notes:
 * Purpose: Reallocates the backing array of an Aurora Engine CExoArrayList<T> specialization with 16-byte POD elements (such as a 4-dword renderer descriptor or Vector4) inside Aurora_Renderer_D3D9.cpp. It reserves storage for newSize elements, copies up to min(newSize, num) existing entries into the new buffer, and frees the previous buffer.
 * 
 * Struct Layout (CExoArrayList<T>):
 * - +0x00: T* element (pointer to contiguous 16-byte element buffer)
 * - +0x04: int32_t num (current logical element count)
 * - +0x08: int32_t array_size (allocated capacity in elements)
 * 
 * ABI & Codegen Rationale:
 * - Uses __thiscall (this in ecx, int32_t newSize on stack, callee cleanup ret 0x4).
 * - Computes copyCount = (newSize < num) ? newSize : num into ebp before checking newSize != 0.
 * - For non-zero newSize, allocates newSize << 4 bytes via operator new[] (je_crt_006b27aa), stores directly into this->element, and tests if (element) to set array_size = newSize or else restore element = oldElement and return early (producing the exact je polarity and early epilogue).
 * - Copies elements via element[i] = oldElement[i]; MSVC .NET 2003 emits a 4-DWORD per-iteration copy loop and reloads this->element ([esi]) each iteration due to pointer aliasing.
 * - Frees oldElement with delete[] (je_crt_006b2306) guarded by a non-null check.
 * 
 * Edge Cases:
 * - newSize == 0 sets array_size = 0 and element = nullptr, skips the copy loop when copyCount <= 0, and releases oldElement if non-null.
 * - On allocation failure, element is restored to oldElement and the method returns without altering array_size or freeing oldElement.
 * - Note that num (+0x04) is intentionally left unmodified by Allocate; callers clamp or update num independently.
 */

#include "je_common.h"

struct RenderArrayElement16 {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
};

class RenderArrayList16 {
public:
    RenderArrayElement16* element;
    int32_t num;
    int32_t array_size;

    void sub_0063d590(int32_t newSize);
};

void RenderArrayList16::sub_0063d590(int32_t newSize) {
    RenderArrayElement16* oldElement = element;
    int32_t copyCount = (newSize < num) ? newSize : num;
    if (newSize != 0) {
        element = new RenderArrayElement16[newSize];
        if (element) {
            array_size = newSize;
        } else {
            element = oldElement;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }
    for (int32_t i = 0; i < copyCount; ++i) {
        element[i] = oldElement[i];
    }
    if (oldElement) {
        delete[] oldElement;
    }
}
