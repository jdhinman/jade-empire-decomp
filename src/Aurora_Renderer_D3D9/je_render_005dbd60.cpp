// Function: je_render_005dbd60
// Address:  0x005dbd60 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:28:03.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbd60
/*
 * Notes:
 * Default constructor for an Aurora renderer bounding/state descriptor (`CAurSceneNodeBounds::CAurSceneNodeBounds`, `Aurora_Renderer_D3D9.cpp`, VA 0x005dbd60, 68 bytes, __thiscall returning `this` in EAX).
 * 
 * Struct layout & fields:
 * - `+0x00..+0x0c`: Four 32-bit fields (`m_nField00..m_nField0C`) zero-initialized.
 * - `+0x10`: 8-bit flag `m_bFlag10` (0), followed by 3 bytes padding.
 * - `+0x14`: 32-bit field `m_nField14` (0).
 * - `+0x18`: 8-bit flag `m_bFlag18` (0), followed by 3 bytes padding.
 * - `+0x1c..+0x24`: `CAurVector m_vBoundsMin` (three floats), default-constructed to `(0.0f, 0.0f, 0.0f)` and then set to `(-1.0f, -1.0f, -1.0f)` (`0xbf800000`) via inline `Set()`.
 * - `+0x28..+0x30`: `Vector3 m_vBoundsMax` (three floats), initialized to `(1.0f, 1.0f, 1.0f)` (`0x3f800000`).
 * - `+0x34..+0x35`: Two 8-bit flags (`m_bFlag34`, `m_bFlag35`) zero-initialized.
 * 
 * Codegen details:
 * - Because `m_vBoundsMin` has a default constructor zeroing its components, MSVC 7.1 `/O2` emits the three zero stores at `+0x1c..+0x24` before the constructor body. Invoking inline `m_vBoundsMin.Set(-1.0f, -1.0f, -1.0f)` keeps the `-1.0f` stores scheduled after `+0x00..+0x18` while hoisting `mov edx, 0xbf800000` ahead of `+0x00`.
 */

#include "je_common.h"

struct CAurVector {
    float x;
    float y;
    float z;

    CAurVector() : x(0.0f), y(0.0f), z(0.0f) {}
    void Set(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
};

class CAurSceneNodeBounds {
public:
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint8_t m_bFlag10;
    uint32_t m_nField14;
    uint8_t m_bFlag18;
    CAurVector m_vBoundsMin;
    Vector3 m_vBoundsMax;
    uint8_t m_bFlag34;
    uint8_t m_bFlag35;

    CAurSceneNodeBounds();
};

CAurSceneNodeBounds::CAurSceneNodeBounds() {
    m_nField00 = 0;
    m_nField04 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_bFlag10 = 0;
    m_nField14 = 0;
    m_bFlag18 = 0;
    m_vBoundsMin.Set(-1.0f, -1.0f, -1.0f);
    m_vBoundsMax.x = 1.0f;
    m_vBoundsMax.y = 1.0f;
    m_vBoundsMax.z = 1.0f;
    m_bFlag34 = 0;
    m_bFlag35 = 0;
}
