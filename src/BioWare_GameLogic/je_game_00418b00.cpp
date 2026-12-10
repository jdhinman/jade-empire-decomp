// Function: je_game_00418b00
// Address:  0x00418b00 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:44:01.049Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418b00
/*
 * Notes:
 * COrbitCameraController::BeginOrbit initializes an orbital camera pan/sweep around a world-space focus point at a specified tangential speed in the BioWare game logic subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`COrbitCameraController*`):
 *   - `+0x38` (`CCameraTarget* m_pTarget`): active camera or subject interface providing `virtual CVector3 GetPosition()` at vtable `+0x28`.
 *   - `+0x68` (`float m_fOrbitSpeed`): stored scalar orbit speed.
 *   - `+0x6c` (`CVector3 m_vFocusPoint`): world-space center of the orbit.
 *   - `+0x78` (`CVector3 m_vOrbitVelocity`): computed tangential velocity vector perpendicular to both the radial vector and world-up `(0, 0, 1)`.
 *   - `+0xcc` (`uint32_t m_nPrevStateFlags`): saved copy of the prior controller state bitmask.
 *   - `+0xd0` (`uint32_t m_nStateFlags`): active controller state bitmask (bit `0x2000` marks orbital motion active).
 * - `vFocusPoint` (`CVector3`, passed by value on stack `[esp+0x3c..0x44]`): world-space orbit pivot.
 * - `fOrbitSpeed` (`float`, `[esp+0x48]`): tangential orbit speed multiplier.
 * 
 * Algorithm and side effects:
 * Queries the target's current world position via `m_pTarget->GetPosition()`, subtracts `vFocusPoint` to obtain the radial vector `vDir`, normalizes `vDir` via `NormalizeVector` (`0x5c0b50`), and computes `CrossProduct(NormalizeVector(vDir), CVector3(0.0f, 0.0f, 1.0f))` (`0x5c0c00`) to get a horizontal tangent vector stored in `m_vOrbitVelocity`. It then re-normalizes `m_vOrbitVelocity` and scales all three components by `fOrbitSpeed`. Finally, it records `m_vFocusPoint = vFocusPoint` and `m_fOrbitSpeed = fOrbitSpeed`, snapshots `m_nStateFlags` into `m_nPrevStateFlags`, and sets bit `0x2000` in `m_nStateFlags`.
 * 
 * Compiler codegen notes:
 * A 12-byte `CVector3` with default and 3-float constructors plus inline `operator-` and `operator*(const CVector3&, float)` allocates an exact `0x30`-byte local stack frame for the four temporary `CVector3` sret slots (`GetPosition`, `vDir`, `NormalizeVector`, `CrossProduct`) and reproduces MSVC 7.1's exact x87 stack interleaving (`fld z/y/x; fsub; fstp`) and `or ah, 0x20` flag update across all 78 instructions.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;

    CVector3() {}
    CVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

inline CVector3 operator-(const CVector3& a, const CVector3& b) {
    return CVector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CVector3 operator*(const CVector3& v, float s) {
    return CVector3(v.x * s, v.y * s, v.z * s);
}

extern CVector3 NormalizeVector(const CVector3& v);
extern CVector3 CrossProduct(const CVector3& a, const CVector3& b);

struct CCameraTarget {
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual CVector3 GetPosition();
};

struct COrbitCameraController {
    uint8_t m_pad00[0x38];
    CCameraTarget* m_pTarget;
    uint8_t m_pad3c[0x2c];
    float m_fOrbitSpeed;
    CVector3 m_vFocusPoint;
    CVector3 m_vOrbitVelocity;
    uint8_t m_pad84[0x48];
    uint32_t m_nPrevStateFlags;
    uint32_t m_nStateFlags;

    void BeginOrbit(CVector3 vFocusPoint, float fOrbitSpeed);
};

void COrbitCameraController::BeginOrbit(CVector3 vFocusPoint, float fOrbitSpeed) {
    CVector3 vDir = m_pTarget->GetPosition() - vFocusPoint;
    m_vOrbitVelocity = CrossProduct(NormalizeVector(vDir), CVector3(0.0f, 0.0f, 1.0f));
    m_vOrbitVelocity = NormalizeVector(m_vOrbitVelocity) * fOrbitSpeed;
    m_vFocusPoint = vFocusPoint;
    m_fOrbitSpeed = fOrbitSpeed;
    m_nPrevStateFlags = m_nStateFlags;
    m_nStateFlags |= 0x2000;
}
