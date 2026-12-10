// Function: je_game_0068f8d0
// Address:  0x0068f8d0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:52:14.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068f8d0
/*
 * Notes:
 * Subsystem: Flyer Minigame Entity Pool Spawner (BioWare_GameLogic.cpp).
 * Role: Allocates a free slot in a fixed-capacity 3-element minigame entity pool and initializes the spawned entity with caller-supplied parameters and unit scale (`1.0f`).
 * 
 * Parameters & Key Struct Offsets (`CMinigameManager*` in `ecx`):
 * - `+0xe598`: `CMinigameEntity m_aEntities[3]` — contiguous pool of 3 entities, each `0x168` (`360`) bytes (`15 * 3 * 8`), spanning `+0xe598..+0xe9cf`.
 * - `+0xe9d0`: `int m_nCurrentIndex` — rolling slot-search hint index updated by `AllocateSlot` (`0x68e3f0`).
 * - `nArg0..nArg4`: five `int`/word-sized spawn configuration parameters passed through to `CMinigameEntity::Init` (`0x68b780`), with float `1.0f` (`0x3f800000`) inserted as the fifth argument.
 * 
 * Algorithm & Return Value:
 * Calls `AllocateSlot(m_aEntities, 3, &m_aEntities[m_nCurrentIndex], &m_nCurrentIndex)` to find an available pool index. If all 3 slots are occupied (`nIndex == -1`), returns `0` immediately without modifying any entity. Otherwise invokes `m_aEntities[nIndex].Init(nArg0, nArg1, nArg2, nArg3, 1.0f, nArg4)` and propagates its integer status/handle return value.
 * 
 * Compiler Codegen & Modding Notes:
 * MSVC 7.1 lowers array indexing by stride `360` (`0x168`) into `(idx << 4) - idx` (`*15`), `lea [reg + reg*2]` (`*45`), and `lea [esi + reg*8 + 0xe598]` (`*360`). Modders adjusting minigame projectile/enemy density can inspect `+0xe9d0` or hook `AllocateSlot` and `CMinigameEntity::Init` to alter spawn parameters or override the hardcoded `1.0f` scale factor.
 */

class CMinigameEntity {
public:
    unsigned char m_pad[0x168];
    int Init(int nArg0, int nArg1, int nArg2, int nArg3, float fScale, int nArg4);
};

class CMinigameManager {
public:
    unsigned char m_pad00[0xe598];
    CMinigameEntity m_aEntities[3];   // +0xe598 (3 * 0x168 = 0x438 -> ends at 0xe9d0)
    int m_nCurrentIndex;              // +0xe9d0

    int AllocateSlot(CMinigameEntity* pArray, int nCapacity, CMinigameEntity* pHint, int* pIndex);
    int SpawnEntity(int nArg0, int nArg1, int nArg2, int nArg3, int nArg4);
};

int CMinigameManager::SpawnEntity(int nArg0, int nArg1, int nArg2, int nArg3, int nArg4) {
    int nIndex = AllocateSlot(m_aEntities, 3, &m_aEntities[m_nCurrentIndex], &m_nCurrentIndex);
    if (nIndex != -1) {
        return m_aEntities[nIndex].Init(nArg0, nArg1, nArg2, nArg3, 1.0f, nArg4);
    }
    return 0;
}
