// Function: je_audio_006737c0
// Address:  0x006737c0 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:15:45.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006737c0
/*
 * Notes:
 * RegisterSoundCallback (Audio_Vorbis_Sound.cpp, 0x006737c0, 290 bytes) registers a completion or playback-start callback (with user data pointer) for an active audio channel handle under the audio subsystem critical section.
 * 
 * Parameters & Key Structures:
 * - hSound (uint32_t): packed sound handle encoding type (bits 28..31), channel-bank flags (bits 16..27), and slot index (bits 0..15); 0xFFFFFFFF indicates an invalid handle.
 * - bOnStart (int32_t): 0 registers an end-of-sound callback on g_pEndCallbackHead; non-zero registers a start/stream callback on g_pStartCallbackHead (or defers it on the channel struct).
 * - pCallback, pUserData (void*): callback function pointer and opaque context pointer.
 * - SSoundChannel offsets: m_bActive (+0x00), m_nFlags (+0x04; bit 0x04 marks deferred-capable streaming channels), m_hDeferredSound (+0x328), m_bHasDeferredCallback (+0x32C), m_pDeferredCallback (+0x334), m_pDeferredUserData (+0x338).
 * 
 * Algorithm & Thread Safety:
 * Rejects invalid handle 0xFFFFFFFF, resolves SSoundChannel* via LookupSoundChannel, and verifies channel activity when g_nAudioMode != 1. Acquires g_AudioCriticalSection via EnterCriticalSection. For non-0x0F sound types: if !bOnStart appends an SSoundCallbackNode to the end-callback list; else if (m_nFlags & 0x04) and g_nAudioMode != 1 stores the deferred callback fields directly on the channel; otherwise appends a node to the start-callback list. Releases g_AudioCriticalSection via LeaveCriticalSection and returns true if registration succeeded.
 * 
 * Compiler Codegen Notes:
 * Defining LookupSoundChannel (3-bank 0x328/0x340/0x328 channel table lookup), AppendEndCallbackNode, and AppendStartCallbackNode as static __declspec(noinline) same-TU helpers reproduces MSVC 7.1's custom register ABIs (ecx/eax/edx/stack and ebx) with exact right-to-left argument scheduling across all 91 instructions.
 */

#include "je_common.h"

struct SSoundChannel {
    uint32_t m_bActive;
    uint32_t m_nFlags;
    uint8_t m_pad08[0x320];
    uint32_t m_hDeferredSound;
    uint8_t m_bHasDeferredCallback;
    uint8_t m_pad32D[0x07];
    void* m_pDeferredCallback;
    void* m_pDeferredUserData;
};

struct SSoundCallbackNode {
    uint32_t m_hSound;
    SSoundChannel* m_pChannel;
    uint32_t m_nState;
    void* m_pCallback;
    void* m_pUserData;
    SSoundCallbackNode* m_pNext;
};

struct SCriticalSection {
    uint32_t m_aOpaque[6];
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(SCriticalSection* pCS);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(SCriticalSection* pCS);
}

struct SSmallChannel {
    uint8_t m_aData[0x328];
};

struct SLargeChannel {
    uint8_t m_aData[0x340];
};

extern uint32_t g_nAudioMode;
extern SCriticalSection g_AudioCriticalSection;
extern SSmallChannel g_aSfxChannels[256];
extern SLargeChannel g_aStreamChannels[256];
extern SSmallChannel g_aVoiceChannels[256];
extern SSoundCallbackNode* g_pEndCallbackHead;
extern SSoundCallbackNode* g_pStartCallbackHead;

static __declspec(noinline) SSoundChannel* LookupSoundChannel(uint32_t hSound, int32_t* pOutFlags, int32_t* pOutType, int32_t* pOutIndex) {
    if (hSound == 0xFFFFFFFF || hSound == 0xFEEEFEEE) {
        return 0;
    }
    *pOutType = hSound >> 28;
    *pOutFlags = (hSound >> 16) & 0xFFF;
    *pOutIndex = hSound & 0xFFFF;
    if (*pOutType > 8 && *pOutType != 0x0F) {
        return 0;
    }
    if ((*pOutFlags & 1) && (*pOutIndex < 256)) {
        return (SSoundChannel*)&g_aSfxChannels[*pOutIndex];
    }
    if ((*pOutFlags & 4) && (*pOutIndex < 256)) {
        return (SSoundChannel*)&g_aStreamChannels[*pOutIndex];
    }
    if ((*pOutFlags & 2) && (*pOutIndex < 256)) {
        return (SSoundChannel*)&g_aVoiceChannels[*pOutIndex];
    }
    return 0;
}

