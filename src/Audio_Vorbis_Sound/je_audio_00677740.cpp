// Function: je_audio_00677740
// Address:  0x00677740 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:06:39.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677740
/*
 * Notes:
 * CSoundSource::StopInstance (Audio_Vorbis_Sound.cpp / .\soundsource.cpp, 0x00677740) stops a playing sound instance owned by this sound source, removes any matching entry from the global delayed-sound queue, and optionally releases the source's instance slot.
 * 
 * Parameters (__thiscall, ret 0x8):
 * - this (ECX): CSoundSource with virtual GetInstanceAt(int) at vtable +0x08 and virtual ReleaseSlot(int) at vtable +0x0C.
 * - pInst (esp+0x4): CSoundInstance containing m_pOwner (+0x00), m_pChannel (+0x04), m_pHandle (+0x08), m_bPlaying (+0x18), and m_nSlotIndex (+0x1C).
 * - bReleaseSlot (esp+0x8): non-zero clears the slot via ReleaseSlot and resets pInst (0x00676110) after stopping playback.
 * 
 * Algorithm and side effects:
 * 1. Guards on g_pSoundManager->m_bInitialized (+0x260), non-null pInst, non-null pInst->m_pChannel, and (pInst->m_bPlaying || bReleaseSlot).
 * 2. Asserts ownership (pInst->m_pOwner == this), logging line 0x341 of ".\soundsource.cpp" via g_pExoBase->m_pDebug (+0x08) if mismatched.
 * 3. If m_nSlotIndex != -1, verifies GetInstanceAt(m_nSlotIndex) == pInst. When pInst->m_bPlaying is set and pHandle->m_bDelayed (+0x15) is non-zero, scans g_pSoundManager->m_delayedSounds (+0x220) to log "SND: Remove Delay Sound(%s)\n" with the resource name (+0x28) and remove the matching entry, then stops pHandle on m_pChannel and clears m_bPlaying.
 * 4. Clears pInst->m_pHandle = 0; if bReleaseSlot is non-zero, invokes ReleaseSlot(m_nSlotIndex) and pInst->Reset().
 * 
 * Codegen notes:
 * Defining CDelayedSoundList::Remove as a same-TU __declspec(noinline) method (matching template instantiation in soundsource.cpp) lets MSVC 7.1 (/O2) prove pEntry does not escape, scheduling `cmp [eax+8], ebp` ahead of the stack spill `mov [esp+0x18], eax` for a 100% match.
 */

class CExoStringData {
public:
    const char* CStr();
};

class CSoundResource {
public:
    uint32_t m_pad00[10];
    CExoStringData m_sName; // 0x28
};

class CSoundHandle {
public:
    CSoundResource* m_pResource; // 0x00
    uint32_t m_pad04[4];
    uint8_t m_pad14;
    uint8_t m_bDelayed;          // 0x15
};

class CDelayedSound {
public:
    uint32_t m_pad00[2];
    CSoundHandle* m_pHandle; // 0x08
};

class CDelayedSoundList {
public:
    int m_nCount; // 0x00

    CDelayedSound** GetAt(int nIndex);
    __declspec(noinline) void Remove(CDelayedSound*& pEntry);
};

class CSoundManager {
public:
    uint32_t m_pad00[0x220 / 4];
    CDelayedSoundList m_delayedSounds; // 0x220
    uint32_t m_pad224[(0x260 - 0x224) / 4];
    int m_bInitialized;                // 0x260
};

class CDebugLogger {
public:
    void AssertFail(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    uint32_t m_pad00[2];
    CDebugLogger* m_pDebug; // 0x08
};

extern CSoundManager* g_pSoundManager;
extern CExoBase* g_pExoBase;
extern void __cdecl SoundDebugPrint(const char* szFormat, ...);

class CSoundChannel {
public:
    void StopHandle(CSoundHandle* pHandle);
};

class CSoundSource;

class CSoundInstance {
public:
    CSoundSource* m_pOwner;   // 0x00
    CSoundChannel* m_pChannel;// 0x04
    CSoundHandle* m_pHandle;  // 0x08
    uint32_t m_pad0C[3];
    int m_bPlaying;           // 0x18
    int m_nSlotIndex;         // 0x1C

    void Reset();
};

class CSoundSource {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual CSoundInstance* GetInstanceAt(int nSlotIndex); // +0x08
    virtual void ReleaseSlot(int nSlotIndex);              // +0x0C

    void StopInstance(CSoundInstance* pInst, int bReleaseSlot);
};

void CDelayedSoundList::Remove(CDelayedSound*& pEntry)
{
    if (pEntry != 0) {
        --m_nCount;
    }
}

void CSoundSource::StopInstance(CSoundInstance* pInst, int bReleaseSlot)
{
    if (!g_pSoundManager->m_bInitialized) {
        return;
    }
    if (!pInst) {
        return;
    }
    if (!pInst->m_pChannel) {
        return;
    }
    if (!pInst->m_bPlaying && !bReleaseSlot) {
        return;
    }

    if (pInst->m_pOwner != this) {
        g_pExoBase->m_pDebug->AssertFail(0x341, ".\\soundsource.cpp", 0);
    }

    if (pInst->m_nSlotIndex != -1) {
        if (GetInstanceAt(pInst->m_nSlotIndex) != pInst) {
            return;
        }
        if (pInst->m_bPlaying) {
            CSoundHandle* pHandle = pInst->m_pHandle;
            if (pHandle != 0 && pHandle->m_bDelayed) {
                int nCount = g_pSoundManager->m_delayedSounds.m_nCount;
                for (int i = 0; i < nCount; ++i) {
                    CDelayedSound* pEntry = *g_pSoundManager->m_delayedSounds.GetAt(i);
                    if (pEntry->m_pHandle == pHandle) {
                        SoundDebugPrint("SND: Remove Delay Sound(%s)\n", pHandle->m_pResource->m_sName.CStr());
                        g_pSoundManager->m_delayedSounds.Remove(pEntry);
                        break;
                    }
                }
            }
            pInst->m_pChannel->StopHandle(pHandle);
            pInst->m_bPlaying = 0;
        }
    }

    pInst->m_pHandle = 0;
    if (bReleaseSlot) {
        ReleaseSlot(pInst->m_nSlotIndex);
        pInst->Reset();
    }
}
