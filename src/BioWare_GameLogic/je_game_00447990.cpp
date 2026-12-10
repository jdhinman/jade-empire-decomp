// Function: je_game_00447990
// Address:  0x00447990 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:30:19.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447990
/*
 * Notes:
 * `CSteeringBehavior::SetDirectionMode` (at `0x00447990`, 284 bytes) sets a steering/movement behavior's planar unit direction vector (`m_vDirection`) and mode enum (`m_nDirectionMode`) relative to its owning actor's forward orientation (`m_pOwner->m_vForward`).
 * 
 * ### Parameters & Key Fields
 * - `this` (`CSteeringBehavior*`):
 *   - `+0x2c`: `CFloatVec3 m_vDirection` — normalized horizontal steering direction (`z` cleared to `0.0f` before normalizing via `0x005c0a70`).
 *   - `+0x38`: `CSteeringOwner* m_pOwner` — owning creature/object holding `CFloatVec3 m_vForward` at offset `+0x50`.
 *   - `+0x50`: `int32_t m_nDirectionMode` — active cardinal movement direction relative to facing (`0` = backward/default, `1` = forward, `2` = right strafe, `3` = left strafe).
 * - `nMode` (`int32_t`): Requested cardinal direction mode (`0..3`, with out-of-range values falling back to `0` backward).
 * 
 * ### Algorithm & Side Effects
 * 1. Caches `pOwner = m_pOwner` and copies `vForward = pOwner->m_vForward` onto the stack.
 * 2. Dispatches `nMode` through a 4-entry direct jump table at `0x00447a9c`:
 *    - `case 1`: `m_nDirectionMode = 1; m_vDirection = vForward;` (forward).
 *    - `case 3`: `m_nDirectionMode = 3; m_vDirection.y = vForward.x; m_vDirection.x = -vForward.y;` (90° CCW / left).
 *    - `case 2`: `m_nDirectionMode = 2; m_vDirection.x = vForward.y; m_vDirection.y = -vForward.x;` (90° CW / right).
 *    - `case 0` / `default`: `m_nDirectionMode = 0; m_vDirection = -vForward;` (backward).
 * 3. Zeroes `m_vDirection.z = 0.0f` and normalizes `m_vDirection` in place via `CFloatVec3::Normalize()` (`0x005c0a70`).
 * 
 * ### Compiler Codegen Notes
 * Separating `case 0` from `default` makes MSVC 7.1 `/O2` count 4 cases and emit the 4-entry direct jump table (`0x00447a9c`) before tail-merging `case 0` and `default`. Caching `CSteeringOwner* pOwner = m_pOwner` shifts the scratch register round-robin phase so `case 3` loads `vForward.x` into `ecx` and schedules `mov [eax+0x30], ecx` ahead of `fchs`.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CFloatVec3 operator-() const {
        return CFloatVec3(-x, -y, -z);
    }
    void Normalize();
};

class CSteeringOwner {
public:
    uint8_t m_pad00[0x50];
    CFloatVec3 m_vForward;
};

class CSteeringBehavior {
public:
    uint8_t m_pad00[0x2C];
    CFloatVec3 m_vDirection;
    CSteeringOwner* m_pOwner;
    uint8_t m_pad3C[0x14];
    int32_t m_nDirectionMode;

    void SetDirectionMode(int32_t nMode);
};

void CSteeringBehavior::SetDirectionMode(int32_t nMode) {
    CSteeringOwner* pOwner = m_pOwner;
    CFloatVec3 vForward = pOwner->m_vForward;
    switch (nMode) {
        case 1:
            m_nDirectionMode = 1;
            m_vDirection = vForward;
            break;
        case 3:
            m_nDirectionMode = 3;
            m_vDirection.y = vForward.x;
            m_vDirection.x = -vForward.y;
            break;
        case 2:
            m_nDirectionMode = 2;
            m_vDirection.x = vForward.y;
            m_vDirection.y = -vForward.x;
            break;
        case 0:
            m_nDirectionMode = 0;
            m_vDirection = -vForward;
            break;
        default:
            m_nDirectionMode = 0;
            m_vDirection = -vForward;
            break;
    }
    m_vDirection.z = 0.0f;
    m_vDirection.Normalize();
}
