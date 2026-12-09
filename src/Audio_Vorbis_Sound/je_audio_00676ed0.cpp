// Function: je_audio_00676ed0
// Address:  0x00676ed0 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:01:59.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676ed0
/*
 * Notes:
 * CSoundSource::AssignVoice (0x00676ed0) acquires or repairs a CSoundVoice binding for a sound source. It first checks g_pSoundVoiceMgr->m_bEnabled; if audio is disabled it returns 0. If m_pVoice is already assigned, it validates that m_pVoice->m_pSource points back to this source, logging diagnostic warnings and repairing the back-pointer if it is null or points to another source, then returns 1. Otherwise it calls g_pSoundVoiceMgr->AcquireVoice(), binds m_pVoice->m_pSource = this, calls Update(m_sample), registers the source via AddSource(this), and returns 1 (or 0 on voice exhaustion). Useful for audio voice-limit mods and debugging dropped sound channels.
 */

struct CSoundSource;
struct CSoundVoice;

struct SampleRef {
    void* data;
    int   frames;
    float gain;
};

struct CSoundVoice {
    CSoundSource* m_pSource;
};

struct CSoundVoiceMgr {
    char pad[0x260];
    int  m_bEnabled;

    CSoundVoice* AcquireVoice();
    void         AddSource(CSoundSource* pSource);
};

extern CSoundVoiceMgr* g_pSoundVoiceMgr;

extern void SoundDebugPrint(char const* pszMsg);

struct CSoundSource {
    char         pad0[8];
    CSoundVoice* m_pVoice;
    char         pad1[8];
    SampleRef    m_sample;

    int  AssignVoice();
    void Update(SampleRef sample);
};

int CSoundSource::AssignVoice()
{
    if (g_pSoundVoiceMgr->m_bEnabled == 0)
        return 0;

    if (m_pVoice != 0)
    {
        if (m_pVoice->m_pSource == 0)
        {
            SoundDebugPrint("CSoundSource::AssignVoice - Already got a voice, but it's sound source wasn't set. Making it's source us\n");
            m_pVoice->m_pSource = this;
        }
        else if (m_pVoice->m_pSource != this)
        {
            SoundDebugPrint("CSoundSource::AssignVoice - Already got a voice, but it's sound source isn't us. Making it's source us\n");
            m_pVoice->m_pSource = this;
        }
        return 1;
    }

    m_pVoice = g_pSoundVoiceMgr->AcquireVoice();
    if (m_pVoice != 0)
    {
        m_pVoice->m_pSource = this;
        Update(m_sample);
        g_pSoundVoiceMgr->AddSource(this);
        return 1;
    }
    return 0;
}
