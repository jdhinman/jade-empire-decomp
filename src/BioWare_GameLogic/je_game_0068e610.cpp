// Function: je_game_0068e610
// Address:  0x0068e610 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:50:42.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e610
/*
 * Notes:
 * `CMinigameWorld::UpdateEntities` (VA `0x0068e610`, 496 bytes, `BioWare_GameLogic.cpp`) ticks all active entity pools in the shooting-minigame scene graph, splitting gameplay-pausable pools from always-updating ambient/HUD pools.
 * 
 * ### Parameters & Entity Base Layout
 * - ABI: `__thiscall` (`this` in `ebx`, 2 stack args `float fDeltaTime`, `bool bUpdateAll`, callee cleanup `ret 0x8`).
 * - Every pooled entity inherits from `CMinigameEntity`:
 *   - `+0x00`: vtable pointer; virtual slot `+0x24` is `Update(float fDeltaTime)`.
 *   - `+0x04`: `int m_nState` — entities are ticked when `m_nState` is `1`, `2`, or `4`.
 *   - `+0x50`: `int m_nPauseFlag` — primary entities with `m_nPauseFlag == 1` are skipped during iteration.
 *   - Non-virtual `IsAlwaysActive()` (`0x685cf0`) exempts specific primary entities from `bUpdateAll == false` pauses.
 * 
 * ### Pooled Arrays & Offsets on `CMinigameWorld`
 * 1. **When `bUpdateAll` is true:**
 *    - `m_aProjectiles[70]` at `+0x02A34` (stride `0xF4`) and `m_aEnemies[70]` at `+0x06CF0` (stride `0x118`), ticked together in a single 70-iteration loop.
 *    - `m_aBosses[10]` at `+0x11AC8` (stride `0x138`).
 *    - `m_aPowerups[50]` at `+0x126FC` (stride `0xF4`).
 * 2. **Always updated (regardless of `bUpdateAll`):**
 *    - `m_aEffects[30]` at `+0x16CDC` (stride `0xF4`).
 *    - `m_aObstacles[20]` at `+0x156A8` (stride `0x11C`).
 *    - Primary entity iterator initialized inline at `+0x20984` (`m_pIterStart = this`, `m_nIterIndex = 0`, `m_pIterCurrent = this`, `m_nIterLimit = 30`) and stepped via `GetNextEntity()` (`0x68e4f0`). Active entries tick if `(IsAlwaysActive() || bUpdateAll) && m_nPauseFlag != 1`.
 *    - `m_aHudElements[10]` at `+0x19AFC` (stride `0xDC`).
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: testing `pool[i].m_nState` three times per element without a local cache causes strength reduction to base each loop's induction pointer at `+0x04` (`&pool[0].m_nState`), using `[esi]` for state checks and `[esi-0x04]` for vtable/`this` dispatch, while `/G7` emits `sub reg, 1` loop counters.
 */

class CMinigameEntity {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Update(float fDeltaTime); // +0x24

    bool IsAlwaysActive();

    int m_nState;                 // +0x04
    unsigned char m_pad08[0x48];
    int m_nPauseFlag;             // +0x50
};

class CProjectileEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0xF4 - 0x54];
};

class CEnemyEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0x118 - 0x54];
};

class CBossEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0x138 - 0x54];
};

class CPowerupEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0xF4 - 0x54];
};

class CObstacleEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0x11C - 0x54];
};

class CEffectEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0xF4 - 0x54];
};

class CHudEntity : public CMinigameEntity {
public:
    unsigned char m_pad54[0xDC - 0x54];
};

class CMinigameWorld {
public:
    void UpdateEntities(float fDeltaTime, bool bUpdateAll);
    CMinigameEntity* GetNextEntity();

    CMinigameEntity* BeginEntityIteration() {
        m_pIterStart = &m_aPrimaryEntities[0];
        m_nIterIndex = 0;
        m_nIterLimit = 30;
        m_pIterCurrent = &m_aPrimaryEntities[0];
        return m_pIterCurrent;
    }

