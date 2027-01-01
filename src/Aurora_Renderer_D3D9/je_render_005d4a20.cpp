// Function: je_render_005d4a20
// Address:  0x005d4a20 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:47.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4a20
/*
 * Notes:
 * Publishes a new Direct3D device pointer used by the Aurora renderer. If a previous device pointer is already stored in the global slot, the function first calls ReleaseDx9Resources (0x005d27a0) so COM surfaces, shaders, and stream bindings from the old device are dropped before the slot is overwritten. The incoming pointer is then written to that same global. A null replacement leaves the slot empty and returns; a non-null replacement tail-jumps into the bind/init path so the new device becomes current. Callers such as the renderer reset path must not leave a stale non-null pointer in the slot, because any later set will treat it as live and attempt teardown. The global is compared and stored as a 32-bit pointer with no extra refcount in this thunk. Mods that swap devices should invoke this setter rather than writing the global directly, otherwise the old device resources leak and the new device is never bound.
 */

#include "je_common.h"

extern void* g_pBoundDevice;
extern "C" void ReleaseDx9Resources();
extern "C" void BindDx9Device();
extern "C" void sub_005d4a20(void* pDevice) {
    if (g_pBoundDevice)
        ReleaseDx9Resources();
    g_pBoundDevice = pDevice;
    if (pDevice)
        BindDx9Device();
}
