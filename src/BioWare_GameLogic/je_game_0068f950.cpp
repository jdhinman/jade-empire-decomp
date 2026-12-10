// Function: je_game_0068f950
// Address:  0x0068f950 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:34:57.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068f950
/*
 * Notes:
 * CShootMiniGame::SpawnBossWithSpirits (0x0068F950) spawns a shooting mini-game boss entity together with its five orbiting spirit-ball satellites inside the shooter mini-game manager (CShootMiniGame).
 * 
 * Parameters (thiscall):
 * - this (ECX): CShootMiniGame* manager instance.
 * - pArg0 ([esp+4]): boss definition/configuration pointer forwarded to InitBoss.
 * - pPos ([esp+8]): const Vector3* initial world-space spawn position for both the boss and its spirit balls.
 * - pArg2, pArg3, pArg4: additional boss spawn parameters forwarded directly to CMiniGameBossSlot::InitBoss along with a constant scale of 1.0f.
 * 
 * Key Structure Offsets:
 * - CShootMiniGame + 0xE9D4: CMiniGameBossSlot m_aBossSlots[1] (stride 0x1A4 bytes).
 * - CShootMiniGame + 0xEB78: int32_t m_nBossSlotCount (active boss slot count).
 * - CShootMiniGame + 0xEB7C: CMiniGameSpiritBall m_aSpiritBalls[5] (stride 0x164 bytes).
 * - CMiniGameBossSlot + 0x168: CMiniGameSpiritBall* m_apSpiritBalls[5] back-pointers to the 5 spawned spirit balls.
 * - CMiniGameSpiritBall + 0x150: CMiniGameBossSlot* m_pOwnerBoss pointer linking each spirit ball back to its owning boss slot.
 * 
 * Algorithm & Side Effects:
 * 1. Calls AllocateSlot(m_aBossSlots, 1, &m_aBossSlots[m_nBossSlotCount], &m_nBossSlotCount) to reserve a boss slot. If allocation returns -1, the function returns nullptr without spawning any spirit balls.
 * 2. Initializes the allocated boss via m_aBossSlots[nSlot].InitBoss(pArg0, pPos, pArg2, pArg3, 1.0f, pArg4) and saves the returned handle.
 * 3. Copies *pPos to a local Vector3 and loops i = 0..4, calling m_aSpiritBalls[i].Spawn("MG_096_SpirBall", &vPos, 0, 4000, 1000, 0), storing &m_aSpiritBalls[i] into m_aBossSlots[nSlot].m_apSpiritBalls[i], and linking m_aSpiritBalls[i].m_pOwnerBoss = &m_aBossSlots[nSlot].
 * 4. Returns the boss handle from InitBoss.
 * 
 * Compiler Codegen Notes:
 * Wrapping the non-error path inside `if (nSlot != -1)` keeps the nullptr fallback at the bottom epilogue. Indexing `m_aBossSlots[nSlot]` directly rather than caching a local slot pointer produces the exact three-register address computation (`lea ebp, [esi+eax*4]`; `lea ebx, [ebp+0xe9d4]`; `lea edi, [ebp+0xeb3c]`) with stride 0x1A4 (`eax = nSlot * 105`, scaled by 4).
 */

#include "je_common.h"

class CMiniGameSpiritBall;

class CMiniGameBossSlot {
public:
    uint8_t m_pad00[0x168];
    CMiniGameSpiritBall* m_apSpiritBalls[5];
    uint8_t m_pad17C[0x28];

    void* InitBoss(void* pArg0, const Vector3* pPos, void* pArg2, void* pArg3, float fScale, void* pArg4);
};

class CMiniGameSpiritBall {
public:
    uint8_t m_pad00[0x150];
    CMiniGameBossSlot* m_pOwnerBoss;
    uint8_t m_pad154[0x10];

    void Spawn(const char* szModel, const Vector3* pPos, int32_t nArg2, int32_t nArg3, int32_t nArg4, int32_t nArg5);
};

class CShootMiniGame {
public:
    uint8_t m_pad00[0xE9D4];
    CMiniGameBossSlot m_aBossSlots[1];
    int32_t m_nBossSlotCount;
    CMiniGameSpiritBall m_aSpiritBalls[5];

    int32_t AllocateSlot(CMiniGameBossSlot* pBase, int32_t nMax, CMiniGameBossSlot* pEnd, int32_t* pCount);
    void* SpawnBossWithSpirits(void* pArg0, const Vector3* pPos, void* pArg2, void* pArg3, void* pArg4);
};

void* CShootMiniGame::SpawnBossWithSpirits(void* pArg0, const Vector3* pPos, void* pArg2, void* pArg3, void* pArg4) {
    int32_t nSlot = AllocateSlot(m_aBossSlots, 1, &m_aBossSlots[m_nBossSlotCount], &m_nBossSlotCount);
    if (nSlot != -1) {
        void* pResult = m_aBossSlots[nSlot].InitBoss(pArg0, pPos, pArg2, pArg3, 1.0f, pArg4);

        Vector3 vPos = *pPos;
        for (int32_t i = 0; i < 5; ++i) {
            m_aSpiritBalls[i].Spawn("MG_096_SpirBall", &vPos, 0, 4000, 1000, 0);
            m_aBossSlots[nSlot].m_apSpiritBalls[i] = &m_aSpiritBalls[i];
            m_aSpiritBalls[i].m_pOwnerBoss = &m_aBossSlots[nSlot];
        }

        return pResult;
    }

    return 0;
}
