// Function: je_crt_004ff8e0
// Address:  0x004ff8e0 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:25:34.469Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ff8e0
/*
 * Notes:
 * `CCameraController::ResetCameraPosition` (at `0x004ff8e0`, 285 bytes) resets the active camera controller to either its cached target position or default zeroed orientation/offset state when not locked.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CCameraController*`):
 *   - `+0x00`: vtable pointer, with `SetTargetPosition(CFloatVec3, int32_t)` at slot 20 (`+0x50`).
 *   - `+0x28`: `CFloatVec3 m_vCachedPos` — saved target position restored when `m_bHasCachedPos` is set.
 *   - `+0x34`: `CFloatVec3 m_vVelocity` — camera velocity vector cleared to `(0, 0, 0)` on a full reset.
 *   - `+0x40`: `CCameraNode* m_pCameraNode` — underlying scene camera node; virtual slot 68 (`+0x110`) is `SetOffset(CFloatVec3, float, int32_t)` and slot 73 (`+0x124`) is `SetRotation(CFloatVec3, int32_t)`.
 *   - `+0x44`: `float m_fDefaultDistance` — default follow distance passed to `SetOffset`.
 *   - `+0x48`: `int32_t m_bHasCachedPos` — flag indicating whether `m_vCachedPos` should be restored instead of zeroing the camera.
 *   - `+0x4c`: `int32_t m_bLocked` — when non-zero, suppresses all camera movement while still returning `1`.
 * - `bForceReset` (`int32_t`): When non-zero, clears `m_bHasCachedPos` to force a full zero-rotation reset.
 * 
 * ### Algorithm & Side Effects
 * 1. Returns `0` immediately if `m_pCameraNode` is null.
 * 2. If `bForceReset` is non-zero, clears `m_bHasCachedPos = 0`.
 * 3. If `m_bLocked` is zero:
 *    - If `m_bHasCachedPos` is non-zero, invokes virtual `SetTargetPosition(m_vCachedPos, 0)` and returns `1`.
 *    - Otherwise zeros `m_vVelocity`, calls `m_pCameraNode->SetRotation(CFloatVec3(0, 0, 0), 1)`, and calls `m_pCameraNode->SetOffset(CFloatVec3(0, 0, 0), m_fDefaultDistance, 1)`.
 * 4. Returns `1`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` allocates a single 12-byte (`sub esp, 0xc`) temporary `CFloatVec3` buffer reused across all three `CFloatVec3(0.0f, 0.0f, 0.0f)` constructions, zeroing its three DWORDs and copying them via integer registers (`eax`/`edi`/`esi`) into `m_vVelocity` and the two by-value stack arguments.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CCameraNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual void V38() {} virtual void V39() {} virtual void V3A() {} virtual void V3B() {}
    virtual void V3C() {} virtual void V3D() {} virtual void V3E() {} virtual void V3F() {}
    virtual void V40() {} virtual void V41() {} virtual void V42() {} virtual void V43() {}
    virtual void SetOffset(CFloatVec3 vOffset, float fDist, int32_t bFlag) {}
    virtual void V45() {} virtual void V46() {} virtual void V47() {} virtual void V48() {}
    virtual void SetRotation(CFloatVec3 vRot, int32_t bFlag) {}
};

class CCameraController {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void SetTargetPosition(CFloatVec3 vPos, int32_t bFlag) {}

    uint8_t m_pad04[0x24];
    CFloatVec3 m_vCachedPos;
    CFloatVec3 m_vVelocity;
    CCameraNode* m_pCameraNode;
    float m_fDefaultDistance;
    int32_t m_bHasCachedPos;
    int32_t m_bLocked;

    int32_t ResetCameraPosition(int32_t bForceReset);
};

int32_t CCameraController::ResetCameraPosition(int32_t bForceReset) {
    if (!m_pCameraNode) {
        return 0;
    }
    if (bForceReset) {
        m_bHasCachedPos = 0;
    }
    if (!m_bLocked) {
        if (m_bHasCachedPos) {
            SetTargetPosition(m_vCachedPos, 0);
            return 1;
        }
        m_vVelocity = CFloatVec3(0.0f, 0.0f, 0.0f);
        m_pCameraNode->SetRotation(CFloatVec3(0.0f, 0.0f, 0.0f), 1);
        m_pCameraNode->SetOffset(CFloatVec3(0.0f, 0.0f, 0.0f), m_fDefaultDistance, 1);
    }
    return 1;
}
