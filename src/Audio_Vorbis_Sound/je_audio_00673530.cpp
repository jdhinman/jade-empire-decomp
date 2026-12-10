// Function: je_audio_00673530
// Address:  0x00673530 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:44:57.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00673530
/*
 * Notes:
 * Role/Subsystem:
 * Part of the audio engine's singly linked command queue (`AppendSoundCommandNode` in `Audio_Vorbis_Sound.cpp`). Allocates a new 24-byte `CSoundCommandNode` (`operator new(0x18)` at `0x6b27aa`), appends it to the tail of the global queue rooted at `g_pSoundCommandHead`, initializes its command type and zeroed parameter/link fields, and returns the new node pointer.
 * 
 * Parameters & Key Struct Offsets:
 * - `nCommandType` (`int`, passed in `ebx` via internal static register ABI; `ret`).
 * - `g_pSoundCommandHead` (`0x821b60`, `CSoundCommandNode*`): head pointer of the audio command list.
 * - `CSoundCommandNode` (24 bytes / `0x18`):
 *   - `+0x00` (`m_nCommandType`, `int`): initialized to `nCommandType`.
 *   - `+0x04` (`m_nReserved`, `int`): left for caller initialization.
 *   - `+0x08` (`m_nParam0`, `int`), `+0x0c` (`m_nParam1`, `int`), `+0x10` (`m_nParam2`, `int`): zeroed.
 *   - `+0x14` (`m_pNext`, `CSoundCommandNode*`): zeroed tail link.
 * 
 * Algorithm & Side Effects:
 * 1. If `g_pSoundCommandHead != NULL`, traverses `m_pNext` to the tail node, allocates a 24-byte node into `pCur->m_pNext`, returns `NULL` on OOM, initializes `m_nCommandType` and zeroes `m_pNext`, `m_nParam1`, `m_nParam2`, `m_nParam0`, and returns `pCur->m_pNext`.
 * 2. If `g_pSoundCommandHead == NULL`, allocates directly into `g_pSoundCommandHead`, returns `NULL` on OOM, zeroes the link/parameter fields, stores `m_nCommandType`, and returns `g_pSoundCommandHead`.
 * 
 * Modding & Codegen Notes:
 * Called only from within the sound subsystem TU (`0x673868`, `0x6738a6`), allowing MSVC 7.1 `/O2` to pass `nCommandType` in `ebx` without pushing stack arguments.
 */

struct CSoundCommandNode {
    int m_nCommandType;
    int m_nReserved;
    int m_nParam0;
    int m_nParam1;
    int m_nParam2;
    CSoundCommandNode* m_pNext;
};

static CSoundCommandNode* g_pSoundCommandHead;

static __declspec(noinline) CSoundCommandNode* AppendSoundCommandNode(int nCommandType) {
    CSoundCommandNode* pCur = g_pSoundCommandHead;
    if (pCur != 0) {
        while (pCur->m_pNext != 0) {
            pCur = pCur->m_pNext;
        }
        pCur->m_pNext = new CSoundCommandNode;
        if (pCur->m_pNext == 0) {
            return 0;
        }
        pCur->m_pNext->m_nCommandType = nCommandType;
        pCur->m_pNext->m_pNext = 0;
        pCur->m_pNext->m_nParam1 = 0;
        pCur->m_pNext->m_nParam2 = 0;
        pCur->m_pNext->m_nParam0 = 0;
        return pCur->m_pNext;
    } else {
        g_pSoundCommandHead = new CSoundCommandNode;
        if (g_pSoundCommandHead == 0) {
            return 0;
        }
        g_pSoundCommandHead->m_pNext = 0;
        g_pSoundCommandHead->m_nParam1 = 0;
        g_pSoundCommandHead->m_nParam2 = 0;
        g_pSoundCommandHead->m_nParam0 = 0;
        g_pSoundCommandHead->m_nCommandType = nCommandType;
        return g_pSoundCommandHead;
    }
}

CSoundCommandNode* EnqueueSoundCommand(int nType, int nP1, int nP2) {
    CSoundCommandNode* pNode = AppendSoundCommandNode(nType);
    if (pNode != 0) {
        pNode->m_nParam1 = nP1;
        pNode->m_nParam2 = nP2;
    }
    return pNode;
}
