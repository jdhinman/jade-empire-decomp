// Function: je_audio_00674550
// Address:  0x00674550 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:24:41.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674550
/*
 * Notes:
 * SoundAPI_GetSoundStatus(unsigned int hSound) (VA 0x00674550, 247 bytes, SoundAPI.cpp) queries the playback status bitmask for an active sound handle in both hardware DirectSound8 mode and silent/no-sound emulation mode.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - CSoundChannelSlot: +0x00 IDirectSoundBuffer8** m_ppBuffers, +0x04 unsigned int m_nSlotFlags (bit 0x1000 indicates paused/stopped-retain state), +0x18 unsigned long m_nStartTime, +0x1c unsigned long m_nDuration.
 * 
 * Status Bitmask Returned:
 * - 0x0000: invalid handle, unresolved slot, or missing buffer array when audio is active.
 * - 0x0080: valid buffer array present.
 * - 0x0100: currently playing (combined with 0x0200 if DSBSTATUS_LOOPING bit 0x4 is set).
 * - 0x0400 / 0x1000: not playing; selects 0x1000 if slot flag 0x1000 is set, else 0x400.
 * 
 * Algorithm & Compiler Notes:
 * Resolves hSound via static __declspec(noinline) ResolveSoundHandle (0x006708b0, custom ABI ecx=hSound, eax=&nCategory, edx=&nFlags, [esp+4]=&nIndex), normalizes category 15 to 0, then checks either timeGetTime() > m_nDuration + m_nStartTime (when g_nSoundApiNoSound == 1) or IDirectSoundBuffer8::GetStatus (vtable +0x24). Inverting the timeGetTime() branch matches MSVC 7.1's exact block layout and tail-duplicated epilogues.
 */

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

struct IDirectSoundBuffer8 {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V01() = 0;
    virtual void __stdcall V02() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual long __stdcall GetStatus(unsigned long* pdwStatus) = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nState;
    unsigned int m_nPad0c;
    unsigned int m_nPad10;
    unsigned int m_nPad14;
    unsigned long m_nStartTime;
    unsigned long m_nDuration;
    unsigned char m_pad20[0x328 - 0x20];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nState;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

static __declspec(noinline) CSoundChannelSlot* ResolveSoundHandle(
    unsigned int hSound,
    unsigned int* pFlags,
    unsigned int* pCategory,
    unsigned int* pIndex)
{
    if (hSound == 0xFFFFFFFF || hSound == 0xFEEEFEEE) {
        return 0;
    }
    *pCategory = hSound >> 28;
    *pFlags = (hSound >> 16) & 0xFFF;
    *pIndex = hSound & 0xFFFF;
    if ((int)*pCategory <= 8 || *pCategory == 15) {
        if ((*pFlags & 1) && (int)*pIndex < 256) {
            return &g_SoundSlotsType1[*pIndex];
        }
        if ((*pFlags & 4) && (int)*pIndex < 256) {
            return (CSoundChannelSlot*)&g_SoundSlotsType4[*pIndex];
        }
        if ((*pFlags & 2) && (int)*pIndex < 256) {
            return &g_SoundSlotsType2[*pIndex];
        }
    }
    return 0;
}

unsigned int SoundAPI_GetSoundStatus(unsigned int hSound) {
    unsigned int nResult = 0;
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;
    unsigned long nStatus = 0;

    if (hSound == 0xFFFFFFFF) {
        return 0;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if (pSlot == 0) {
        return 0;
    }
    if (g_nSoundApiNoSound != 1 && pSlot->m_ppBuffers == 0) {
        return 0;
    }
    if (nCategory == 15) {
        nCategory = 0;
    }

    if (pSlot->m_ppBuffers != 0) {
        nResult = 0x80;
        if (g_nSoundApiNoSound == 1) {
            if (timeGetTime() > pSlot->m_nDuration + pSlot->m_nStartTime) {
                if (pSlot->m_nSlotFlags & 0x1000) {
                    nResult |= 0x1000;
                } else {
                    nResult |= 0x400;
                }
            } else {
                nResult |= 0x100;
                if (nStatus & 4) {
                    nResult |= 0x200;
                }
            }
        } else {
            if (pSlot->m_ppBuffers[nCategory] != 0) {
                pSlot->m_ppBuffers[nCategory]->GetStatus(&nStatus);
                if (nStatus & 1) {
                    nResult |= 0x100;
                    if (nStatus & 4) {
                        nResult |= 0x200;
                    }
                } else {
                    if (pSlot->m_nSlotFlags & 0x1000) {
                        nResult |= 0x1000;
                    } else {
                        nResult |= 0x400;
                    }
                }
            }
        }
    }

    return nResult;
}
