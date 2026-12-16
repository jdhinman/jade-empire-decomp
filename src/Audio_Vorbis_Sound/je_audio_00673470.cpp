// Function: je_audio_00673470
// Address:  0x00673470 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:09:00.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00673470
/*
 * Notes:
 * Subsystem & Purpose: AppendCompletedWatch (je_audio_00673470, VA 0x00673470, 122 bytes) is a TU-local singly-linked list tail-insertion helper in SoundAPI.cpp (Audio_Vorbis_Sound subsystem). It allocates a new 24-byte SSoundWatchNode via C++ operator new(0x18) (je_crt_006b27aa), links it to the tail of the global completed/start-watch notification list g_pCompletedWatches (0x00821b64), initializes the handle and zeroed callback/result/next fields, and returns the new node.
 * 
 * Calling Convention & Registers: Because the helper is static with internal linkage and its address is never taken, MSVC .NET 2003 assigns a custom internal register ABI passing hSound (uint32_t) in callee-saved EBX with zero stack arguments (plain ret) and returning SSoundWatchNode* in EAX. ESI holds the traversal cursor pCur, and EDI is zeroed (xor edi, edi) as a reusable NULL constant.
 * 
 * Struct Layout & Callers: SSoundWatchNode (0x18 bytes): +0x00 m_hSound (uint32_t), +0x04 m_nUserData (uint32_t, left for caller), +0x08 m_nResult (uint32_t, zeroed), +0x0c m_pCallback (void*, zeroed), +0x10 m_pCallbackData (void*, zeroed), +0x14 m_pNext (SSoundWatchNode*, zeroed). Called by SoundAPI_UpdateSoundWatches (je_audio_006735f0), RegisterSoundCallback (je_audio_006737c0), and je_audio_00674d50 while holding the watch-list critical section. Twin helper je_audio_00673530 operates identically on g_pSoundWatches.
 * 
 * Edge Cases & Invariants: Handles both an empty list (assigning directly to g_pCompletedWatches) and non-empty lists (walking m_pNext to the tail). Returns NULL immediately if operator new returns NULL without dereferencing it; m_nUserData (+0x04) is intentionally left uninitialized for the caller to populate.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, using C++ `new SSoundWatchNode` (rather than an extern C malloc wrapper) with a file-static head pointer g_pCompletedWatches and a same-TU caller causes VC7.1 to both infer the EBX custom register ABI and hoist the address calculation `lea eax, [esi+0x14]` between `cmp [esi+0x14], edi` and `je`/`jne` in the tail-traversal loop, matching all 50 instructions 100%.
 */

struct SSoundWatchNode {
    unsigned int m_hSound;
    unsigned int m_nUserData;
    unsigned int m_nResult;
    void* m_pCallback;
    void* m_pCallbackData;
    SSoundWatchNode* m_pNext;
};

static SSoundWatchNode* g_pCompletedWatches;

static __declspec(noinline) SSoundWatchNode* AppendCompletedWatch(unsigned int hSound) {
    SSoundWatchNode* pCur = g_pCompletedWatches;
    if (pCur != 0) {
        while (pCur->m_pNext != 0) {
            pCur = pCur->m_pNext;
        }
        pCur->m_pNext = new SSoundWatchNode;
        if (pCur->m_pNext == 0) {
            return 0;
        }
        pCur->m_pNext->m_hSound = hSound;
        pCur->m_pNext->m_pNext = 0;
        pCur->m_pNext->m_pCallback = 0;
        pCur->m_pNext->m_pCallbackData = 0;
        pCur->m_pNext->m_nResult = 0;
        return pCur->m_pNext;
    } else {
        g_pCompletedWatches = new SSoundWatchNode;
        if (g_pCompletedWatches == 0) {
            return 0;
        }
        g_pCompletedWatches->m_pNext = 0;
        g_pCompletedWatches->m_pCallback = 0;
        g_pCompletedWatches->m_pCallbackData = 0;
        g_pCompletedWatches->m_nResult = 0;
        g_pCompletedWatches->m_hSound = hSound;
        return g_pCompletedWatches;
    }
}

SSoundWatchNode* QueueCompletedSoundWatch(unsigned int hSound, void* pCallback, void* pCallbackData) {
    SSoundWatchNode* pNode = AppendCompletedWatch(hSound);
    if (pNode != 0) {
        pNode->m_pCallback = pCallback;
        pNode->m_pCallbackData = pCallbackData;
    }
    return pNode;
}
