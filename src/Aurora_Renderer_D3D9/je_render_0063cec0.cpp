// Function: je_render_0063cec0
// Address:  0x0063cec0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:43:45.876Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063cec0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraD3D9ResourceTable::ResolveHandle (Aurora_Renderer_D3D9.cpp) is a core handle-to-pointer lookup method on the D3D9 renderer's resource table singleton, invoked by multiple renderer wrapper entry points to dereference opaque 32-bit resource handles into live D3D9 resource pointers.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the table object in ECX and a single uint32_t nHandle argument on the stack ([esp+0x4], callee-cleaned via ret 0x4). Key fields:
 * - +0x10 (void** m_pDynamicResources): pointer array backing handles with bit 31 set.
 * - +0x30 (void** m_pStaticResources): pointer array backing handles with bit 31 clear.
 * 
 * Algorithm & Side Effects:
 * Pure, read-only lookup with no state mutation. First checks whether nHandle equals the invalid-handle sentinel 0xFFFFFFFFu and immediately returns NULL if so. Otherwise tests bit 31 (0x80000000u): when set, masks off the high bit (nHandle & 0x7FFFFFFFu) and returns m_pDynamicResources[index]; when clear, returns m_pStaticResources[nHandle].
 * 
 * Edge Cases & Invariants:
 * No array bounds or null-table checks are performed; callers must supply either 0xFFFFFFFFu or a valid allocated handle whose lower 31 bits lie within the corresponding table's capacity.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the unsigned bit-31 test (nHandle & 0x80000000u) != 0 lowers to `test eax, eax; jns` (distinguishing it from signed `< 0`, which emits `jge`). The compiler emits a frameless 41-byte function with three inline `ret 0x4` exits, loading +0x10 into ECX on the high-bit path and +0x30 into EDX on the primary path.
 */

#include "je_common.h"

class CAuroraD3D9ResourceTable {
public:
    unsigned char m_pad00[0x10];
    void** m_pDynamicResources;
    unsigned char m_pad14[0x1C];
    void** m_pStaticResources;

    void* ResolveHandle(uint32_t nHandle);
};

void* CAuroraD3D9ResourceTable::ResolveHandle(uint32_t nHandle) {
    if (nHandle == 0xFFFFFFFFu) {
        return 0;
    }
    if ((nHandle & 0x80000000u) != 0) {
        return m_pDynamicResources[nHandle & 0x7FFFFFFFu];
    }
    return m_pStaticResources[nHandle];
}
