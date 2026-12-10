// Function: je_anim_004ff370
// Address:  0x004ff370 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:39:58.278Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff370
/*
 * Notes:
 * Subsystem: Character skeleton animation playback (Animation_Skeleton / CSkeletonController).
 * Role: CSkeletonController::PlayAnimById(int nAnimId, float fSpeed, int nBlendParam, int nFlags) resolves an animation ID to its string name, scales the requested playback speed by a global per-animation speed multiplier, and starts playback on the attached CAnimPlayer.
 * Parameters and struct layout:
 * - this (ecx): CSkeletonController with virtual ResolveAnimName(int) at vtable +0x28 and m_pAnimPlayer (+0x40).
 * - nAnimId ([esp+0x04]), fSpeed ([esp+0x08]), nBlendParam ([esp+0x0C]), nFlags ([esp+0x10]).
 * - Global g_pAnimRulesManager (+0x18 embedded CAnimSpeedTable::GetSpeedMultiplier(unsigned short, int)).
 * - CAnimPlayer::PlayAnimation(const char*, float, int, int, float, int) at vtable +0x18.
 * Algorithm and side effects:
 * Returns 0 immediately if m_pAnimPlayer is null. Otherwise resolves sAnimName = ResolveAnimName(nAnimId), scales fSpeed by g_pAnimRulesManager->m_speedTable.GetSpeedMultiplier((unsigned short)nAnimId, 0), and if sAnimName is non-null calls m_pAnimPlayer->PlayAnimation(sAnimName, fSpeed, nBlendParam, nFlags, -1.0f, 0), returning 1 on success and 0 otherwise.
 * Modding hooks and codegen details:
 * Modders adjusting animation playback speed scaling can edit the speed table queried via g_pAnimRulesManager+0x18. MSVC 7.1 zero-extends nAnimId with movzx ecx, bx, reuses the fSpeed stack slot via fmul/fstp [esp+0x14], and pushes literal -1.0f (0xBF800000) for default duration.
 */

#include "je_common.h"

class CAnimSpeedTable {
public:
    float GetSpeedMultiplier(int nAnimId, int nParam);
};

class CAnimRulesManager {
public:
    unsigned char m_pad00[0x18];
    CAnimSpeedTable m_speedTable;
};

extern CAnimRulesManager* g_pAnimRulesManager;

class CAnimPlayer {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual int PlayAnimation(const char* sAnimName, float fSpeed, int nBlendParam, int nFlags, float fDuration, int nReserved);
};

class CSkeletonController {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual const char* ResolveAnimName(int nAnimId);

    unsigned char m_pad04[0x3c];
    CAnimPlayer* m_pAnimPlayer;

    int PlayAnimById(int nAnimId, float fSpeed, int nBlendParam, int nFlags);
};

int CSkeletonController::PlayAnimById(int nAnimId, float fSpeed, int nBlendParam, int nFlags) {
    if (m_pAnimPlayer == 0) {
        return 0;
    }
    const char* sAnimName = ResolveAnimName(nAnimId);
    fSpeed = g_pAnimRulesManager->m_speedTable.GetSpeedMultiplier((unsigned short)nAnimId, 0) * fSpeed;
    if (sAnimName != 0) {
        if (m_pAnimPlayer->PlayAnimation(sAnimName, fSpeed, nBlendParam, nFlags, -1.0f, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
