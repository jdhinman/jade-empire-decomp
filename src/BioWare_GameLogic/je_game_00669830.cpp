// Function: je_game_00669830
// Address:  0x00669830 (608 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:39:59.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669830
/*
 * Notes:
 * Subsystem & Purpose: CExoSound::SetParameter(CSoundCue* pCue, CExoString sParam, float fValue, unsigned short nImmediateFlag) (VA 0x00669830, 608 bytes, BioWare_GameLogic.cpp / exosound.cpp) clamps a normalized [0.0f, 1.0f] audio parameter and applies either 'Pitch' (playback rate scaling using CSoundData::m_nPitchRange / 16384.0f and CAudioConfig::m_fPitchScale) or 'Volume' (linear attenuation to [-10000, 0] millibels with mute override and +600 mB boost flag) to an active sound cue's backend voice.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX; 6 stack DWORDs = CSoundCue* pCue, 12-byte by-value CExoString sParam destroyed in the callee under 1-state SEH, float fValue, uint16_t nImmediateFlag; callee cleans 0x18 bytes via ret 0x18; returns void). Uses IA32 x87 FPU with inline /G7 fnstcw/or ah,0xc/fldcw/fistp/fldcw float-to-int truncation and unsigned-to-float 2^32 bias adjustment.
 * 
 * Struct Layout & Callees:
 * - CExoSound: +0x260 void* m_pAudioDriver (early-out guard when audio is uninitialized).
 * - CSoundCue: +0x08 CSoundChannel* m_pChannel; +0x24 float m_fVolume.
 * - CSoundChannel: +0x04 CWaveRef* m_pWaveRef (+0x24 CSoundData*); +0x0C int m_nVoiceHandle; +0x10 int m_nVolumeMillibels.
 * - CSoundData: +0x12C int m_nPitchRange; +0x144 int m_nPitchMode (must be 0xFFFF for pitch modulation); +0x158 uint8_t m_bBoostVolume (+600 mB).
 * - Globals: CAudioConfig* g_pAudioConfig (+0x2E4 float m_fPitchScale); uint8_t g_bAudioMuted.
 * - Callees: CExoString::operator== (je_crt_006538e0), CExoString::CStr (je_crt_00653f10), ~CExoString (je_render_005a1a50), _stricmp (je_crt_006b56cc), MilesGetSampleProperty (je_audio_00673be0), MilesSetSampleProperty (je_audio_006739e0).
 * 
 * Edge Cases & Invariants: Clamps fValue to [0.0f, 1.0f]; updates pCue->m_fVolume upfront unless sParam == 'Volume' and nImmediateFlag != 0 (in which case m_fVolume is updated after applying the channel volume). Always destroys the by-value CExoString parameter on every exit path.
 * 
 * MSVC .NET 2003 Codegen Notes: Typing nNewFreq as `unsigned int` initialized from `(int)(...)` (matching `unsigned int nBaseFreq`) with a direct `pChannel->m_nVoiceHandle` load causes MSVC 7.1 (/O2 /G7) to allocate `edx` for `pChannel->m_nVoiceHandle` before `fnstcw`, `eax` for `nNewFreq` out of `fistp [esp+0x2c]`, and `eax` for the final `pCue->m_fVolume` store at L155, closing all 163/163 instructions (100% full-TU match).
 */

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" unsigned int __cdecl MilesGetSampleProperty(int nSampleHandle, int nPropertyId);
extern "C" void __cdecl MilesSetSampleProperty(int nSampleHandle, int nPropertyId, int nValue);

struct CAudioConfig {
    unsigned char m_pad000[0x2E4];
    float m_fPitchScale;
};

extern CAudioConfig* g_pAudioConfig;
extern unsigned char g_bAudioMuted;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    ~CExoString();
    int operator==(const char* szOther) const;
    const char* CStr() const;
};

struct CSoundData {
    unsigned char m_pad000[0x12C];
    int m_nPitchRange;
    unsigned char m_pad130[0x14];
    int m_nPitchMode;
    unsigned char m_pad148[0x10];
    unsigned char m_bBoostVolume;
};

struct CWaveRef {
    unsigned char m_pad00[0x24];
    CSoundData* m_pSoundData;
};

struct CSoundChannel {
    unsigned char m_pad00[0x04];
    CWaveRef* m_pWaveRef;
    unsigned char m_pad08[0x04];
    int m_nVoiceHandle;
    int m_nVolumeMillibels;
};

struct CSoundCue {
    unsigned char m_pad00[0x08];
    CSoundChannel* m_pChannel;
    unsigned char m_pad0C[0x18];
    float m_fVolume;
};

class CExoSound {
public:
    unsigned char m_pad000[0x260];
    void* m_pAudioDriver;

    void SetParameter(CSoundCue* pCue, CExoString sParam, float fValue, unsigned short nImmediateFlag);
};

void CExoSound::SetParameter(CSoundCue* pCue, CExoString sParam, float fValue, unsigned short nImmediateFlag)
{
    if (!m_pAudioDriver || !pCue || !pCue->m_pChannel) {
        return;
    }

    int bIsVolume = (sParam == "Volume");
    float fClamped = (((fValue > 0.0f) ? fValue : 0.0f) < 1.0f) ? ((fValue > 0.0f) ? fValue : 0.0f) : 1.0f;
    if (!bIsVolume || nImmediateFlag == 0) {
        pCue->m_fVolume = fClamped;
    }

    CSoundChannel* pChannel = pCue->m_pChannel;
    const char* szParam = sParam.CStr();
    if (pChannel->m_nVoiceHandle != -1) {
        return;
    }
    if (!pChannel->m_pWaveRef) {
        return;
    }

    CSoundData* pSoundData = pChannel->m_pWaveRef->m_pSoundData;
    if (_stricmp(szParam, "Pitch") == 0) {
        if (pSoundData && pSoundData->m_nPitchMode == 0xFFFF && pSoundData->m_nPitchRange != 0) {
            float fPitchScale = g_pAudioConfig->m_fPitchScale;
            unsigned int nBaseFreq = MilesGetSampleProperty(pChannel->m_nVoiceHandle, 4);
            unsigned int nNewFreq = (int)((float)nBaseFreq * ((fPitchScale * ((float)pSoundData->m_nPitchRange * (1.0f / 16384.0f))) + 1.0f));
            MilesSetSampleProperty(pChannel->m_nVoiceHandle, 3, nNewFreq);
        }
    } else if (_stricmp(szParam, "Volume") == 0) {
        int nMillibels = (int)((1.0f - fClamped) * -10000.0f);
        if (pChannel->m_nVoiceHandle != -1) {
            int nVol = g_bAudioMuted ? -10000 : nMillibels;
            pChannel->m_nVolumeMillibels = nVol;
            if (pChannel->m_pWaveRef && pChannel->m_pWaveRef->m_pSoundData && pChannel->m_pWaveRef->m_pSoundData->m_bBoostVolume) {
                nVol += 600;
            }
            MilesSetSampleProperty(pChannel->m_nVoiceHandle, 1, nVol);
        }
    }

    if (bIsVolume) {
        pCue->m_fVolume = fClamped;
    }
}
