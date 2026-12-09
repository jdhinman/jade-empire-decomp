// Function: je_crt_004ea470
// Address:  0x004ea470 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:00:37.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ea470
/*
 * Notes:
 * CCreature::CleanupOnDestroy (0x004ea470, 180 B) is a __thiscall teardown routine that halts active audio playback, resets combat/stats state, notifies base destruction listeners, releases the creature's render model, and deletes owned auxiliary data.
 * 
 * Parameters and layout:
 * - this (ecx): CCreature* containing CCreatureModel* m_pModel (+0x520), CCreatureExtraData* m_pExtraData (+0x117C), embedded CSoundTimer m_soundTimer (+0x127C), and int32 m_nSoundId (+0x12D8).
 * - nReason (arg0): destruction reason flag forwarded to NotifyDestroy (0x004c7680).
 * - Global g_pGameApp (0x0076c924) -> m_pAudio (+0xC4) -> ReleaseSound (0x005110f0).
 * - Callees: CSoundTimer::Stop (0x00676460), ClearCombatState (0x004e62b0), GetStats (0x004d8180), NotifyDestroy (0x004c7680), CCreatureModel::SetState (vtable +0x4C, slot 19), CCreatureModel::Destroy (vtable +0x04, slot 1), CCreatureExtraData::~CCreatureExtraData (0x004e8a50), and operator delete (0x006b2306).
 * 
 * Algorithm and edge cases:
 * - Stops m_soundTimer(1); if m_nSoundId >= 0, releases it via g_pGameApp->m_pAudio and resets m_nSoundId = -1.
 * - Calls ClearCombatState(1), zeroes GetStats()->m_nActiveTarget (+0x228), and calls NotifyDestroy(nReason).
 * - Checks m_pModel separately before calling SetState(0xFE) and Destroy(1), then clears m_pModel = NULL. Finally deletes and nulls m_pExtraData if non-null.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) preserves both null checks on m_pModel (since SetState is virtual and could alias), interleaves m_pModel = NULL with the null check on m_pExtraData, and emits 49 instructions with zero stack frame (ret 0x4).
 */

#include "je_common.h"

struct CSoundTimer {
    void Stop(int bImmediate);
};

struct CAudioManager {
    void ReleaseSound(int nSoundId);
};

struct CGameApp {
    uint8_t m_pad00[0xC4];
    CAudioManager* m_pAudio; // +0xC4
};

extern CGameApp* g_pGameApp;

struct CCreatureStats {
    uint8_t m_pad00[0x228];
    uint32_t m_nActiveTarget; // +0x228
};

struct CCreatureModel {
    virtual void V0();
    virtual void Destroy(int bRelease); // +0x04
    virtual void V2();  virtual void V3();  virtual void V4();  virtual void V5();
    virtual void V6();  virtual void V7();  virtual void V8();  virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18();
    virtual void SetState(int nState);  // +0x4C
};

struct CCreatureExtraData {
    ~CCreatureExtraData();
};

struct CCreature {
    uint8_t m_pad00[0x520];
    CCreatureModel* m_pModel;        // +0x520
    uint8_t m_pad524[0xC58];
    CCreatureExtraData* m_pExtraData;// +0x117C
    uint8_t m_pad1180[0xFC];
    CSoundTimer m_soundTimer;        // +0x127C
    uint8_t m_pad127D[0x5B];
    int m_nSoundId;                  // +0x12D8

    void ClearCombatState(int bReset);
    CCreatureStats* GetStats();
    void NotifyDestroy(int nReason);
    void CleanupOnDestroy(int nReason);
};

void CCreature::CleanupOnDestroy(int nReason) {
    m_soundTimer.Stop(1);

    if (m_nSoundId >= 0) {
        g_pGameApp->m_pAudio->ReleaseSound(m_nSoundId);
        m_nSoundId = -1;
    }

    ClearCombatState(1);
    GetStats()->m_nActiveTarget = 0;
    NotifyDestroy(nReason);

    if (m_pModel != 0) {
        m_pModel->SetState(0xFE);
    }

    if (m_pModel != 0) {
        m_pModel->Destroy(1);
    }
    m_pModel = 0;

    if (m_pExtraData != 0) {
        delete m_pExtraData;
        m_pExtraData = 0;
    }
}
