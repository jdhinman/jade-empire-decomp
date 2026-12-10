// Function: je_game_00691630
// Address:  0x00691630 (391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:24:02.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00691630
/*
 * Notes:
 * Performs the per-frame update across all eighteen fixed-size audio voice pools managed by the Aurora sound engine (CSoundEngine::UpdateAllVoicePools, __thiscall, parameter float fDeltaTime). First calls UpdatePriorityChannels() to advance channel priority state, then draws a normalized frame random value g_fFrameRandom = (float)rand() * (1.0f / 32767.0f) (0x38000100) for randomized sound variation. Resets m_nActiveVoiceCount at offset +0x20994 to zero and invokes UpdateVoicePool(pPool, nSlotCount, fDeltaTime) sequentially across all 18 embedded voice arrays at offsets +0x00000 (30), +0x0b984 (30), +0x02a34 (70), +0x06cf0 (70), +0x0f274 (30), +0x11ac8 (10), +0x126fc (50), +0x19afc (10), +0x16cdc (30), +0x156a8 (20), +0x18978 (20), +0x1a398 (50), +0x1d664 (30), +0x20434 (5), +0x0e598 (3), +0x0eb7c (5), +0x0e9d4 (1), and +0x1f300 (20). Six primary and music pools accumulate their returned active voice counts into m_nActiveVoiceCount. Compiler notes: straight-line branchless codegen with this in esi and fDeltaTime preserved in edi across all 18 calls.
 */

extern "C" int __cdecl rand();

extern float g_fFrameRandom;

class CSoundEngine {
public:
    int m_aPoolPrimaryA;
    int m_nPad_00004[2700];
    int m_aPoolAmbientA;
    int m_nPad_02A38[4270];
    int m_aPoolAmbientB;
    int m_nPad_06CF4[4900];
    int m_aPoolPrimaryB;
    int m_nPad_0B988[2820];
    int m_aPoolMusicA;
    int m_nPad_0E59C[270];
    int m_aPoolMusicSolo;
    int m_nPad_0E9D8[105];
    int m_aPoolMusicB;
    int m_nPad_0EB80[445];
    int m_aPoolPrimaryC;
    int m_nPad_0F278[2580];
    int m_aPoolDialogA;
    int m_nPad_11ACC[780];
    int m_aPoolEffectsA;
    int m_nPad_12700[3050];
    int m_aPoolFoleyA;
    int m_nPad_156AC[1420];
    int m_aPoolCombatA;
    int m_nPad_16CE0[1830];
    int m_aPoolFoleyB;
    int m_nPad_1897C[1120];
    int m_aPoolDialogB;
    int m_nPad_19B00[550];
    int m_aPoolEffectsB;
    int m_nPad_1A39C[3250];
    int m_aPoolCombatB;
    int m_nPad_1D668[1830];
    int m_aPoolStreamA;
    int m_nPad_1F304[1100];
    int m_aPoolVoiceAux;
    int m_nPad_20438[343];
    int m_nActiveVoiceCount;

    void UpdatePriorityChannels();
    int UpdateVoicePool(void* pPool, int nSlotCount, float fDeltaTime);
    void UpdateAllVoicePools(float fDeltaTime);
};

void CSoundEngine::UpdateAllVoicePools(float fDeltaTime) {
    UpdatePriorityChannels();
    g_fFrameRandom = (float)rand() * (1.0f / 32767.0f);
    m_nActiveVoiceCount = 0;
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolPrimaryA, 30, fDeltaTime);
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolPrimaryB, 30, fDeltaTime);
    UpdateVoicePool(&m_aPoolAmbientA, 70, fDeltaTime);
    UpdateVoicePool(&m_aPoolAmbientB, 70, fDeltaTime);
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolPrimaryC, 30, fDeltaTime);
    UpdateVoicePool(&m_aPoolDialogA, 10, fDeltaTime);
    UpdateVoicePool(&m_aPoolEffectsA, 50, fDeltaTime);
    UpdateVoicePool(&m_aPoolDialogB, 10, fDeltaTime);
    UpdateVoicePool(&m_aPoolCombatA, 30, fDeltaTime);
    UpdateVoicePool(&m_aPoolFoleyA, 20, fDeltaTime);
    UpdateVoicePool(&m_aPoolFoleyB, 20, fDeltaTime);
    UpdateVoicePool(&m_aPoolEffectsB, 50, fDeltaTime);
    UpdateVoicePool(&m_aPoolCombatB, 30, fDeltaTime);
    UpdateVoicePool(&m_aPoolVoiceAux, 5, fDeltaTime);
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolMusicA, 3, fDeltaTime);
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolMusicB, 5, fDeltaTime);
    m_nActiveVoiceCount += UpdateVoicePool(&m_aPoolMusicSolo, 1, fDeltaTime);
    UpdateVoicePool(&m_aPoolStreamA, 20, fDeltaTime);
}
