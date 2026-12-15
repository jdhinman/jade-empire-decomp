// Function: je_game_004b5700
// Address:  0x004b5700 (635 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:58:36.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5700
/*
 * Notes:
 * Role: Constructor CAreaSoundManager::CAreaSoundManager(CArea* pArea) initializing ambient and per-environment sound slot arrays for a game area in BioWare's Aurora engine.
 * 
 * Parameters & layout: __thiscall constructor taking CArea* pArea. Initializes CAreaSoundManager fields: m_pArea (+0x00), m_pBaseSounds (+0x04), m_pEnvSounds (+0x08), m_nMaxEnvSounds (+0x0c), m_nBaseSoundCount (+0x10), m_pEnvWeights (+0x14), m_pEnvStates (+0x18). Each CSoundObject is 0x5c bytes with non-trivial constructor/destructor (__ehvec_ctor). Each CSoundEnvironment is 0x28 bytes; CAreaStaticRes (+0x1c on CArea) holds m_pEnvironments (+0x140) and m_nEnvironmentCount (+0x144).
 * 
 * Algorithm: Looks up base sound environment 0 via CArea::GetSoundEnvironment(0). If present and non-empty, allocates m_pBaseSounds[m_nBaseSoundCount] and loads each active entry via CSoundSystem::LoadSound using its CExoResHandle. Next iterates environments 1..GetNumberEnvironments()-1 to compute m_nMaxEnvSounds as the maximum m_nEntryCount across all valid environments. If non-zero, allocates m_pEnvSounds, m_pEnvWeights, and m_pEnvStates arrays sized to m_nMaxEnvSounds.
 * 
 * Codegen: Delegating bounds checks to CAreaStaticRes::GetSoundEnvironment/GetNumberEnvironments matches the exact ebp (index) vs ebx (0x28 stride) coloring in the second loop with zero extra offset arithmetic.
 */

#include "je_common.h"

struct CAssertLogger {
    void Report(int line, const char* file, const char* expr);
};

struct CExoBase {
    uint32_t m_nPad0;
    uint32_t m_nPad1;
    CAssertLogger* m_pLogger;
};

extern CExoBase* g_pExoBase;

struct CExoResHandle {
    uint32_t m_nData0;
    uint32_t m_nData1;
    uint32_t m_nData2;
    ~CExoResHandle();
};

struct CSoundObject {
    uint8_t m_aData[0x5c];
    CSoundObject();
    ~CSoundObject();
};

struct CSoundSystem {
    void LoadSound(CSoundObject* pSlot, const CExoResHandle& handle, int nFlags, int nArg4, int nArg5);
};

extern CSoundSystem* g_pSoundSystem;

struct CSoundEntry {
    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
    uint32_t m_nField3;
    uint32_t m_bActive;
    CExoResHandle GetResHandle();
};

struct CSoundEnvironment {
    uint8_t m_padBase[0x20];
    CSoundEntry* m_pEntries;
    uint32_t m_nEntryCount;

    CSoundEntry* GetEntry(uint32_t nIndex) {
        if (nIndex < m_nEntryCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CAreaStaticRes {
    uint8_t m_padBase[0x140];
    CSoundEnvironment* m_pEnvironments;
    int m_nEnvironmentCount;

    CSoundEnvironment* GetSoundEnvironment(int nIndex) {
        if (nIndex >= 0 && nIndex < m_nEnvironmentCount) {
            return &m_pEnvironments[nIndex];
        }
        return 0;
    }

    int GetNumberEnvironments() {
        return m_nEnvironmentCount;
    }
};

struct CArea {
    uint8_t m_padBase[0x1c];
    CAreaStaticRes* m_pStaticRes;

    CSoundEnvironment* GetSoundEnvironment(int nIndex) {
        if (!m_pStaticRes) {
            g_pExoBase->m_pLogger->Report(0x142, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetSoundEnvironment() Static CResObject NULL");
        }
        return m_pStaticRes->GetSoundEnvironment(nIndex);
    }

    int GetNumberEnvironments() {
        if (!m_pStaticRes) {
            g_pExoBase->m_pLogger->Report(0x143, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetNumberEnvironments() Static CResObject NULL");
        }
        return m_pStaticRes->GetNumberEnvironments();
    }
};

class CAreaSoundManager {
public:
    CArea* m_pArea;
    CSoundObject* m_pBaseSounds;
    CSoundObject* m_pEnvSounds;
    uint32_t m_nMaxEnvSounds;
    uint32_t m_nBaseSoundCount;
    uint32_t* m_pEnvWeights;
    uint32_t* m_pEnvStates;

    CAreaSoundManager(CArea* pArea);
};

CAreaSoundManager::CAreaSoundManager(CArea* pArea)
{
    m_pArea = pArea;
    m_pEnvSounds = 0;
    m_pEnvWeights = 0;
    m_pEnvStates = 0;
    m_nBaseSoundCount = 0;

    CSoundEnvironment* pBaseEnv = pArea->GetSoundEnvironment(0);
    if (pBaseEnv != 0) {
        m_nBaseSoundCount = pBaseEnv->m_nEntryCount;
        if (m_nBaseSoundCount != 0) {
            m_pBaseSounds = new CSoundObject[m_nBaseSoundCount];
            for (uint32_t i = 0; i < m_nBaseSoundCount; ++i) {
                if (pBaseEnv->GetEntry(i)->m_bActive != 0) {
                    g_pSoundSystem->LoadSound(
                        &m_pBaseSounds[i],
                        pBaseEnv->GetEntry(i)->GetResHandle(),
                        -1, 0, 0
                    );
                }
            }
        }
    }

    m_nMaxEnvSounds = 0;
    for (int nEnv = 1; nEnv < m_pArea->GetNumberEnvironments(); ++nEnv) {
        CSoundEnvironment* pEnv = m_pArea->GetSoundEnvironment(nEnv);
        if (pEnv != 0) {
            uint32_t nCount = pEnv->m_nEntryCount;
            m_nMaxEnvSounds = (m_nMaxEnvSounds > nCount) ? m_nMaxEnvSounds : nCount;
        }
    }

    if (m_nMaxEnvSounds != 0) {
        m_pEnvSounds = new CSoundObject[m_nMaxEnvSounds];
        m_pEnvWeights = new uint32_t[m_nMaxEnvSounds];
        m_pEnvStates = new uint32_t[m_nMaxEnvSounds];
    }
}
