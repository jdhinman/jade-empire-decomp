// Function: je_anim_004ec9f0
// Address:  0x004ec9f0 (636 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:38:49.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec9f0
/*
 * Notes:
 * AnimationSkeleton::GetMaxRemainingAnimTime (0x004ec9f0, 636 bytes, Animation_Skeleton.cpp) computes the maximum remaining animation playback duration (including chained follow-up animations) across all active flagged objects attached to nodes in the skeleton's node list (__thiscall, 0 stack args, returns float in st(0), 0x30-byte frame).
 * 
 * Key struct offsets & callees:
 * - AnimationSkeleton+0x550 (NodeList* m_pNodeList): count at +0x00, GetNode(i, 1) at 0x004fc6b0.
 * - Node+0x1b8 (SubObj* m_pSubObj): count at +0x28, GetObjectId(j) at 0x004fba30.
 * - g_pGameApp (0x76c924): +0xa0 ObjectTable* (GetObject 0x004611b0), +0xac AnimManager* (+0x0c AnimBank* with GetNextAnim 0x0044b8c0 and GetAnimName 0x0043f410).
 * - GameObject: HasFlag(8) at 0x004b81f0, +0x358 AnimState* (GetCurrentAnim 0x00440a50), vfn+0xcc GetAnimCtrl(), vfn+0x11c GetSkeletonId().
 * 
 * Algorithm:
 * Initializes fBestTime = -1.0f. For each node and sub-object with HasFlag(8), resolves the animation key via AnimBank::m_entries, queries layer 0xff via GetAnimInfo(), computes (fLength - fCurTime) / fSpeed when fSpeed > 0.0f, then follows GetNextAnim() until -1 accumulating GetAnimDuration(). Updates fBestTime when !(fBestTime > fTime).
 * 
 * Compiler codegen:
 * Caching AnimManager* pMgr = g_pGameApp->m_pAnimManager before the trailing GetNextAnim() call shifts MSVC 7.1's scratch-register round-robin phase by 1, matching eax at L172..L173 and ecx at L175..L176 with 191/191 instructions identical.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t m_id;
    ObjectId();
};

struct AnimRecord {
    uint32_t GetKey();
};

struct AnimSub {
    AnimRecord *FindAnim(int32_t animId);
};

struct AnimData {
    uint8_t pad00[0x0c];
    AnimSub *m_pSub;
};

struct AnimEntry {
    AnimData *m_pData;
    uint8_t pad04[0xb8];
};

struct AnimArray {
    AnimEntry *m_pEntries;
    uint32_t m_nCount;

    AnimData *Get(uint32_t idx) {
        return (idx < m_nCount) ? m_pEntries[idx].m_pData : 0;
    }
};

struct AnimBank {
    uint8_t pad00[0x4c];
    AnimArray m_entries;

    int32_t GetNextAnim(int32_t animId, uint32_t skelId);
};

struct AnimManager {
    uint8_t pad00[0x0c];
    AnimBank *m_pAnimBank;

    uint32_t GetAnimName(int32_t animId, uint32_t skelId);
};

struct AnimLayer {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void GetAnimDuration(uint32_t animKey, float *outDuration, int32_t flags);
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual int32_t GetAnimInfo(uint32_t *animKey, float *outCurTime, float *outLength, int32_t *outUnknown, float *outSpeed);
};

struct AnimController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual AnimLayer *GetLayer(int32_t layerId);
};

struct AnimState {
    int32_t GetCurrentAnim();
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual AnimController *GetAnimCtrl();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual uint32_t GetSkeletonId();

    uint8_t pad04[0x354];
    AnimState *m_pAnimState;

    int32_t HasFlag(int32_t flag);
};

struct ObjectTable {
    GameObject *GetObject(const ObjectId &id);
};

struct GameApp {
    uint8_t pad00[0xa0];
    ObjectTable *m_pObjectTable;
    uint8_t padA4[0x08];
    AnimManager *m_pAnimManager;
};

extern GameApp *g_pGameApp;

struct SubObj {
    uint8_t pad00[0x28];
    int32_t m_nCount;

    ObjectId GetObjectId(int32_t idx);
};

struct Node {
    uint8_t pad00[0x1b8];
    SubObj *m_pSubObj;
};

struct NodeList {
    int32_t m_nCount;

    Node *GetNode(int32_t idx, int32_t flag);
};

struct AnimationSkeleton {
    uint8_t pad00[0x550];
    NodeList *m_pNodeList;

    float GetMaxRemainingAnimTime();
};

float AnimationSkeleton::GetMaxRemainingAnimTime() {
    float fBestTime = -1.0f;
    for (int32_t i = 0; i < m_pNodeList->m_nCount; ++i) {
        Node *pNode = m_pNodeList->GetNode(i, 1);
        if (pNode != 0 && pNode->m_pSubObj != 0) {
            for (int32_t j = 0; j < pNode->m_pSubObj->m_nCount; ++j) {
                ObjectTable *pTable = g_pGameApp->m_pObjectTable;
                GameObject *pObj = pTable->GetObject(pNode->m_pSubObj->GetObjectId(j));
                if (pObj != 0 && pObj->HasFlag(8) != 0) {
                    float fTime = 0.0f;
                    int32_t animId = pObj->m_pAnimState->GetCurrentAnim();
                    uint32_t skelId = pObj->GetSkeletonId();
                    uint32_t animKey;
                    AnimBank *pBank = g_pGameApp->m_pAnimManager->m_pAnimBank;
                    if (skelId < pBank->m_entries.m_nCount && pBank->m_entries.m_pEntries[skelId].m_pData != 0) {
                        AnimSub *pSub = pBank->m_entries.Get(skelId)->m_pSub;
                        animKey = pSub->FindAnim(animId)->GetKey();
                    } else {
                        animKey = 0;
                    }
                    if (pObj->GetAnimCtrl() != 0 && pObj->GetAnimCtrl()->GetLayer(0xff) != 0) {
                        AnimLayer *pLayer = pObj->GetAnimCtrl()->GetLayer(0xff);
                        float fCurTime;
                        float fLength;
                        int32_t unusedOut;
                        float fSpeed;
                        if (pLayer->GetAnimInfo(&animKey, &fCurTime, &fLength, &unusedOut, &fSpeed) != 0) {
                            if (fSpeed > 0.0f) {
                                fTime = (fLength - fCurTime) / fSpeed;
                            } else {
                                fTime = 0.0f;
                            }
                            int32_t nextAnimId = g_pGameApp->m_pAnimManager->m_pAnimBank->GetNextAnim(animId, skelId);
                            while (nextAnimId != -1) {
                                GameApp *pApp = g_pGameApp;
                                animKey = pApp->m_pAnimManager->GetAnimName(nextAnimId, skelId);
                                pLayer->GetAnimDuration(animKey, &fLength, 0);
                                fTime += fLength;
                                AnimManager *pMgr = g_pGameApp->m_pAnimManager;
                                nextAnimId = pMgr->m_pAnimBank->GetNextAnim(nextAnimId, skelId);
                            }
                        }
                    }
                    if (!(fBestTime > fTime)) {
                        fBestTime = fTime;
                    }
                }
            }
        }
    }
    return fBestTime;
}
