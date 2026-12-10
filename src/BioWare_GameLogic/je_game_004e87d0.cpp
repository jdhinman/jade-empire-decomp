// Function: je_game_004e87d0
// Address:  0x004e87d0 (421 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:53:47.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e87d0
/*
 * Notes:
 * Subsystem: Creature Combat-Style Idle Visual Effect & Animation Controller (`CGameCreature::UpdateIdleEffect`, BioWare_GameLogic.cpp).
 * Role: Updates the ambient martial-arts style idle visual effect and idle flourish animation on a creature (e.g. harmonic/magic style aura after 15 seconds of standing idle), suppressing effects during cutscenes or when explicitly disabled.
 * 
 * Parameters & Key Struct Offsets (`CGameCreature*` in `ecx`):
 * - `+0x08`: `CObjectId m_nObjectId` (4-byte entity identifier with self-check copy constructor passed by value to VFX helpers).
 * - `+0x4e8`: `int m_nStyleId` (active combat style ID queried by `GetIdleEffectId` `0x4e8570` and `GetIdleAnimId` `0x4e8740`).
 * - `+0x588`: `int m_bSuppressIdleEffect` (non-zero suppresses and removes the idle effect).
 * - `+0x124c`: `int m_nCurrentEffectId` (currently tracked style idle VFX ID).
 * - `+0x1250`: `int m_nCurrentAnimId` (active idle animation ID; reset to idle state `8` when interrupted).
 * - `nAnimState` (`int`, `[esp+0x4]`): current creature animation state (`8` = standing idle).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x20` = `float m_fDeltaTime`, `+0xa0` = `CWorldManager*` (`+0x1ec` = `unsigned int m_nCutsceneDepth`).
 * 
 * Algorithm & Codegen Details:
 * If a cutscene is active (`m_nCutsceneDepth > 0`) or `m_bSuppressIdleEffect != 0`, removes `m_nCurrentEffectId` via `RemoveVisualEffect` (`0x5039c0`) and returns. Otherwise resolves `nEffectId = GetIdleEffectId(m_nStyleId)` (`0x4e8570`), initializes a function-local `static float s_fIdleTimer = fIdleDelay` (`15.0f`, C++98 guarded init at `0x76c9b4`/`0x76c9b0`), and exits if `nEffectId <= 0`. Queries `HasVisualEffect` (`0x502e30`); if the style changed while an older effect is active, removes the old effect. While standing idle (`nAnimState == 8`) without an active effect, counts `s_fIdleTimer` down by `m_fDeltaTime`; at `<= 0.0f`, clamps to `0.0f`, applies the VFX (`0x504c20`), and triggers the style idle animation (`0x4b72a0`) if `GetIdleAnimId` returns `>= 0`. When leaving idle (`nAnimState != m_nCurrentAnimId`), resets `s_fIdleTimer` to `15.0f`, strips any active effect, and restores `m_nCurrentAnimId = 8`. Modders adjusting idle aura timing can patch the `15.0f` (`0x41700000`) timer constant.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CWorldManager {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nCutsceneDepth;    // +0x1ec
};

class CGameEngine {
public:
    unsigned char m_pad00[0x20];
    float m_fDeltaTime;               // +0x20
    unsigned char m_pad24[0x7c];
    CWorldManager* m_pWorld;          // +0xa0

    __forceinline float GetDeltaTime() const { return m_fDeltaTime; }
    __forceinline CWorldManager* GetWorld() const { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

extern "C" int HasVisualEffect(CObjectId nObjId, int nEffectId, int bFlag);
extern "C" void RemoveVisualEffect(CObjectId nObjId, int nEffectId, int bImmediate);
extern "C" void ApplyVisualEffect(int nEffectId, CObjectId nObjId, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7);

class CGameCreature {
public:
    unsigned char m_pad00[0x8];
    CObjectId m_nObjectId;            // +0x08
    unsigned char m_pad0c[0x4dc];
    int m_nStyleId;                   // +0x4e8
    unsigned char m_pad4ec[0x9c];
    int m_bSuppressIdleEffect;        // +0x588
    unsigned char m_pad58c[0xcc0];
    int m_nCurrentEffectId;           // +0x124c
    int m_nCurrentAnimId;             // +0x1250

    __forceinline int GetStyleId() const { return m_nStyleId; }
    __forceinline int GetCurrentEffectId() const { return m_nCurrentEffectId; }
    static int __stdcall GetIdleEffectId(int nStyleId);
    int GetIdleAnimId(int nStyleId);
    void PlayAnimation(int nAnimId, float fSpeed, int nFlag1, int nFlag2, int nFlag3);
    void UpdateIdleEffect(int nAnimState);
};

void CGameCreature::UpdateIdleEffect(int nAnimState) {
    if (g_pGameEngine->GetWorld()->m_nCutsceneDepth > 0 || m_bSuppressIdleEffect != 0) {
        RemoveVisualEffect(m_nObjectId, GetCurrentEffectId(), 0);
        return;
    }

    int nEffectId = GetIdleEffectId(GetStyleId());
    const float fIdleDelay = 15.0f;
    static float s_fIdleTimer = fIdleDelay;
    if (nEffectId <= 0) {
        return;
    }

    int bHasEffect = HasVisualEffect(m_nObjectId, GetCurrentEffectId(), 1) != 0;
    if (nEffectId != m_nCurrentEffectId && bHasEffect) {
        RemoveVisualEffect(m_nObjectId, m_nCurrentEffectId, 0);
        bHasEffect = 0;
    }

    m_nCurrentEffectId = nEffectId;
    if (nAnimState == 8 && !bHasEffect) {
        s_fIdleTimer -= g_pGameEngine->GetDeltaTime();
        if (s_fIdleTimer <= 0.0f) {
            s_fIdleTimer = 0.0f;
            ApplyVisualEffect(nEffectId, m_nObjectId, 1, -2, 1, 0, 1);
            int nAnim = GetIdleAnimId(GetStyleId());
            if (nAnim >= 0) {
                m_nCurrentAnimId = nAnim;
                PlayAnimation(nAnim, 1.0f, 0, 0, 0);
            }
        }
    } else if (nAnimState != m_nCurrentAnimId) {
        s_fIdleTimer = fIdleDelay;
        if (bHasEffect) {
            RemoveVisualEffect(m_nObjectId, nEffectId, 0);
        }
        m_nCurrentAnimId = 8;
    }
}
