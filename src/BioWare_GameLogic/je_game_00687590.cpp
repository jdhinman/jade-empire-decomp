// Function: je_game_00687590
// Address:  0x00687590 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:34:01.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687590
/*
 * Notes:
 * Initializes a projectile/spawned game entity from a configuration descriptor and target world position, delegating to base entity initialization before populating flight parameters and origin coordinates.
 * 
 * Subsystem & Role:
 * Part of the gameplay entity/projectile subsystem (`CGameProjectileEntity::InitializeProjectile`). Copies primary and secondary type IDs from the spawn config, runs base entity initialization, and captures initial range, target position, and camera/world origin coordinates.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGameProjectileEntity*` containing:
 *   - `+0xf4`: `int m_nFlightState` (set to `0`)
 *   - `+0xfc`: `float m_fElapsedFlight` (set to `0.0f`)
 *   - `+0x100`: `float m_fMaxRange` (set to `100.0f` = `0x42c80000`)
 *   - `+0x104`: `float m_fCurrentPitch` (set to `0.0f`)
 *   - `+0x108..+0x110`: `SGameVec3 m_vTargetPosition` (copied from `*pTargetPos`)
 *   - `+0x114..+0x11c`: `SGameVec3 m_vOriginPosition` (copied from `g_pGameWorldContext->m_pCameraProvider->GetWorldPosition()`)
 *   - `+0x130`: `int m_nSecondaryType` (from `pConfig+0x10`)
 *   - `+0x134`: `int m_nPrimaryType` (from `pConfig+0x0c`)
 * - Global `g_pGameWorldContext` (`0x8885d4`) -> `m_pCameraProvider` (`+0x3fc`), virtual `+0x28` `GetWorldPosition()` returning 12-byte `SGameVec3` by value.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `pConfig->m_nPrimaryType` and `pConfig->m_nSecondaryType` into `this`.
 * 2. Calls `InitBaseEntity(pConfig, pTargetPos, nArg3, nArg4)` (`0x686720`). If it returns `0`, returns `0`.
 * 3. Initializes `m_fElapsedFlight = 0.0f`, `m_fMaxRange = 100.0f`, `m_fCurrentPitch = 0.0f`, copies `*pTargetPos` to `m_vTargetPosition`, fetches `m_vOriginPosition` via `GetWorldPosition()`, sets `m_nFlightState = 0`, and returns `1`.
 * 
 * Edge Cases & Invariants:
 * - Even if `InitBaseEntity` fails, `m_nPrimaryType` and `m_nSecondaryType` have already been updated.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 12-byte stack slot (`sub esp, 0xc`) for the sret return buffer of `GetWorldPosition()` and places the `return 0` epilogue at the function tail after `je`.
 */

struct SGameVec3 {
    float x;
    float y;
    float z;
};

struct SSpawnInitConfig {
    unsigned char m_pad00[0xc];
    int m_nPrimaryType;
    int m_nSecondaryType;
};

struct ICameraPositionProvider {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0;
    virtual SGameVec3 GetWorldPosition() = 0;
};

struct CGameWorldContext {
    unsigned char m_pad00[0x3fc];
    ICameraPositionProvider* m_pCameraProvider;
};

extern CGameWorldContext* g_pGameWorldContext;

class CGameBaseEntity {
public:
    int InitBaseEntity(SSpawnInitConfig* pConfig, SGameVec3* pTargetPos, int nArg3, int nArg4);
};

class CGameProjectileEntity : public CGameBaseEntity {
public:
    unsigned char m_pad00[0xf4];
    int m_nFlightState;
    unsigned char m_padF8[0x4];
    float m_fElapsedFlight;
    float m_fMaxRange;
    float m_fCurrentPitch;
    SGameVec3 m_vTargetPosition;
    SGameVec3 m_vOriginPosition;
    unsigned char m_pad120[0x10];
    int m_nSecondaryType;
    int m_nPrimaryType;

    int InitializeProjectile(SSpawnInitConfig* pConfig, SGameVec3* pTargetPos, int nArg3, int nArg4);
};

int CGameProjectileEntity::InitializeProjectile(SSpawnInitConfig* pConfig, SGameVec3* pTargetPos, int nArg3, int nArg4) {
    m_nPrimaryType = pConfig->m_nPrimaryType;
    m_nSecondaryType = pConfig->m_nSecondaryType;
    if (InitBaseEntity(pConfig, pTargetPos, nArg3, nArg4)) {
        m_fElapsedFlight = 0.0f;
        m_fMaxRange = 100.0f;
        m_fCurrentPitch = 0.0f;
        m_vTargetPosition = *pTargetPos;
        m_vOriginPosition = g_pGameWorldContext->m_pCameraProvider->GetWorldPosition();
        m_nFlightState = 0;
        return 1;
    }
    return 0;
}
