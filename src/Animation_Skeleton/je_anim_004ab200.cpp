// Function: je_anim_004ab200
// Address:  0x004ab200 (577 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:10:38.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ab200
/*
 * Notes:
 * Purpose: AnimSkeleton::sub_004ab200 (Animation_Skeleton.cpp) updates animation event triggers and target-actor synchronization for an active skeleton instance. First, it inspects four override track IDs (m_pData+0xc8, +0xcc, +0xd0, +0xd4) on the skeleton's SkeletonData (this+0x3cc). If any track ID is valid (!= -1), it binds the skeleton context ID (this+0x28c) on the embedded AnimTrackList (m_pData+0xa0) via je_game_00474930 and queries each track via je_game_00474950; if any override track is active (!= -1), it allocates a 4-byte PendingAction(5) via operator new (generating standard MSVC /EHsc fs:0 SEH unwinding on stack slot [esp+0xc] and EH state [esp+0x18]), stores it and 'this' in global pending-action pointers, and returns early.
 * 
 * Otherwise, it resolves the target object key (this+0x3c4) through the global ObjectManager (g_pAppGlobal+0xa0) via je_game_00461950 and virtual slot +0x18 (GetTargetActor). When a target actor is found, it passes the target's Vector3 position (target+0x44) by value to je_anim_004a8a50. It then re-binds context ID (this+0x28c) on m_trackList and checks standard event slots 0, 1, and 2: slots 0 and 1 dispatch je_anim_004a95f0 with their respective event descriptor strings and global parameters, while slot 2 additionally requires flag bit 0x20 at this+0x4 to be clear and the busy counter at (this+0x1c)->+0x14c to be zero; otherwise nAction is set to -1. Finally, if both target and nAction != -1 are valid, it invokes je_anim_004a8c70(target, nAction).
 * 
 * ABI & Codegen Rationale: MSVC 13.10 (/O2 /Oy /EHsc) uses __thiscall (this in ESI, target in EBX, nAction in EDI). Reading m_nTrack0 into a local variable prevents constant -1 hoisting into EBP (allowing ECX value-reuse across the four comparisons), SkeletonData::FindTrack keeps ECX consistent for the four track queries, local pMgr fixes EDX/EAX ordering before LookupObject, and direct m_trackList.FindEntry(0/1/2) produces add ecx, 0xa0.
 */

#include "je_common.h"

struct PendingAction {
    int m_nType;
    PendingAction(int nType);
};

struct AnimTrackList {
    void SetContext(int nCtx);
    int FindEntry(int nKey);
};

struct SkeletonData {
    uint8_t m_pad0[0xa0];
    AnimTrackList m_trackList;
    uint8_t m_padA1[0xc8 - 0xa0 - sizeof(AnimTrackList)];
    int m_nTrack0;
    int m_nTrack1;
    int m_nTrack2;
    int m_nTrack3;

    int FindTrack(int nKey) { return m_trackList.FindEntry(nKey); }
};

struct TargetActor {
    uint8_t m_pad0[0x44];
    Vector3 m_vPosition;
};

struct BaseObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual TargetActor* GetTargetActor();
};

struct ObjectManager {
    BaseObject* LookupObject(const uint32_t& rKey);
};

struct AppGlobal {
    uint8_t m_pad0[0xa0];
    ObjectManager* m_pObjMgr;
};

struct SubState1C {
    uint8_t m_pad0[0x14c];
    int m_nBusy;
};

extern AppGlobal* g_pAppGlobal;
extern int g_nAnimParam0;
extern int g_nAnimParam1;
extern PendingAction* g_pPendingAction;
extern void* g_pPendingOwner;

class AnimSkeleton {
public:
    uint8_t m_pad0[0x4];
    uint32_t m_nFlags;
    uint8_t m_pad8[0x1c - 0x8];
    SubState1C* m_pSubState;
    uint8_t m_pad20[0x28c - 0x20];
    int m_nContextId;
    uint8_t m_pad290[0x3c4 - 0x290];
    uint32_t m_nTargetKey;
    uint8_t m_pad3c8[0x3cc - 0x3c8];
    SkeletonData* m_pData;

    void UpdatePosition(Vector3 vPos);
    void PlayAnimEvent(const char* szName, int nParam, int nFlag);
    void ApplyTargetAction(TargetActor* pTarget, int nAction);
    void sub_004ab200();
};
void AnimSkeleton::sub_004ab200() {
    int nTrack0 = m_pData->m_nTrack0;
    if (nTrack0 != -1 ||
        m_pData->m_nTrack1 != -1 ||
        m_pData->m_nTrack2 != -1 ||
        m_pData->m_nTrack3 != -1) {
        m_pData->m_trackList.SetContext(m_nContextId);
        if (m_pData->FindTrack(m_pData->m_nTrack0) != -1 ||
            m_pData->FindTrack(m_pData->m_nTrack1) != -1 ||
            m_pData->FindTrack(m_pData->m_nTrack2) != -1 ||
            m_pData->FindTrack(m_pData->m_nTrack3) != -1) {
            g_pPendingAction = new PendingAction(5);
            g_pPendingOwner = this;
            return;
        }
    }

    ObjectManager* pMgr = g_pAppGlobal->m_pObjMgr;
    BaseObject* pObj = pMgr->LookupObject(m_nTargetKey);
    TargetActor* pTarget = pObj ? pObj->GetTargetActor() : 0;
    if (pTarget != 0) {
        UpdatePosition(pTarget->m_vPosition);
    }

    m_pData->m_trackList.SetContext(m_nContextId);
    int nAction;
    if (m_pData->m_trackList.FindEntry(0) != -1) {
        nAction = 0;
        PlayAnimEvent("anim0", g_nAnimParam0, 0);
    } else if (m_pData->m_trackList.FindEntry(1) != -1) {
        nAction = 1;
        PlayAnimEvent("anim1", g_nAnimParam1, 0);
    } else if (m_pData->m_trackList.FindEntry(2) != -1 && (m_nFlags & 0x20) == 0 && m_pSubState->m_nBusy == 0) {
        nAction = 2;
    } else {
        nAction = -1;
    }

    if (pTarget != 0 && nAction != -1) {
        ApplyTargetAction(pTarget, nAction);
    }
}
