// Function: je_game_0068bf20
// Address:  0x0068bf20 (258 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:45:12.076Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068bf20
/*
 * Notes:
 * CMinigameSpinnerEntity::Update advances per-frame charge accumulation and optional Z-axis visual rotation for a Jade Empire shooter minigame entity before forwarding to the base entity update.
 * 
 * Parameters and struct layout:
 * - `this` (`CMinigameSpinnerEntity*`, derived from `CMinigameEntityBase` of size `0x154`):
 *   - `+0x010` (`CVisualNode* m_pVisualNode`, inherited): scene node providing `virtual CQuaternion SetOrientation(CQuaternion)` at vtable `+0xa0`.
 *   - `+0x154` (`float m_fSpinSpeed`): angular velocity in degrees per second.
 *   - `+0x158` (`float m_fSpinAngle`): accumulated Z-axis rotation angle in degrees, wrapped into `[0, 360)`.
 *   - `+0x15c` (`float m_fChargeLevel`): accumulated scalar meter/timer capped at `40.0f` (`0x42200000`).
 *   - `+0x160` (`bool m_bSpinning`): enables continuous Z-axis rotation when nonzero.
 * - `fDeltaTime` (`float`, `[esp+0x4]`): elapsed frame time in seconds.
 * 
 * Algorithm and side effects:
 * Increments `m_fChargeLevel` by `fDeltaTime * 10.0f` and clamps it to `40.0f` if it exceeds `40.0f`. When `m_bSpinning` is true, advances `m_fSpinAngle` by `fDeltaTime * m_fSpinSpeed`, wraps it by subtracting `360.0f` if `m_fSpinAngle >= 360.0f`, constructs a Z-axis rotation quaternion `CQuaternion(CVector3(0.0f, 0.0f, 1.0f), m_fSpinAngle * 0.017453292f)` (`0x5c3010`), and applies it via `m_pVisualNode->SetOrientation(qRot)`. Concludes by calling `CMinigameEntityBase::Update(fDeltaTime)` (`0x68a2e0`).
 * 
 * Compiler codegen notes:
 * Defining `CVector3` with a 3-float constructor and `CQuaternion` with `(CVector3, float)` constructor allocates the exact `0x20`-byte local frame (`qRot` + `SetOrientation` sret temporary) and emits the identical x87 `fcomp 40.0f; test ah, 0x41; jne` clamp and `fcom 360.0f; fst; test ah, 0x1; jne` wrap with `fstp st(0)` on the non-wrapping branch across all 66 instructions.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;

    CVector3() {}
    CVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

struct CQuaternion {
    float x, y, z, w;

    CQuaternion(CVector3 vAxis, float fAngleRadians);
};

struct CVisualNode {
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
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual void Method7c();
    virtual void Method80();
    virtual void Method84();
    virtual void Method88();
    virtual void Method8c();
    virtual void Method90();
    virtual void Method94();
    virtual void Method98();
    virtual void Method9c();
    virtual CQuaternion SetOrientation(CQuaternion qOrient);
};

struct CMinigameEntityBase {
    uint8_t m_pad00[0x10];
    CVisualNode* m_pVisualNode;
    uint8_t m_pad14[0x140];

    void Update(float fDeltaTime);
};

struct CMinigameSpinnerEntity : public CMinigameEntityBase {
    float m_fSpinSpeed;
    float m_fSpinAngle;
    float m_fChargeLevel;
    bool  m_bSpinning;

    void Update(float fDeltaTime);
};

void CMinigameSpinnerEntity::Update(float fDeltaTime) {
    m_fChargeLevel += fDeltaTime * 10.0f;
    if (m_fChargeLevel > 40.0f) {
        m_fChargeLevel = 40.0f;
    }
    if (m_bSpinning) {
        m_fSpinAngle += fDeltaTime * m_fSpinSpeed;
        if (m_fSpinAngle >= 360.0f) {
            m_fSpinAngle -= 360.0f;
        }
        CQuaternion qRot(CVector3(0.0f, 0.0f, 1.0f), m_fSpinAngle * 0.017453292f);
        m_pVisualNode->SetOrientation(qRot);
    }
    CMinigameEntityBase::Update(fDeltaTime);
}
