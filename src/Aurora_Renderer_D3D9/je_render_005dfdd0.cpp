// Function: je_render_005dfdd0
// Address:  0x005dfdd0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:26:11.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dfdd0
/*
 * Notes:
 * CAurSceneWrapper::CastRay (VA 0x005dfdd0, 68 B, Aurora_Renderer_D3D9.cpp) is a convenience forwarding method that invokes the 4-argument `CAurSceneImpl::CastRay` (VA `0x5acbb0`) on an embedded scene/collision sub-object at offset `+0x4`, supplying `NULL` (`0`) for the optional output/result pointer parameter.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 28 bytes via `ret 0x1c`): `CAurSceneWrapper*` outer wrapper whose embedded `CAurSceneImpl` sub-object begins at `this+0x4`.
 * - `vOrigin` (`[esp+0x4..0xf]`): `Vector3` passed by value (12 bytes).
 * - `vTarget` (`[esp+0x10..0x1b]`): `Vector3` passed by value (12 bytes).
 * - `nFlags` (`[esp+0x1c]`): `uint32_t` query/filter flags passed by value.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes `0` (`pHitResult = NULL`) and `nFlags`, then copies `vTarget` and `vOrigin` by value onto the outgoing argument stack (each as a 12-byte `sub esp, 0xc` + 3-dword store sequence).
 * 2. Adjusts `this` by `+0x4` (`add ecx, 0x4`) to address `m_scene` and calls `CAurSceneImpl::CastRay` (VA `0x5acbb0`, which checks `pHitResult == NULL` and falls back to a static scratch buffer at `0x79e190`).
 * 3. Returns the callee's result directly in `EAX` and cleans the 28-byte argument frame via `ret 0x1c`.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` emits no frame pointer or callee-saved register pushes, interleaving `add ecx, 0x4` right before the final dword store of `vOrigin.z` for scheduling and matching all 22 instructions verbatim.
 */

#include "je_common.h"

class CAurSceneImpl {
public:
    int m_nReserved;
    int CastRay(Vector3 vOrigin, Vector3 vTarget, uint32_t nFlags, void* pHitResult);
};

class CAurSceneWrapper {
public:
    void* m_pVtable;
    CAurSceneImpl m_scene;

    int CastRay(Vector3 vOrigin, Vector3 vTarget, uint32_t nFlags);
};

int CAurSceneWrapper::CastRay(Vector3 vOrigin, Vector3 vTarget, uint32_t nFlags) {
    return m_scene.CastRay(vOrigin, vTarget, nFlags, 0);
}
