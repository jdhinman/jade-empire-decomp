// Function: je_game_0068e320
// Address:  0x0068e320 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:36:40.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e320
/*
 * Notes:
 * CSoundEmitterBank::TriggerSlotAtPosition triggers a positional sound effect for an emitter bank entry in Jade Empire when global audio muting is disabled.
 * 
 * Parameters: int nIndex (0-based index into m_pEntries, stride 0x84 bytes / 132 bytes), CVector3* pPos (world-space playback coordinates passed by value downstream), int nArg3, int nArg4 (unused interface parameters, 0x10-byte callee stack cleanup).
 * 
 * Key globals and fields: g_pAudioSystem (m_bMuted byte flag at +0x314), g_pSoundEngine (positional sound playback dispatcher), and CSoundEmitterBank::m_pEntries (+0x20974, array of 132-byte SSoundSlotEntry structs with m_nChannelId at +0x0C and tag/descriptor block at +0x2C).
 * 
 * Algorithm: Checks g_pAudioSystem->m_bMuted; if 0, computes byte offset nIndex * 132 using shift-and-add ((nIndex * 33) * 4), invokes g_pAudioSystem->PrepareChannel(m_pEntries[nIndex].m_nChannelId), and calls g_pSoundEngine->PlayAtPosition(&m_pEntries[nIndex].m_nTagData[0], *pPos, -1) with the 12-byte CVector3 copied onto the stack. Always returns 0.
 * 
 * Compiler codegen details: MSVC 7.1 lowers nIndex * 132 into shl esi,5; add esi,eax; add esi,esi; add esi,esi and reuses the g_pAudioSystem pointer already loaded into ecx for PrepareChannel.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct SSoundSlotEntry {
    int m_nPad0[3];
    int m_nChannelId;
    int m_nPad10[7];
    int m_nTagData[22];
};

class CAudioSystem {
public:
    int m_nPad0[197];
    unsigned char m_bMuted;

    void PrepareChannel(int nChannelId);
};

class CSoundEngine {
public:
    void PlayAtPosition(void* pTag, CVector3 vPos, int nFlags);
};

extern CAudioSystem* g_pAudioSystem;
extern CSoundEngine* g_pSoundEngine;

class CSoundEmitterBank {
public:
    int m_nPad0[33373];
    SSoundSlotEntry* m_pEntries;

    int TriggerSlotAtPosition(int nIndex, CVector3* pPos, int nArg3, int nArg4);
};

int CSoundEmitterBank::TriggerSlotAtPosition(int nIndex, CVector3* pPos, int nArg3, int nArg4) {
    if (g_pAudioSystem->m_bMuted == 0) {
        g_pAudioSystem->PrepareChannel(m_pEntries[nIndex].m_nChannelId);
        g_pSoundEngine->PlayAtPosition(&m_pEntries[nIndex].m_nTagData[0], *pPos, -1);
    }
    return 0;
}
