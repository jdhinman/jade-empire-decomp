// Function: je_game_0050c210
// Address:  0x0050c210 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:49:14.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050c210
/*
 * Notes:
 * Effect application handler `CSWEffectHandler::OnEffectApplied(CGameObject* pObject, CSWGameEffect* pEffect, int bLoadingGame)` in `BioWare_GameLogic.cpp`.
 * 
 * Role and Subsystem:
 * Part of the BioWare Aurora Engine effect-handler table (`CSWEffectHandler`), invoked when a timed visual or gameplay effect is applied to a game object. Validates that the target object is a valid game entity and that the effect instance is non-null, then configures its duration, tick interval, and blend range.
 * 
 * Parameters and Key Struct Layouts:
 * - `pObject` (`CGameObject*`, `[esp+0x4]`): target object; dynamically checked via virtual `AsGameEntity()` at vtable offset `+0x18`.
 * - `pEffect` (`CSWGameEffect*`, `[esp+0x8]`): effect instance being configured.
 *   - `+0x0C`: `float m_fDuration` (set to `10.0f` / `0x41200000`)
 *   - `+0xC8`: `float m_fTickInterval` (set to `0.033f` / `0x3D072B02`, ~30 Hz)
 * - `bLoadingGame` (`int`, `[esp+0xC]`): standard effect-handler callback flag (unused in this handler).
 * - Globals: `g_nEffectResultFailed` (status code `1`) and `g_nEffectResultSuccess` (status code `0`).
 * 
 * Algorithm and Edge Cases:
 * 1. Loads the default failure status code `nResult = g_nEffectResultFailed` into `esi`.
 * 2. Verifies `pObject != NULL`, `pObject->AsGameEntity() != NULL`, and `pEffect != NULL`. If any check fails, jumps to the failure epilogue returning `nResult`.
 * 3. Sets `pEffect->m_fDuration = 10.0f` and `pEffect->m_fTickInterval = 0.033f`, calls `pEffect->SetBlendRange(0.0f, 1.0f)`, and returns `g_nEffectResultSuccess`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2`) hoists `g_nEffectResultFailed` into `esi` prior to the first null branch, materializes the float constants `1.0f`, `0.0f`, `10.0f`, and `0.033f` as immediate 32-bit IEEE-754 integer pushes/stores (`push 0x3f800000`, `push 0x0`, `mov DWORD PTR [ecx+0xc], 0x41200000`, `mov DWORD PTR [ecx+0xc8], 0x3d072b02`), and interleaves the argument pushes with the member stores before calling `SetBlendRange`.
 */

extern int g_nEffectResultSuccess;
extern int g_nEffectResultFailed;

class CSWObject;

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void ResetUpdateTimes(uint32_t nTime, uint32_t nSubTime);
    virtual void SetId(uint32_t nId);
    virtual void* AsNWCObject();
    virtual void* AsNWSObject();
    virtual void* AsNWCArea();
    virtual CSWObject* AsGameEntity();
};

class CSWGameEffect {
public:
    uint8_t m_pad00[0x0c];
    float m_fDuration;
    uint8_t m_pad10[0xb8];
    float m_fTickInterval;

    void SetBlendRange(float fStart, float fEnd);
};

class CSWEffectHandler {
public:
    int OnEffectApplied(CGameObject* pObject, CSWGameEffect* pEffect, int bLoadingGame);
};

int CSWEffectHandler::OnEffectApplied(CGameObject* pObject, CSWGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectResultFailed;
    if (pObject != 0 && pObject->AsGameEntity() != 0 && pEffect != 0) {
        pEffect->m_fDuration = 10.0f;
        pEffect->m_fTickInterval = 0.033f;
        pEffect->SetBlendRange(0.0f, 1.0f);
        return g_nEffectResultSuccess;
    }
    return nResult;
}
