// Function: je_game_0044e310
// Address:  0x0044e310 (768 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:08:10.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e310
/*
 * Notes:
 * CConversation::ResolveParticipant resolves a speaker/listener tag index in an active dialogue (cconversation.cpp) to a live CGameObject and binds it to the conversation.
 * 
 * Parameters & Key Fields:
 * - CConversation (this): m_oidDefaultListener (+0x40), m_oidConversationId (+0x44), m_pParticipants (+0x48, 16-byte array with CExoString m_sTag at +0x00 and cached m_oidObject at +0x0c), m_nParticipantCount (+0x4c), m_oidOwner (+0x64).
 * - pOwner (CGameObject*): owner fallback; vtable +0x74 returns CSpatialComponent*, +0x7c returns CConversationComponent* (m_oidConversation at +0x78), +0x94 checks IsActive().
 * - nTagIndex: -1 selects m_oidOwner (returning pOwner if active when unset), -2 selects m_oidDefaultListener, [0, m_nParticipantCount) indexes m_pParticipants; out-of-range logs a warning and returns NULL. bUnused is an unused 3rd stack arg (ret 0xc).
 * 
 * Algorithm & Side Effects:
 * When cached m_oidObject is 0xffffffff, computes vOrigin from pOwner or m_oidOwner, loops FindObjectByTag(tag, nNth, 0) until 0xffffffff, selects the nearest object via Vector3_Length(pos - vOrigin), and caches its ID. Resolves pTarget via CObjectManager; rejects objects already in another live mutual conversation (logging a warning), otherwise clears stale state and binds m_oidConversationId.
 * 
 * Codegen: MSVC 7.1 /G7 tuning; shrink-wraps push ebx to oidTarget==-1, keeps nTagIndex in esi, inlines GetPosition inside the loop, and uses a 3-float CVec3 ctor for exact 0x20-byte frame.
 */

#include "je_common.h"

struct CExoDebug {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMessage);
    void LogWarning(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_nPad00[2];
    CExoDebug* m_pDebug;             // 0x08
};

