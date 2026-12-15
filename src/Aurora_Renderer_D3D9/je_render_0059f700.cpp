// Function: je_render_0059f700
// Address:  0x0059f700 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:14:35.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f700
/*
 * Notes:
 * CAurObject::GetWorldBounds (VA 0x0059f700, 67 B, Aurora_Renderer_D3D9.cpp) refreshes an Aurora render object's cached axis-aligned bounding box and copies the resulting minimum and maximum extents to caller-supplied Vector3 output pointers.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CAurObject*` instance.
 * - `pOutMin` (`[esp+0x8]` after `push esi`): `Vector3*` receiving the lower bounding corner.
 * - `pOutMax` (`[esp+0xc]` after `push esi`): `Vector3*` receiving the upper bounding corner.
 * - `this+0x00`: vtable pointer; slot 151 (`+0x25c`) is `virtual void UpdateBounds()`.
 * - `this+0x1a8` (`m_vBoundMin`): `Vector3` (12 bytes) storing cached minimum bounds.
 * - `this+0x1b4` (`m_vBoundMax`): `Vector3` (12 bytes) storing cached maximum bounds.
 * 
 * Algorithm & Side Effects:
 * 1. Dispatches the virtual call `this->UpdateBounds()` (`call DWORD PTR [eax+0x25c]`) to ensure the cached bounds at `+0x1a8` and `+0x1b4` are up to date (neighboring methods initialize empty extents to +/-10000.0f before accumulating geometry).
 * 2. Performs a 12-byte struct copy of `m_vBoundMin` into `*pOutMin` and a 12-byte struct copy of `m_vBoundMax` into `*pOutMax`. Both output pointers are assumed non-null.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` saves `this` in `esi`, emits an unrolled 3-dword copy via `lea ecx, [esi+0x1a8]` for `*pOutMin`, then advances `esi` in place with `add esi, 0x1b4` for the second 3-dword copy into `*pOutMax` before restoring `esi` and returning with `ret 0x8`.
 */

#include "je_common.h"

#define DECL_VSLOT_4(n) \
    virtual void ReservedSlot_##n##_0(); \
    virtual void ReservedSlot_##n##_1(); \
    virtual void ReservedSlot_##n##_2(); \
    virtual void ReservedSlot_##n##_3();

#define DECL_VSLOT_16(n) \
    DECL_VSLOT_4(n##_0) \
    DECL_VSLOT_4(n##_1) \
    DECL_VSLOT_4(n##_2) \
    DECL_VSLOT_4(n##_3)

class CAurObject {
public:
    DECL_VSLOT_16(0)
    DECL_VSLOT_16(1)
    DECL_VSLOT_16(2)
    DECL_VSLOT_16(3)
    DECL_VSLOT_16(4)
    DECL_VSLOT_16(5)
    DECL_VSLOT_16(6)
    DECL_VSLOT_16(7)
    DECL_VSLOT_16(8)
    DECL_VSLOT_4(9_0)
    virtual void ReservedSlot_9_1_0();
    virtual void ReservedSlot_9_1_1();
    virtual void ReservedSlot_9_1_2();
    virtual void UpdateBounds(); // vtable offset 0x25c (slot 151)

    unsigned char m_pad04[0x1a4];
    Vector3 m_vBoundMin; // 0x1a8
    Vector3 m_vBoundMax; // 0x1b4

    void GetWorldBounds(Vector3* pOutMin, Vector3* pOutMax);
};

void CAurObject::GetWorldBounds(Vector3* pOutMin, Vector3* pOutMax) {
    UpdateBounds();
    *pOutMin = m_vBoundMin;
    *pOutMax = m_vBoundMax;
}
