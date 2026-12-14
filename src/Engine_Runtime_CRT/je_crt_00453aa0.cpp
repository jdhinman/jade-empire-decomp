// Function: je_crt_00453aa0
// Address:  0x00453aa0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:33:55.529Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00453aa0
/*
 * Notes:
 * Role and Subsystem:
 * CDynamicDataBuffer::AssignCombined is a __thiscall convenience method in the Jade Empire runtime buffer/container layer (Engine_Runtime_CRT.cpp, called from 0x004BA3D0 and 0x004BFEB0). It replaces the container's current elements with a primary input range and immediately appends a secondary input range by chaining AssignItems (0x004539B0) and AppendItems (0x00453A30).
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CDynamicDataBuffer instance whose internal dynamic array header begins at offset +0x1C (active count at +0x1C, capacity at +0x20, managed by AssignItems and AppendItems).
 * - pPrimaryItems ([esp+0x4]): pointer to the first source array of items to copy after clearing the buffer.
 * - nPrimaryCount ([esp+0x8]): signed 32-bit count of elements in pPrimaryItems.
 * - pSecondaryItems ([esp+0xC]): pointer to the second source array of items to append.
 * - nSecondaryCount ([esp+0x10]): signed 32-bit count of elements in pSecondaryItems.
 * 
 * Algorithm and Side Effects:
 * 1. Calls this->AssignItems(pPrimaryItems, nPrimaryCount) (0x004539B0), which resets the element count at [this + 0x1C] to 0 and inserts nPrimaryCount items when nPrimaryCount > 0.
 * 2. Calls this->AppendItems(pSecondaryItems, nSecondaryCount) (0x00453A30), which appends nSecondaryCount items when nSecondaryCount > 0, growing capacity via the engine allocator as needed.
 * 
 * Edge Cases and Compiler Codegen:
 * If nPrimaryCount <= 0, the buffer is still cleared by AssignItems before AppendItems runs; if nSecondaryCount <= 0, AppendItems returns immediately. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), `this` is preserved across both __thiscall invocations in callee-saved ESI, stack arguments are loaded right-to-left into scratch registers and pushed for each call, and the 16 bytes of parameters are cleaned via `ret 0x10`.
 */

#include "je_common.h"

class CDynamicDataBuffer {
public:
    void AssignItems(const void* pItems, int32_t nCount);
    void AppendItems(const void* pItems, int32_t nCount);
    void AssignCombined(
        const void* pPrimaryItems,
        int32_t nPrimaryCount,
        const void* pSecondaryItems,
        int32_t nSecondaryCount);
};

void CDynamicDataBuffer::AssignCombined(
    const void* pPrimaryItems,
    int32_t nPrimaryCount,
    const void* pSecondaryItems,
    int32_t nSecondaryCount)
{
    AssignItems(pPrimaryItems, nPrimaryCount);
    AppendItems(pSecondaryItems, nSecondaryCount);
}
