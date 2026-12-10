// Function: je_crt_0066ce90
// Address:  0x0066ce90 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:19:28.660Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066ce90
/*
 * Notes:
 * CSoundChannelPool::AcquireChannelSlot locates and prepares an available channel pointer slot from the audio subsystem's 128-slot channel pool (`CSoundChannel* m_apChannels[128]` at offset +0x04, guarded by the `m_bInitialized` flag at offset +0x260). If the pool is uninitialized, it returns null immediately.
 * 
 * Allocation proceeds in three linear passes over all 128 slots:
 * 1. Empty-slot pass: returns the first `&m_apChannels[i]` that is null, clearing the global pool-exhaustion flag (`g_bAudioPoolExhausted`, 0x007ef297) to 0.
 * 2. Orphaned-channel pass: marks `g_bAudioPoolExhausted = 1` and searches for a channel whose handle (`+0x20`) or nested voice info (`+0x08`) is null while its flag word (`+0x04`) is zero. On match, it nulls `m_pHandle`, calls `ReleaseVoice(1)` (0x006767f0), and returns `&m_apChannels[i]`.
 * 3. Inactive-voice reclamation pass: finds a channel with a valid handle and voice info whose low-level voice state (`AudioQueryVoiceState(m_nVoiceHandle)` at 0x00674550, reading handle at `+0x0c`) has neither bit 0x0100 nor 0x1000 set (`test ah, 0x11`). If virtual `CanReuseChannel()` (vtable +0x24) succeeds, it checks `m_nFlags` or virtual `IsRegistered()` (vtable +0x20), detaching from `g_pSoundManager` (0x0076c92c via 0x0066c990) if active, then calls `ReleaseVoice(1)` and returns the slot. Otherwise it deletes the channel via its scalar deleting destructor (vtable +0x14), nulls the slot, and returns `&m_apChannels[i]`.
 * 
 * If all 128 slots remain active, it returns null. Under MSVC 7.1 `/O2`, caching `this` in `ebp` and `&m_apChannels[0]` in `edi` shrinks register saves across the three passes (`push edi` before pass 1, `push esi` before pass 2) and reproduces all 105 instructions identically.
 */

#include "je_common.h"

struct CSoundVoiceInfo {
    uint32_t m_pad00[3];
    uint32_t m_nVoiceHandle;
};

struct CSoundHandle {
    uint32_t m_pad00[2];
    CSoundVoiceInfo* m_pVoiceInfo;
};

class CSoundChannel {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual ~CSoundChannel() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual int32_t IsRegistered() { return 0; }
    virtual int32_t CanReuseChannel() { return 0; }

    int32_t m_nFlags;
    uint8_t m_pad08[0x18];
    CSoundHandle* m_pHandle;

    void ReleaseVoice(int32_t bStop);
};

class CSoundManager {
public:
    void DetachChannel(CSoundChannel* pChannel);
};

extern CSoundManager* g_pSoundManager;
extern uint8_t g_bAudioPoolExhausted;
extern "C" uint32_t __cdecl AudioQueryVoiceState(uint32_t nVoiceHandle);

class CSoundChannelPool {
public:
    uint32_t m_nField00;
    CSoundChannel* m_apChannels[128];
    uint8_t m_pad204[0x5C];
    int32_t m_bInitialized;

    CSoundChannel** AcquireChannelSlot();
};

CSoundChannel** CSoundChannelPool::AcquireChannelSlot() {
    if (!m_bInitialized) {
        return 0;
    }

    for (int32_t i = 0; i < 128; ++i) {
        if (!m_apChannels[i]) {
            g_bAudioPoolExhausted = 0;
            return &m_apChannels[i];
        }
    }

    g_bAudioPoolExhausted = 1;

    for (int32_t i = 0; i < 128; ++i) {
        if ((!m_apChannels[i]->m_pHandle || !m_apChannels[i]->m_pHandle->m_pVoiceInfo) &&
            !m_apChannels[i]->m_nFlags) {
            m_apChannels[i]->m_pHandle = 0;
            m_apChannels[i]->ReleaseVoice(1);
            return &m_apChannels[i];
        }
    }

    for (int32_t i = 0; i < 128; ++i) {
        if (m_apChannels[i]->m_pHandle &&
            m_apChannels[i]->m_pHandle->m_pVoiceInfo &&
            (AudioQueryVoiceState(m_apChannels[i]->m_pHandle->m_pVoiceInfo->m_nVoiceHandle) & 0x1100) == 0) {
            if (m_apChannels[i]->CanReuseChannel()) {
                if (m_apChannels[i]->m_nFlags || m_apChannels[i]->IsRegistered()) {
                    g_pSoundManager->DetachChannel(m_apChannels[i]);
                }
                m_apChannels[i]->ReleaseVoice(1);
                return &m_apChannels[i];
            }
            if (m_apChannels[i]) {
                delete m_apChannels[i];
            }
            m_apChannels[i] = 0;
            return &m_apChannels[i];
        }
    }

    return 0;
}