    CMinigameEntity m_aPrimaryEntities[1];    // +0x00000
    unsigned char m_pad0054[0x2A34 - 0x54];
    CProjectileEntity m_aProjectiles[70];     // +0x02A34 (stride 0xF4, ends 0x6CEC)
    unsigned char m_pad6CEC[0x04];
    CEnemyEntity m_aEnemies[70];              // +0x06CF0 (stride 0x118, ends 0xB980)
    unsigned char m_padB980[0x11AC8 - 0xB980];
    CBossEntity m_aBosses[10];                // +0x11AC8 (stride 0x138, ends 0x126F8)
    unsigned char m_pad126F8[0x04];
    CPowerupEntity m_aPowerups[50];           // +0x126FC (stride 0xF4, ends 0x156A4)
    unsigned char m_pad156A4[0x04];
    CObstacleEntity m_aObstacles[20];         // +0x156A8 (stride 0x11C, ends 0x16CD8)
    unsigned char m_pad16CD8[0x04];
    CEffectEntity m_aEffects[30];             // +0x16CDC (stride 0xF4, ends 0x18974)
    unsigned char m_pad18974[0x19AFC - 0x18974];
    CHudEntity m_aHudElements[10];            // +0x19AFC (stride 0xDC, ends 0x1A394)
    unsigned char m_pad1A394[0x20984 - 0x1A394];
    CMinigameEntity* m_pIterStart;            // +0x20984
    int m_nIterIndex;                         // +0x20988
    CMinigameEntity* m_pIterCurrent;          // +0x2098C
    int m_nIterLimit;                         // +0x20990
};

void CMinigameWorld::UpdateEntities(float fDeltaTime, bool bUpdateAll) {
    if (bUpdateAll) {
        for (int i = 0; i < 70; ++i) {
            if (m_aProjectiles[i].m_nState == 1 || m_aProjectiles[i].m_nState == 2 || m_aProjectiles[i].m_nState == 4) {
                m_aProjectiles[i].Update(fDeltaTime);
            }
            if (m_aEnemies[i].m_nState == 1 || m_aEnemies[i].m_nState == 2 || m_aEnemies[i].m_nState == 4) {
                m_aEnemies[i].Update(fDeltaTime);
            }
        }
        for (int i = 0; i < 10; ++i) {
            if (m_aBosses[i].m_nState == 1 || m_aBosses[i].m_nState == 2 || m_aBosses[i].m_nState == 4) {
                m_aBosses[i].Update(fDeltaTime);
            }
        }
        for (int i = 0; i < 50; ++i) {
            if (m_aPowerups[i].m_nState == 1 || m_aPowerups[i].m_nState == 2 || m_aPowerups[i].m_nState == 4) {
                m_aPowerups[i].Update(fDeltaTime);
            }
        }
    }

    for (int i = 0; i < 30; ++i) {
        if (m_aEffects[i].m_nState == 1 || m_aEffects[i].m_nState == 2 || m_aEffects[i].m_nState == 4) {
            m_aEffects[i].Update(fDeltaTime);
        }
    }

    for (int i = 0; i < 20; ++i) {
        if (m_aObstacles[i].m_nState == 1 || m_aObstacles[i].m_nState == 2 || m_aObstacles[i].m_nState == 4) {
            m_aObstacles[i].Update(fDeltaTime);
        }
    }

    CMinigameEntity* pEntity = BeginEntityIteration();
    if (pEntity != 0) {
        do {
            if (pEntity->m_nState == 1 || pEntity->m_nState == 2 || pEntity->m_nState == 4) {
                if ((pEntity->IsAlwaysActive() || bUpdateAll) && pEntity->m_nPauseFlag != 1) {
                    pEntity->Update(fDeltaTime);
                }
            }
            pEntity = GetNextEntity();
        } while (pEntity != 0);
    }

    for (int i = 0; i < 10; ++i) {
        if (m_aHudElements[i].m_nState == 1 || m_aHudElements[i].m_nState == 2 || m_aHudElements[i].m_nState == 4) {
            m_aHudElements[i].Update(fDeltaTime);
        }
    }
}
