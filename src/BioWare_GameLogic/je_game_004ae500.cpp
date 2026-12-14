// Function: je_game_004ae500
// Address:  0x004ae500 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:38:20.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae500
/*
 * Notes:
 * CArea::ApplySoundEnvironment switches an area's active reverb preset, ambient music track, and ambient audio environment to the sound environment entry specified by nEnvIndex. Using the __thiscall convention with one 32-bit stack parameter nEnvIndex (ret 0x4), it first calls the inlined helper GetSoundEnvironment(nEnvIndex), which asserts against g_pExoBase->m_pDebug (carea.h:0x142) if m_pResObject (offset +0x1C) is null, then checks 0 <= nEnvIndex < m_pResObject->m_nSoundEnvCount (+0x144) and returns &m_pResObject->m_pSoundEnvs[nEnvIndex] (+0x140, stride 0x28 bytes).
 * 
 * If a valid CSoundEnvironment pointer is returned, the method sets the reverb preset on g_pAudioSystem using pEnv->m_nReverbPreset (+0x18). If m_bMusicOverridden (+0x250) is zero, it updates the ambient music track on g_pAudioSystem using m_nOverrideMusicId (+0x254) when not equal to 0xFFFF, or pEnv->m_nMusicId (+0x0C) otherwise. Finally, it clears m_bMusicOverridden to 0 and notifies m_pAmbientManager (+0x244) via SetActiveEnvironment(nEnvIndex).
 * 
 * Under MSVC 7.1 /O2, caching CResAreaObject* pRes = m_pResObject before the range check schedules mov eax, [esi+0x1c] between test edi, edi and jl, matching all 46 instructions exactly.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundEnvironment {
    unsigned char m_pad00[0xc];
    unsigned short m_nMusicId;
    unsigned char m_pad0e[0xa];
    int m_nReverbPreset;
    unsigned char m_pad1c[0xc];
};

struct CResAreaObject {
    unsigned char m_pad000[0x140];
    CSoundEnvironment* m_pSoundEnvs;
    int m_nSoundEnvCount;
};

class CAudioSystem {
public:
    void SetReverbPreset(int nPreset);
    void SetAmbientMusic(unsigned short nMusicId);
};

extern CAudioSystem* g_pAudioSystem;

class CAmbientAudioManager {
public:
    void SetActiveEnvironment(int nEnvIndex);
};

class CArea {
public:
    unsigned char m_pad000[0x1c];
    CResAreaObject* m_pResObject;
    unsigned char m_pad020[0x224];
    CAmbientAudioManager* m_pAmbientManager;
    unsigned char m_pad248[0x8];
    int m_bMusicOverridden;
    unsigned short m_nOverrideMusicId;

    CSoundEnvironment* GetSoundEnvironment(int nEnvIndex) {
        if (!m_pResObject) {
            g_pExoBase->m_pDebug->Assert(0x142, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetSoundEnvironment() Static CResObject NULL");
        }
        CResAreaObject* pRes = m_pResObject;
        if (nEnvIndex >= 0 && nEnvIndex < pRes->m_nSoundEnvCount) {
            return &pRes->m_pSoundEnvs[nEnvIndex];
        }
        return 0;
    }

    void ApplySoundEnvironment(int nEnvIndex);
};

void CArea::ApplySoundEnvironment(int nEnvIndex) {
    CSoundEnvironment* pEnv = GetSoundEnvironment(nEnvIndex);
    if (pEnv) {
        g_pAudioSystem->SetReverbPreset(pEnv->m_nReverbPreset);
        if (!m_bMusicOverridden) {
            if (m_nOverrideMusicId != 0xffff) {
                g_pAudioSystem->SetAmbientMusic(m_nOverrideMusicId);
            } else {
                g_pAudioSystem->SetAmbientMusic(pEnv->m_nMusicId);
            }
        }
        m_bMusicOverridden = 0;
        m_pAmbientManager->SetActiveEnvironment(nEnvIndex);
    }
}
