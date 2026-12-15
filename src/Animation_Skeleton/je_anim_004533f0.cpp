// Function: je_anim_004533f0
// Address:  0x004533f0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:02:26.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004533f0
/*
 * Notes:
 * CSkeletonAnimator::EvaluateSkeleton (Animation_Skeleton.cpp, __thiscall, ECX=this, 1 stack arg, ret 0x4) is a guarded wrapper that delegates skeletal animation evaluation to EvaluateSkeletonInternal when animation configuration enables it.
 * 
 * Layout & Globals:
 * - g_pAppManager (ds:0x0076C924): global application manager singleton pointer.
 * - g_pAppManager+0xA0 (CAnimationConfig* m_pAnimConfig): animation subsystem configuration/state object.
 * - m_pAnimConfig+0x1EC (uint32_t m_nEnabledCount): unsigned 32-bit gate/count value checked against 0.
 * - nParam (int32_t, [esp+0x04]): parameter forwarded unchanged on the stack to EvaluateSkeletonInternal.
 * - Return value (int32_t in EAX): 0 when m_nEnabledCount == 0; otherwise the return value of EvaluateSkeletonInternal(nParam).
 * 
 * Algorithm & Codegen Notes:
 * Loads g_pAppManager->m_pAnimConfig->m_nEnabledCount and compares it unsigned against 0 (cmp DWORD PTR [edx+0x1ec], 0; ja). Using an early-return guard (if (m_nEnabledCount <= 0) return 0;) causes MSVC 7.1 (/O2) to emit ja to the tail-call jmp EvaluateSkeletonInternal with ECX and the single stack argument left intact, and fall through to xor eax, eax; ret 0x4.
 */

#include "je_common.h"

struct CAnimationConfig
{
    uint8_t  m_pad00[0x1EC]; // 0x000 .. 0x1EB
    uint32_t m_nEnabledCount; // 0x1EC
};

struct CAppManager
{
    uint8_t           m_pad00[0xA0]; // 0x00 .. 0x9F
    CAnimationConfig* m_pAnimConfig; // 0xA0
};

extern CAppManager* g_pAppManager;

class CSkeletonAnimator
{
public:
    int32_t EvaluateSkeletonInternal(int32_t nParam);
    int32_t EvaluateSkeleton(int32_t nParam);
};

int32_t CSkeletonAnimator::EvaluateSkeleton(int32_t nParam)
{
    if (g_pAppManager->m_pAnimConfig->m_nEnabledCount <= 0)
    {
        return 0;
    }
    return EvaluateSkeletonInternal(nParam);
}
