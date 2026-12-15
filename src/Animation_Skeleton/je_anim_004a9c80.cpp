// Function: je_anim_004a9c80
// Address:  0x004a9c80 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:25:03.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a9c80
/*
 * Notes:
 * OnAnimationEvent is a __cdecl animation event callback in the BioWare Aurora Engine skeleton/animation subsystem (Animation_Skeleton.cpp) that transitions a skeleton back to its automatic idle animation when a tracked animation finishes.
 * 
 * Parameters & key layout:
 * - nEventType (int): event type code (unused in this handler).
 * - szEventName (const char*): event string, expected to have the 4-byte prefix "done" followed by the animation name (e.g., "done<animname>").
 * - pSkeleton (CAnimSkeleton*): target skeleton/model instance; m_nCurrentAnimId is at +0x28C, and m_pAnimTable is at +0x3CC (containing embedded CAnimNameTable m_aNames at +0xA0).
 * 
 * Algorithm & side effects:
 * 1. Copies szEventName + 4 into a 32-byte stack buffer via _snprintf(szAnimName, 32, "%s", szEventName + 4), null-terminates szAnimName[31], and uppercases it in place via _strupr().
 * 2. Validates pSkeleton != 0 and checks strncmp(szEventName, "done", 4) == 0.
 * 3. Looks up the uppercase animation name in pSkeleton->m_pAnimTable->m_aNames.FindAnim(szAnimName).
 * 4. If the returned animation ID is valid (!= -1), checks IsLooping(nAnimId) (bool return tested via test al, al) and verifies nAnimId == pSkeleton->m_nCurrentAnimId.
 * 5. If all checks pass, invokes pSkeleton->PlayAnimation("auto", g_nDefaultAnimFlags, 0) to resume automatic animation selection.
 * 
 * Codegen notes: Compiled with MSVC 7.1 /O2 /GS. Using the true void return type (instead of a spurious char* return) frees eax across the nAnimId == -1 exit branch so MSVC emits mov edi, eax; cmp edi, -1; push edi verbatim across all 56 instructions.
 */

#include <stdio.h>
#include <string.h>

extern int g_nDefaultAnimFlags;

struct CAnimNameTable {
    int FindAnim(const char* szName);
    bool IsLooping(int nAnimId);
};

struct CAnimTable {
    char m_aPad0[0xa0];
    CAnimNameTable m_aNames;
    CAnimNameTable* GetNames() { return &m_aNames; }
};

struct CAnimSkeleton {
    char m_aPad0[0x28c];
    int m_nCurrentAnimId;
    char m_aPad1[0x3cc - 0x290];
    CAnimTable* m_pAnimTable;

    CAnimTable* GetAnimTable() { return m_pAnimTable; }
    void PlayAnimation(const char* szAnim, int nFlags, int nBlend);
};

void __cdecl OnAnimationEvent(int nEventType, const char* szEventName, CAnimSkeleton* pSkeleton)
{
    char szAnimName[32];
    _snprintf(szAnimName, 32, "%s", szEventName + 4);
    szAnimName[31] = 0;
    _strupr(szAnimName);

    if (pSkeleton != 0) {
        if (strncmp(szEventName, "done", 4) == 0) {
            int nAnimId = pSkeleton->m_pAnimTable->m_aNames.FindAnim(szAnimName);
            if (nAnimId != -1) {
                if (pSkeleton->m_pAnimTable->m_aNames.IsLooping(nAnimId) && nAnimId == pSkeleton->m_nCurrentAnimId) {
                    pSkeleton->PlayAnimation("auto", g_nDefaultAnimFlags, 0);
                }
            }
        }
    }
}
