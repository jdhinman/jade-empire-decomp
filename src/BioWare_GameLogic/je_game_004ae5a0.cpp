// Function: je_game_004ae5a0
// Address:  0x004ae5a0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:37.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae5a0
/*
 * Notes:
 * Role & Subsystem:
 * Sound-set ID setter with conditional preload (CGameCreature::SetSoundSetId) in the BioWare Aurora game logic subsystem (BioWare_GameLogic.cpp). Stores a 16-bit sound-set identifier at offset +0x254 and, whenever the ID is valid (not 0xffff), delegates to the global sound manager (0x76c92c) to preload/register the sound set via 0x6692c0.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGameCreature instance.
 *   - Offset +0x254 (m_nSoundSetId): 16-bit unsigned sound-set table index (0xffff = invalid/none).
 * - nSoundSetId ([esp+0x4]): 16-bit unsigned sound-set ID (passed in a 32-bit stack slot).
 * - Global g_pSoundSetManager (at 0x76c92c): Singleton sound manager pointer whose method PreloadSoundSet(unsigned short) resides at 0x6692c0.
 * 
 * Algorithm & Side Effects:
 * Stores nSoundSetId into this->m_nSoundSetId (+0x254). If nSoundSetId != 0xffff, loads g_pSoundSetManager into ECX and calls PreloadSoundSet(nSoundSetId). When nSoundSetId == 0xffff, clears the field without calling the sound manager.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) loads [esp+0x4] into EAX, compares AX against 0xffff, stores AX at [ecx+0x254], branches to ret 0x4 on equality, and otherwise converts the manager call into a tail jump (mov ecx,ds:0x76c92c; mov [esp+0x4],eax; jmp 0x6692c0).
 */

class CSoundSetManager {
public:
    void PreloadSoundSet(unsigned short nSoundSetId);
};

extern CSoundSetManager* g_pSoundSetManager;

class CGameCreature {
public:
    unsigned char m_pad00[0x254];
    unsigned short m_nSoundSetId;

    void SetSoundSetId(unsigned short nSoundSetId);
};

void CGameCreature::SetSoundSetId(unsigned short nSoundSetId) {
    m_nSoundSetId = nSoundSetId;
    if (nSoundSetId != 0xffff) {
        g_pSoundSetManager->PreloadSoundSet(nSoundSetId);
    }
}
