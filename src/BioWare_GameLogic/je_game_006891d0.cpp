// Function: je_game_006891d0
// Address:  0x006891d0 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:53:00.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006891d0
/*
 * Notes:
 * CShooterPlayer::HandleDeath executes the player death transition sequence for the aerial shooter minigame (Flyer / Dragonfly sequence), halting active sounds, playing the destruction audio, resetting ship state and position, updating animations, and decrementing the remaining life count on the shooter HUD.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CShooterPlayer*`, `ecx`):
 *   - `+0x04`: `int32_t m_nState` (set to `1` for dead/respawning state).
 *   - `+0x0c`: `void* m_pLevelData` (passed with waypoint index `11` to `GetShooterSpawnPoint`).
 *   - `+0x10`: `CShooterActor* m_pActor` (virtual methods `PlayAnimation` at `vtable+0x18`, `SetRenderFlags` at `+0x8c`, `SetPosition` at `+0x9c`, `GetPosition` at `+0xac`, `SetEffectParam` at `+0x148`).
 *   - `+0x138..+0x140`: `float m_fVelX, m_fVelY, m_fVelZ` (zeroed on death).
 *   - `+0x1a0`: `uint32_t m_nEffectParam` (passed to `SetEffectParam(..., 1)`).
 *   - `+0x1a8`: death sound resource reference passed to `CSoundManager::PlaySoundAt`.
 *   - `+0x1c0` (`m_DeathSound`) and `+0x21c` (`m_EngineSound`): `CSoundHandle` instances stopped via `Stop(1)`.
 *   - `+0x294`: `int32_t m_nLives` (decremented and pushed to `CShooterHud::SetLives`).
 *   - `vtable+0x40`: `OnPlayerDestroyed()` hook invoked before decrementing lives.
 * - Globals: `g_pSoundManager` (`0x76c92c`), `g_nShooterLayerMask` (`0x76c908`), and `g_pAppManager->m_pGameState->m_pShooterHud` (`0x76c924 -> +0xb4 -> +0x84`).
 * 
 * Algorithm and codegen notes:
 * - Queries the respawn vector via sret `cdecl` call `GetShooterSpawnPoint(11, m_pLevelData)`, caching `x`/`y` in `ebx`/`ebp` and spilling `z` in the 24-byte (`0x18`) local stack frame alongside the `GetPosition`/`SetPosition` sret temporaries.
 * - Caching `CShooterHud* pHud` in `ebx` prior to `m_pActor->PlayAnimation("pause", 1.0f, 0.0f, 0.0f, -1.0f, 0)` reproduces the exact register allocation and zero-constant reuse in `edi` across both velocity clearing and float `0.0f` argument pushes.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;
};

struct CSoundHandle {
    uint8_t m_pad00[0x18];
    void Stop(int32_t bImmediate);
};

class CSoundManager {
public:
    void PlaySoundAt(CSoundHandle* pHandle, void* pResRef, CVector vPos, int32_t nParam);
};

class CShooterActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {}
    virtual void PlayAnimation(const char* szAnim, float fSpeed, float fStart, float fBlend, float fLoop, int32_t bForce) {}
    virtual void V07() {} virtual void V08() {} virtual void V09() {} virtual void V0A() {}
    virtual void V0B() {} virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void V0F() {} virtual void V10() {} virtual void V11() {} virtual void V12() {}
    virtual void V13() {} virtual void V14() {} virtual void V15() {} virtual void V16() {}
    virtual void V17() {} virtual void V18() {} virtual void V19() {} virtual void V1A() {}
    virtual void V1B() {} virtual void V1C() {} virtual void V1D() {} virtual void V1E() {}
    virtual void V1F() {} virtual void V20() {} virtual void V21() {} virtual void V22() {}
    virtual void SetRenderFlags(uint32_t nGlobalMask, int32_t nMode) {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {}
    virtual CVector SetPosition(CVector vPos) { return vPos; }
    virtual void V28() {} virtual void V29() {} virtual void V2A() {}
    virtual CVector GetPosition() { CVector v; v.x = 0; v.y = 0; v.z = 0; return v; }
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual void V38() {} virtual void V39() {} virtual void V3A() {} virtual void V3B() {}
    virtual void V3C() {} virtual void V3D() {} virtual void V3E() {} virtual void V3F() {}
    virtual void V40() {} virtual void V41() {} virtual void V42() {} virtual void V43() {}
    virtual void V44() {} virtual void V45() {} virtual void V46() {} virtual void V47() {}
    virtual void V48() {} virtual void V49() {} virtual void V4A() {} virtual void V4B() {}
    virtual void V4C() {} virtual void V4D() {} virtual void V4E() {} virtual void V4F() {}
    virtual void V50() {} virtual void V51() {}
    virtual void SetEffectParam(uint32_t nParam, int32_t bEnable) {}
};

class CShooterHud {
public:
    void SetLives(int32_t nLives);
};

class CGameState {
public:
    uint8_t m_pad00[0x84];
    CShooterHud* m_pShooterHud;
};

class CAppManager {
public:
    uint8_t m_pad00[0xb4];
    CGameState* m_pGameState;
};

extern CSoundManager* g_pSoundManager;
extern uint32_t g_nShooterLayerMask;
extern CAppManager* g_pAppManager;
extern "C" CVector GetShooterSpawnPoint(int32_t nIndex, void* pLevelData);

class CShooterPlayer {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void OnPlayerDestroyed() {}

    int32_t m_nState;
    uint32_t m_nField08;
    void* m_pLevelData;
    CShooterActor* m_pActor;
    uint8_t m_pad14[0x124];
    float m_fVelX;
    float m_fVelY;
    float m_fVelZ;
    uint8_t m_pad144[0x5c];
    uint32_t m_nEffectParam;
    uint32_t m_nField1A4;
    uint8_t m_aDeathSoundResRef[0x18];
    CSoundHandle m_DeathSound;
    uint8_t m_pad1D8[0x44];
    CSoundHandle m_EngineSound;
    uint8_t m_pad234[0x60];
    int32_t m_nLives;

    void HandleDeath();
};

void CShooterPlayer::HandleDeath() {
    CVector vSpawnPos = GetShooterSpawnPoint(11, m_pLevelData);

    m_EngineSound.Stop(1);
    m_DeathSound.Stop(1);

    g_pSoundManager->PlaySoundAt(&m_DeathSound, m_aDeathSoundResRef, m_pActor->GetPosition(), -1);

    m_nState = 1;
    m_fVelX = 0.0f;
    m_fVelY = 0.0f;
    m_fVelZ = 0.0f;
    m_pActor->SetPosition(vSpawnPos);

    m_pActor->SetRenderFlags(g_nShooterLayerMask, 3);
    m_pActor->SetEffectParam(m_nEffectParam, 1);

    CShooterHud* pHud = g_pAppManager->m_pGameState->m_pShooterHud;
    m_pActor->PlayAnimation("pause", 1.0f, 0.0f, 0.0f, -1.0f, 0);

    OnPlayerDestroyed();

    m_nLives--;
    pHud->SetLives(m_nLives);
}