extern CExoBase* g_pExoBase;

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CVec3 operator-(const CVec3& a, const CVec3& b) {
    return CVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CSpatialComponent {
    uint32_t m_nPad00;
    CVec3 m_vPosition;               // 0x04
};

struct CConversationComponent {
    uint32_t m_nPad00[30];
    uint32_t m_oidConversation;      // 0x78

    void SetConversationId(uint32_t oid);
};

struct CGameObject {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual CSpatialComponent* GetSpatialComponent();           // 0x74 (slot 29)
    virtual void VSlot30();
    virtual CConversationComponent* GetConversationComponent(); // 0x7c (slot 31)
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual int32_t IsActive();                                 // 0x94 (slot 37)

    const CVec3& GetPosition() {
        if (GetSpatialComponent() == NULL) {
            g_pExoBase->m_pDebug->AssertFail(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have a spatial component");
        }
        return GetSpatialComponent()->m_vPosition;
    }

    uint32_t GetConversationPartnerId() {
        if (GetConversationComponent() != NULL) {
            return GetConversationComponent()->m_oidConversation;
        }
        return 0xffffffff;
    }

    void SetConversationPartnerId(uint32_t oid) {
        if (GetConversationComponent() != NULL) {
            GetConversationComponent()->SetConversationId(oid);
        }
    }
};

struct CObjectManager {
    CGameObject* GetGameObjectByPtr(const uint32_t* pOid);
    CGameObject* GetGameObject(uint32_t oid) {
        return GetGameObjectByPtr(&oid);
    }
    uint32_t FindObjectByTag(const CExoString& sTag, uint32_t nNth, int32_t bFlag);
};

struct CGameEngine {
    uint32_t m_nPad00[40];
    CObjectManager* m_pObjectManager; // 0xa0
};

extern CGameEngine* g_pGameEngine;

extern "C" float Vector3_Length(const CVec3* pVec);

struct CConversationParticipant {
    CExoString m_sTag;               // 0x00
    uint32_t m_nPad08;               // 0x08
    uint32_t m_oidObject;            // 0x0c (total size 0x10)
};

struct CConversation {
    uint32_t m_nPad00[16];
    uint32_t m_oidDefaultListener;             // 0x40
    uint32_t m_oidConversationId;              // 0x44
    CConversationParticipant* m_pParticipants; // 0x48
    uint32_t m_nParticipantCount;              // 0x4c
    uint32_t m_nPad50[5];
    uint32_t m_oidOwner;                       // 0x64

    CGameObject* ResolveParticipant(CGameObject* pOwner, int32_t nTagIndex, int32_t bUnused);
};

CGameObject* CConversation::ResolveParticipant(CGameObject* pOwner, int32_t nTagIndex, int32_t bUnused) {
    uint32_t oidTarget = 0xffffffff;

    if (nTagIndex == -1) {
        if (m_oidOwner == 0xffffffff) {
            if (pOwner->IsActive()) {
                return pOwner;
            }
            g_pExoBase->m_pDebug->LogWarning(0x1d9, ".\\cconversation.cpp",
                "Owner of conversation is not active and can not participate");
            return NULL;
        }
        oidTarget = m_oidOwner;
    } else if (nTagIndex == -2) {
        if (m_oidDefaultListener == 0xffffffff) {
            return NULL;
        }
        oidTarget = m_oidDefaultListener;
    } else {
        if ((uint32_t)nTagIndex >= m_nParticipantCount || nTagIndex < 0) {
            g_pExoBase->m_pDebug->LogWarning(0x1f1, ".\\cconversation.cpp",
                "File format error: Tag index of speaker/listener out of range");
            return NULL;
        }
        oidTarget = m_pParticipants[nTagIndex].m_oidObject;
    }

    if (oidTarget == 0xffffffff) {
        float fMinDist = 3.402823466e+38f;
        uint32_t oidBest = 0xffffffff;
        uint32_t nNth = 0;

        CVec3 vOrigin = pOwner->GetPosition();
        if (m_oidOwner != 0xffffffff) {
            uint32_t oidOwnerTmp = m_oidOwner;
            CObjectManager* pOwnerMgr = g_pGameEngine->m_pObjectManager;
            CGameObject* pOwnerObj = pOwnerMgr->GetGameObjectByPtr(&oidOwnerTmp);
            if (pOwnerObj != NULL) {
                vOrigin = pOwnerObj->GetPosition();
            }
        }

        uint32_t oidFound;
        do {
            CObjectManager* pObjMgr = g_pGameEngine->m_pObjectManager;
            oidFound = pObjMgr->FindObjectByTag(m_pParticipants[nTagIndex].m_sTag, nNth, 0);
            uint32_t oidFoundTmp = oidFound;
            CObjectManager* pFoundMgr = g_pGameEngine->m_pObjectManager;
            nNth++;
            CGameObject* pCandidate = pFoundMgr->GetGameObjectByPtr(&oidFoundTmp);
            if (pCandidate != NULL) {
                CVec3 vDelta = pCandidate->GetPosition() - vOrigin;
                float fDist = Vector3_Length(&vDelta);
                if (fDist < fMinDist) {
                    fMinDist = fDist;
                    oidBest = oidFound;
                }
            }
        } while (oidFound != 0xffffffff);

        oidTarget = oidBest;
        m_pParticipants[nTagIndex].m_oidObject = oidBest;
    }

    CGameObject* pTarget = g_pGameEngine->m_pObjectManager->GetGameObject(oidTarget);
    if (pTarget == NULL) {
        return NULL;
    }

    if (pTarget->GetConversationPartnerId() != 0xffffffff &&
        pTarget->GetConversationPartnerId() != m_oidConversationId)
    {
        CGameObject* pOther = g_pGameEngine->m_pObjectManager->GetGameObject(pTarget->GetConversationPartnerId());
        if (pOther != NULL && pOther->GetConversationPartnerId() == pTarget->GetConversationPartnerId()) {
            g_pExoBase->m_pDebug->LogWarning(0x233, ".\\cconversation.cpp",
                "Speaker/listener object is involved in another conversation");
            return NULL;
        }
        pTarget->SetConversationPartnerId(0xffffffff);
    }

    if (pTarget->GetConversationPartnerId() == 0xffffffff) {
        pTarget->SetConversationPartnerId(m_oidConversationId);
    }

    return pTarget;
}
