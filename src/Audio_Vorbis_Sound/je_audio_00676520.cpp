// Function: je_audio_00676520
// Address:  0x00676520 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:03.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676520
/*
 * Notes:
 * Audio_Vorbis_Sound.cpp — CSoundCue::GetMaxDistance(int* pbValid) (VA 0x00676520, 118 bytes). Retrieves the maximum 3D attenuation distance (m_fMaxDist) of the sound cue's primary track and reports via *pbValid whether the cue entry resolved to an active 3D track. Calling convention & registers: __thiscall (this in ECX, 1 stack arg int* pbValid at [esp+8], ret 0x4; returns float in x87 ST(0); preserves ESI for pbValid with zero local stack frame). Struct layouts & offsets: CSoundCue has CExoSoundBank* m_pBank at +0x04 and int m_nCueIndex at +0x0C; global CAudioSystem* g_pAudioSystem has int m_bInitialized at +0x260; CExoSoundBank has CSoundBankData* m_pBankData at +0x08; CSoundBankData holds CExoArrayList<CSoundCueInstance*> m_aCues at +0x38 (indexed via CExoArrayList::operator[] at 0x00438330); CSoundCueInstance has CSoundCueDesc* m_pDesc at +0x00; CSoundCueDesc has int m_nNumEntries at +0x14 and CSoundEntry* m_pEntries at +0x18; CSoundEntry (0x30 bytes) has CSoundTrack* m_pTrack at +0x24; CSoundTrack has float m_fMaxDist at +0x14 and unsigned char m_bIs3D at +0x159. Edge cases & invariants: initializes *pbValid = 1 on entry; if g_pAudioSystem->m_bInitialized == 0, m_pBank == NULL, or m_pBankData is NULL or the freed-heap sentinel 0xFEEEFEEE, returns -1.0f while leaving *pbValid == 1. Once the bank data is valid, if the cue lookup, descriptor, entry count, track pointer, or 3D flag fails, sets *pbValid = 0 and returns -1.0f. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: encapsulating the m_aCues[nCueIndex] -> m_pDesc -> m_pEntries[0].m_pTrack lookup inside an inlined CSoundBankData::GetCueTrack(int) helper breaks the c2 scratch-register tie at L26-L27 in favor of ECX (mov ecx,[eax+0x18]; mov eax,[ecx+0x24]) instead of EDX while keeping all 39 instructions, branch targets, and the shared -1.0f epilogue 100% identical.
 */

#include "je_common.h"

struct CSoundTrack {
    int m_pad00[4];
    float m_fMinDist;
    float m_fMaxDist;
    unsigned char m_pad18[0x141];
    unsigned char m_bIs3D;
};

struct CSoundEntry {
    int m_pad00[9];
    CSoundTrack* m_pTrack;
    int m_pad28[2];
};

struct CSoundCueDesc {
    int m_pad00[5];
    int m_nNumEntries;
    CSoundEntry* m_pEntries;
};

struct CSoundCueInstance {
    CSoundCueDesc* m_pDesc;
};

struct CAudioSystem {
    int m_pad00[0x260 / 4];
    int m_bInitialized;
};

extern CAudioSystem* g_pAudioSystem;

template<class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex);
};

struct CSoundBankData {
    int m_pad00[0x38 / 4];
    CExoArrayList<CSoundCueInstance*> m_aCues;

    __forceinline CSoundTrack* GetCueTrack(int nCueIndex) {
        CSoundCueInstance* pInst = m_aCues[nCueIndex];
        if (pInst != 0 && pInst->m_pDesc != 0 && pInst->m_pDesc->m_nNumEntries != 0) {
            return pInst->m_pDesc->m_pEntries[0].m_pTrack;
        }
        return 0;
    }
};

struct CExoSoundBank {
    int m_pad00[2];
    CSoundBankData* m_pBankData;
};

class CSoundCue {
public:
    void* m_pChannel;
    CExoSoundBank* m_pBank;
    int m_nPad08;
    int m_nCueIndex;

    float GetMaxDistance(int* pbValid);
};

float CSoundCue::GetMaxDistance(int* pbValid) {
    *pbValid = 1;
    if (g_pAudioSystem->m_bInitialized != 0 && m_pBank != 0) {
        CSoundBankData* pBankData = m_pBank->m_pBankData;
        if (pBankData != 0 && pBankData != (CSoundBankData*)0xFEEEFEEE) {
            CSoundTrack* pTrack = pBankData->GetCueTrack(m_nCueIndex);
            if (pTrack != 0 && pTrack->m_bIs3D != 0) {
                return pTrack->m_fMaxDist;
            }
            *pbValid = 0;
        }
    }
    return -1.0f;
}
