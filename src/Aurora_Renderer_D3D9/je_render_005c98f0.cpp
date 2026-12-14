// Function: je_render_005c98f0
// Address:  0x005c98f0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:41:30.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c98f0
/*
 * Notes:
 * Role and Subsystem:
 * SetActiveAurResource is a __cdecl reference-counted global resource setter in the Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp, called from 0x005E70A0). It updates the global active renderer resource pointer at 0x0076F770 while maintaining intrusive reference counts via ReleaseAurResource (0x00599690) and AddRefAurResource (0x00599680).
 * 
 * Parameters and Globals:
 * - pResource ([esp+0x4]): pointer to the new CAurRefCountedResource (reference count stored at +0x04), or NULL to clear the active slot.
 * - g_pActiveResource (global pointer at 0x0076F770): currently bound reference-counted renderer resource.
 * 
 * Algorithm and Side Effects:
 * 1. Loads the current g_pActiveResource; if non-null, calls ReleaseAurResource(g_pActiveResource) (0x00599690), which decrements its reference count at +0x04 and frees it when the count reaches 0.
 * 2. Stores pResource into g_pActiveResource.
 * 3. If pResource is non-null, tail-calls AddRefAurResource(pResource) (0x00599680), incrementing its reference count at +0x04.
 * 
 * Edge Cases and Compiler Codegen:
 * Because Release runs before AddRef without an identity check (`pResource == g_pActiveResource`), passing the same pointer when its reference count is 1 would prematurely release it; callers rely on holding an external reference. Passing NULL safely releases any previous resource and leaves the global cleared. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the final __cdecl call is optimized into a tail jump (`mov [esp+0x4], eax; jmp 0x599680`) with no stack frame or callee-saved registers.
 */

#include "je_common.h"

struct CAurRefCountedResource;

extern CAurRefCountedResource* g_pActiveResource;

extern "C" void ReleaseAurResource(CAurRefCountedResource* pResource);
extern "C" void AddRefAurResource(CAurRefCountedResource* pResource);

void SetActiveAurResource(CAurRefCountedResource* pResource) {
    if (g_pActiveResource != 0) {
        ReleaseAurResource(g_pActiveResource);
    }
    g_pActiveResource = pResource;
    if (pResource != 0) {
        AddRefAurResource(pResource);
    }
}
