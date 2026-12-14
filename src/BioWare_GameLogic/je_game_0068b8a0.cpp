// Function: je_game_0068b8a0
// Address:  0x0068b8a0 (732 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:16:00.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b8a0
/*
 * Notes:
 * CLinearFlightPath::Update (732 bytes) advances an enemy actor along a two-phase linear flight trajectory in the Jade Empire flying-shooter mini-game, updating world position, heading quaternion, and phase transition.
 * 
 * Parameters and struct layout:
 * - `this` (`CLinearFlightPath*` in `ecx`):
 *   - `+0x08`: `m_fSpeed` (`float`), actor linear travel speed.
 *   - `+0x10`: `m_pActor` (`CFlightActor*`), virtual interface with `SetPosition` (`+0x9c`), `SetOrientation` (`+0xa0`), and `GetPosition` (`+0xac`).
 *   - `+0x40`: `m_vDirection` (`CVector3`), normalized movement direction vector.
 *   - `+0xe4`: `m_pConfig` (`CFlightConfig*`), `m_nOrientationMode` at `+0x14` (`1` = fixed 180 deg yaw, `2` = align yaw to `m_vDirection` via `atan`).
 *   - `+0x150`: `m_vTargetPos` (`CVector3`), scrolling waypoint position.
 *   - `+0x15c`: `m_nPhase` (`int`): `0` = approaching target waypoint, `1` = scrolling with background after passing closest approach.
 *   - `+0x164`: `m_fMinDist` (`float`), minimum recorded distance to `m_vTargetPos`.
 * - `fDeltaTime` (`float`, `[esp+0x4]`): frame delta time in seconds.
 * - Global `g_pMiniGame->m_fScrollSpeed` (`+0x434`): world scroll speed along `+Y`.
 * 
 * Algorithm and side effects:
 * 1. In phase `0`:
 *    - Computes initial `fYaw` (`180.0f` if `m_nOrientationMode == 1`, else `0.0f`).
 *    - Adds scroll velocity (`m_fScrollSpeed / m_fSpeed`) to `vMove.y`, scales by `m_fSpeed * fDeltaTime`, and advances `m_pActor->SetPosition(...)`.
 *    - If `m_nOrientationMode == 2`, adjusts `fYaw` using `((m_vDirection.y < 0 ? 180.0f : 0.0f) - atan(x / y) * 57.29578f) + fYaw + 180.0f`.
 *    - Applies orientation via `m_pActor->SetOrientation(QuatFromEuler(fYaw, 0.0f, 0.0f))`.
 *    - Advances `m_vTargetPos.y` by `fDeltaTime * m_fScrollSpeed` and checks `VectorLength(m_vTargetPos - m_pActor->GetPosition())`; transitions `m_nPhase = 1` once distance begins increasing (`fDist > m_fMinDist`), otherwise updates `m_fMinDist`.
 * 2. In phase `1`: scrolls the actor along `(0, 1, 0) * m_fScrollSpeed * fDeltaTime`.
 * 3. Calls `CBaseFlightPath::UpdateBase(fDeltaTime)`.
 * 
 * Compiler codegen details:
 * - Defining a non-trivial default constructor on `CQuaternion` matches MSVC 7.1's exact non-POD by-value argument copy (`mov edi, [eax]; mov ecx, esp; ... mov ecx, [esi+0x10]`) and full 215-instruction register allocation.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector3 operator*(float f) const {
        return CVector3(x * f, y * f, z * f);
    }
};

struct CQuaternion {
    float w, x, y, z;
    CQuaternion() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
};

struct CFlightConfig {
    unsigned char m_pad00[0x14];
    int m_nOrientationMode;
};

struct CFlightActor {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7C();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8C();
    virtual void Pad90(); virtual void Pad94(); virtual void Pad98();
    virtual CVector3 SetPosition(CVector3 vPos);         // +0x9c
    virtual CQuaternion SetOrientation(CQuaternion qOri);// +0xa0
    virtual void PadA4(); virtual void PadA8();
    virtual CVector3 GetPosition();                      // +0xac
};

struct CMiniGameState {
    unsigned char m_pad00[0x434];
    float m_fScrollSpeed;
};

extern CMiniGameState* g_pMiniGame;

extern "C" {
    CQuaternion __cdecl QuatFromEuler(float fYaw, float fPitch, float fRoll);
    float __cdecl VectorLength(const CVector3& v);
}

struct CBaseFlightPath {
    void UpdateBase(float fDeltaTime);
};

struct CLinearFlightPath : public CBaseFlightPath {
    unsigned char m_pad00[0x8];
    float m_fSpeed;                 // +0x08
    unsigned char m_pad0c[0x4];
    CFlightActor* m_pActor;         // +0x10
    unsigned char m_pad14[0x2c];
    CVector3 m_vDirection;          // +0x40
    unsigned char m_pad4c[0x98];
    CFlightConfig* m_pConfig;       // +0xe4
    unsigned char m_padE8[0x68];
    CVector3 m_vTargetPos;          // +0x150
    int m_nPhase;                   // +0x15c
    unsigned char m_pad160[0x4];
    float m_fMinDist;               // +0x164

    void Update(float fDeltaTime);
};

void CLinearFlightPath::Update(float fDeltaTime) {
    if (m_nPhase == 0) {
        float fYaw = (m_pConfig->m_nOrientationMode == 1) ? 180.0f : 0.0f;

        CVector3 vMove = m_vDirection;
        vMove.y += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
        m_pActor->SetPosition(vMove * m_fSpeed * fDeltaTime + m_pActor->GetPosition());

        if (m_pConfig->m_nOrientationMode == 2) {
            float fOffset = (m_vDirection.y < 0.0f) ? 180.0f : 0.0f;
            fYaw = (fOffset - (float)atan(m_vDirection.x / m_vDirection.y) * 57.29578f) + fYaw + 180.0f;
        }

        m_pActor->SetOrientation(QuatFromEuler(fYaw, 0.0f, 0.0f));

        m_vTargetPos.y += fDeltaTime * g_pMiniGame->m_fScrollSpeed;
        float fDist = VectorLength(m_vTargetPos - m_pActor->GetPosition());
        if (fDist > m_fMinDist) {
            m_nPhase = 1;
        } else {
            m_fMinDist = fDist;
        }
    } else if (m_nPhase == 1) {
        m_pActor->SetPosition(CVector3(0.0f, 1.0f, 0.0f) * g_pMiniGame->m_fScrollSpeed * fDeltaTime + m_pActor->GetPosition());
    }

    UpdateBase(fDeltaTime);
}
