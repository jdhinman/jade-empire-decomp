// Function: je_render_005de4e0
// Address:  0x005de4e0 (258 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:44:24.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005de4e0
/*
 * Notes:
 * `CRotatingController::UpdateOrientation` (at `0x005de4e0`, 258 bytes) advances a scene-node rotation controller by invoking its base update and, when active, composing a per-tick Euler angle delta quaternion onto the attached `CRenderNode`'s current orientation quaternion.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CRotatingController*`):
 *   - `+0x10`: `CRenderNode* m_pRenderNode` — scene render node whose virtual slot 40 (`+0xa0`) is `SetOrientation(CQuaternion)` (returning the previous/applied `CQuaternion` by value) and virtual slot 44 (`+0xb0`) is `GetOrientation()` (returning `CQuaternion` by value).
 *   - `+0x2c`: `float m_fPitch` — pitch angle delta.
 *   - `+0x30`: `float m_fYaw` — yaw angle delta.
 *   - `+0x34`: `float m_fRoll` — roll angle delta.
 * - `nParam` (`int32_t`): Tick/update parameter forwarded to `BaseUpdate` (`0x005de1b0`).
 * 
 * ### Algorithm & Side Effects
 * 1. Calls `nResult = BaseUpdate(nParam)` (`0x005de1b0`).
 * 2. If `nResult != 0`:
 *    - Converts `(m_fRoll, m_fPitch, m_fYaw)` into a delta `CQuaternion` via `__cdecl EulerToQuaternion` (`0x005c4cc0`, hidden sret pointer).
 *    - Queries `m_pRenderNode->GetOrientation()` (`vfunc +0xb0`).
 *    - Multiplies `qCur * qDelta` using Hamilton quaternion multiplication (`(w, x, y, z)`) and passes the resulting 16-byte `CQuaternion` by value to `m_pRenderNode->SetOrientation(...)` (`vfunc +0xa0`).
 * 3. Returns `nResult`.
 * 
 * ### Compiler Codegen Notes
 * Writing `m_pRenderNode->SetOrientation(m_pRenderNode->GetOrientation() * EulerToQuaternion(m_fRoll, m_fPitch, m_fYaw))` as a single chained expression with force-inlined `CQuaternion operator*` reproduces MSVC 7.1 `/O2`'s exact 64-byte (`sub esp, 0x40`) stack layout (`-0x30` for `EulerToQuaternion` sret, `-0x20` for `GetOrientation` sret, `-0x40` for product temporary, `-0x10` for `SetOrientation` discarded sret) and right-to-left evaluation order (`EulerToQuaternion` first into `esi`, `GetOrientation` second into `eax`).
 */

#include "je_common.h"

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

__forceinline CQuaternion operator*(const CQuaternion& a, const CQuaternion& b) {
    return CQuaternion(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.y * b.z + a.x * b.w + a.w * b.x - a.z * b.y,
        a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w,
        a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w
    );
}

extern CQuaternion __cdecl EulerToQuaternion(float fRoll, float fPitch, float fYaw);

class CRenderNode {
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
    virtual CQuaternion SetOrientation(CQuaternion q) { return q; }
    virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual CQuaternion GetOrientation() { return CQuaternion(); }
};

class CRotatingController {
public:
    uint8_t m_pad00[0x10];
    CRenderNode* m_pRenderNode;
    uint8_t m_pad14[0x18];
    float m_fPitch;
    float m_fYaw;
    float m_fRoll;

    int32_t BaseUpdate(int32_t nParam);
    int32_t UpdateOrientation(int32_t nParam);
};

int32_t CRotatingController::UpdateOrientation(int32_t nParam) {
    int32_t nResult = BaseUpdate(nParam);
    if (nResult) {
        m_pRenderNode->SetOrientation(m_pRenderNode->GetOrientation() * EulerToQuaternion(m_fRoll, m_fPitch, m_fYaw));
    }
    return nResult;
}