static __declspec(noinline) SSoundCallbackNode* AppendEndCallbackNode(uint32_t hSound) {
    SSoundCallbackNode* pNode = g_pEndCallbackHead;
    if (pNode) {
        while (pNode->m_pNext) {
            pNode = pNode->m_pNext;
        }
        pNode->m_pNext = new SSoundCallbackNode;
        if (!pNode->m_pNext) {
            return 0;
        }
        pNode->m_pNext->m_hSound = hSound;
        pNode->m_pNext->m_pNext = 0;
        pNode->m_pNext->m_pCallback = 0;
        pNode->m_pNext->m_pUserData = 0;
        pNode->m_pNext->m_nState = 0;
        return pNode->m_pNext;
    }
    g_pEndCallbackHead = new SSoundCallbackNode;
    if (!g_pEndCallbackHead) {
        return 0;
    }
    g_pEndCallbackHead->m_hSound = hSound;
    g_pEndCallbackHead->m_pNext = 0;
    g_pEndCallbackHead->m_pCallback = 0;
    g_pEndCallbackHead->m_pUserData = 0;
    g_pEndCallbackHead->m_nState = 0;
    return g_pEndCallbackHead;
}

static __declspec(noinline) SSoundCallbackNode* AppendStartCallbackNode(uint32_t hSound) {
    SSoundCallbackNode* pNode = g_pStartCallbackHead;
    if (pNode) {
        while (pNode->m_pNext) {
            pNode = pNode->m_pNext;
        }
        pNode->m_pNext = new SSoundCallbackNode;
        if (!pNode->m_pNext) {
            return 0;
        }
        pNode->m_pNext->m_hSound = hSound;
        pNode->m_pNext->m_pNext = 0;
        pNode->m_pNext->m_pCallback = 0;
        pNode->m_pNext->m_pUserData = 0;
        pNode->m_pNext->m_nState = 0;
        return pNode->m_pNext;
    }
    g_pStartCallbackHead = new SSoundCallbackNode;
    if (!g_pStartCallbackHead) {
        return 0;
    }
    g_pStartCallbackHead->m_hSound = hSound;
    g_pStartCallbackHead->m_pNext = 0;
    g_pStartCallbackHead->m_pCallback = 0;
    g_pStartCallbackHead->m_pUserData = 0;
    g_pStartCallbackHead->m_nState = 0;
    return g_pStartCallbackHead;
}

bool __cdecl RegisterSoundCallback(uint32_t hSound, int32_t bOnStart, void* pCallback, void* pUserData) {
    int32_t nIndex = 0;
    int32_t nFlags = 0;
    int32_t nType = 0;
    bool bResult = false;

    if (hSound == 0xFFFFFFFF) {
        return false;
    }

    SSoundChannel* pChannel = LookupSoundChannel(hSound, &nFlags, &nType, &nIndex);
    if (!pChannel) {
        return false;
    }
    if (g_nAudioMode != 1 && !pChannel->m_bActive) {
        return false;
    }

    EnterCriticalSection(&g_AudioCriticalSection);
    if (nType != 0x0F) {
        if (!bOnStart) {
            SSoundCallbackNode* pNode = AppendEndCallbackNode(hSound);
            if (pNode) {
                pNode->m_pCallback = pCallback;
                pNode->m_pUserData = pUserData;
                pNode->m_pChannel = pChannel;
                pNode->m_nState = 0;
                bResult = true;
            }
        } else if (pChannel->m_nFlags & 0x04) {
            if (g_nAudioMode == 1) {
                SSoundCallbackNode* pNode = AppendStartCallbackNode(hSound);
                if (pNode) {
                    pNode->m_pCallback = pCallback;
                    pNode->m_pUserData = pUserData;
                    pNode->m_pChannel = pChannel;
                    pNode->m_nState = 0;
                    bResult = true;
                }
            } else {
                pChannel->m_bHasDeferredCallback = 1;
                pChannel->m_hDeferredSound = hSound;
                pChannel->m_pDeferredCallback = pCallback;
                pChannel->m_pDeferredUserData = pUserData;
                bResult = true;
            }
        } else {
            SSoundCallbackNode* pNode = AppendStartCallbackNode(hSound);
            if (pNode) {
                pNode->m_pCallback = pCallback;
                pNode->m_pUserData = pUserData;
                pNode->m_pChannel = pChannel;
                pNode->m_nState = 0;
                bResult = true;
            }
        }
    }
    LeaveCriticalSection(&g_AudioCriticalSection);
    return bResult;
}
