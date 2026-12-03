// Function: je_anim_004fd590
// Address:  0x004fd590 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:10.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd590
/*
 * Notes:
 * AnimationSkeleton::sub_004fd590 (Animation_Skeleton.cpp, 134 bytes) updates a skeleton instance's playback/override mode using __thiscall ABI (ecx = this, one 32-bit int32_t stack argument 'mode', callee-cleanup ret 0x4). Struct offsets accessed on this: +0x00 (m_bActive, 32-bit boolean flag indicating whether mode 1 is active), +0x0c (m_bNeedsUpdate, set to 1 when resuming from suspension while inactive), +0x1c (m_nTrackCount, checked alongside je_crt_004fbb60(0) before running activation hooks), and +0x24 (m_bSuspended, 32-bit boolean flag indicating whether mode 2 is active). Mode encoding: mode == 1 sets m_bActive = 1 and m_bSuspended = 0; mode == 2 sets m_bActive = 0 and m_bSuspended = 1; any other value (such as 0) clears both flags. State transitions: (1) 0 -> 1 on m_bActive queries this->je_crt_004fbb60(0) || m_nTrackCount != 0, and if nonzero invokes this->je_anim_004fb210(0) followed by this->je_crt_004fcf60(); (2) 1 -> 0 on m_bActive unconditionally calls this->je_anim_004fb210(1) followed by this->je_crt_004fd000(); (3) remaining inactive (m_bActive 0 -> 0) while clearing suspension (m_bSuspended 1 -> 0) sets m_bNeedsUpdate = 1 without calling the enter/exit hooks. Edge cases: repeated calls with the same mode are no-ops; transitioning directly from suspended (2) to active (1) follows the activation path rather than setting m_bNeedsUpdate; unrecognized mode values behave identically to mode 0. Codegen rationale (MSVC .NET 2003 cl.exe 13.10.3077 /O2): writing two separate conditionals (if (mode == 1) newActive = 1; followed by if (mode == 2) m_bSuspended = 1; else m_bSuspended = 0;) makes the compiler jump-thread mode == 1 directly onto the m_bSuspended = 0 store without emitting sete dl, keeping oldSuspended live in edx without spilling to edi. Keeping the post-update transition logic as a flat if / else if / else if chain reproduces the exact block layout, memory compares (cmp [esi+0x1c], eax and cmp [esi+0x24], 0), and duplicated pop esi / ret 0x4 epilogues.
 */

#include "je_common.h"

struct AnimationSkeleton {
    int32_t m_bActive;      // 0x00
    int32_t m_nField04;     // 0x04
    int32_t m_nField08;     // 0x08
    int32_t m_bNeedsUpdate; // 0x0c
    int32_t m_nField10;     // 0x10
    int32_t m_nField14;     // 0x14
    int32_t m_nField18;     // 0x18
    int32_t m_nTrackCount;  // 0x1c
    int32_t m_nField20;     // 0x20
    int32_t m_bSuspended;   // 0x24

    int32_t je_crt_004fbb60(int32_t flag);
    void je_anim_004fb210(int32_t flag);
    void je_crt_004fcf60();
    void je_crt_004fd000();

    void sub_004fd590(int32_t mode);
};

void AnimationSkeleton::sub_004fd590(int32_t mode) {
    int32_t oldSuspended = m_bSuspended;
    int32_t newActive = 0;
    if (mode == 1) {
        newActive = 1;
    }
    if (mode == 2) {
        m_bSuspended = 1;
    } else {
        m_bSuspended = 0;
    }
    int32_t oldActive = m_bActive;
    m_bActive = newActive;

    if (!oldActive && newActive) {
        if (je_crt_004fbb60(0) || m_nTrackCount != 0) {
            je_anim_004fb210(0);
            je_crt_004fcf60();
        }
    } else if (oldActive && !newActive) {
        je_anim_004fb210(1);
        je_crt_004fd000();
    } else if (!newActive && oldSuspended && !m_bSuspended) {
        m_bNeedsUpdate = 1;
    }
}
