// Function: je_crt_004eef00
// Address:  0x004eef00 (2029 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T20:51:14.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eef00
/*
 * Notes:
 * CPlayerCreature::SpawnHenchman puts the follower in a given slot (0-12) into the world. It refuses when the slot is out of range, when the slot is not available for the requested mode, or when a henchman is already active and the flag at +0x1170 is set, unless the force argument is given. It reuses an existing object with the slot's tag, rejecting static ones with a logged error and clearing the inactive bit, or creates one from the slot's resource. With an anchor object, the spawn point is the anchor position moved 2 units against its facing; for the player anchor the vector returned by the camera is used instead, and for a non-creature anchor its exact position and facing. If the optional line-of-sight test fails, the offset is reduced to 0.5. The final position is the nearest point the pathfinder finds within 20 units. It then sets position and facing, marks the active henchman, plays a visual effect unless told to skip it, records the object id and mode in the slot, updates the party UI, and applies any appearance override. The creation path uses the new object before checking it for null, as the original does. Names are inferred.
 */

#include <stddef.h>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-() const {
        return CVector(-x, -y, -z);
    }
};

CVector NormalizeVector(const CVector& v);
CVector operator*(const CVector& v, float s);
CVector operator+(const CVector& a, const CVector& b);
CVector operator-(const CVector& a, const CVector& b);

extern uint32_t g_nInvalidObjectIdVal;

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(uint32_t nId) : m_nId(nId) {}
    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
    void SetBit(const uint32_t& nMask, int bVal) {
        if (m_nId == g_nInvalidObjectIdVal) {
            m_nId = 0;
        }
        if (bVal) {
            m_nId |= nMask;
        } else {
            m_nId &= ~nMask;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* sStr);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    const char* CStr() const;
    int operator==(const char* sStr) const;
};

struct CResRef {
    uint32_t m_nData[4];

    CResRef(const char* sName);
    CResRef(const CResRef& rhs);
};

struct CLogWriter {
    void LogError(int nLine, const char* sFile, const char* sMsg);
};

struct CLogManager {
    int m_nPad00[2];
    CLogWriter* m_pWriter;
};

extern CLogManager* g_pLogMgr;
extern uint32_t g_nStaticObjectMask;
extern uint32_t g_nInactiveObjectMask;
extern CObjectId g_InvalidObjectId;

struct CTransform {
    int m_nPad00;
    CVector m_vPos;
    CVector m_vFacing;

    const CVector& GetPosition() const { return m_vPos; }
    const CVector& GetFacing() const { return m_vFacing; }
};

class CCamera {
public:
    virtual ~CCamera();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CVector GetLookAt();
};

class CPathfindInfo {
public:
    int m_nPad00[24];
    int m_nField60;
    int m_nPad64[2];

    CPathfindInfo();
};

class CArea {
public:
    int TestLineOfSight(const CVector* pStart, const CVector* pEnd, float* pRadius, float fStep, int bFlag1, CObjectId ignoreId, int bFlag2);
    int FindNearestPoint(CVector vStart, float fMaxDist, CVector* pRefPos, int nArg4, CVector* pOutPos, CPathfindInfo* pInfo, int bFlag1, int bFlag2, int bFlag3);
};

class CGameObject;

class CAreaManager {
public:
    int m_nPad00[73];
    CCamera* m_pCamera;

    uint32_t FindObjectByTag(const CExoString* pTag, int nNth, int bFlag);
    CGameObject* GetObjectById(const CObjectId& id);
    CGameObject* CreateObject(CResRef resRef, int nObjType);
    CArea* GetCurrentArea();
};

class CEventManager {
public:
    void ClearObjectEvents(const CObjectId* pId);
};

struct CAppManager {
    int m_nPad00[40];
    CAreaManager* m_pAreaMgr;
    int m_nPadA4;
    CEventManager* m_pEventMgr;

    CAreaManager* GetAreaMgr() { return m_pAreaMgr; }
    CEventManager* GetEventMgr() { return m_pEventMgr; }
};

extern CAppManager* g_pApp;

class CAnimController {
public:
    virtual ~CAnimController();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* sName, float fSpeed, int bLoop, int nArg4, float fDuration, int bArg6);
};

class CCreatureAppearance {
public:
    virtual ~CCreatureAppearance();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAnimController* GetAnimController(int nMask);
};

class CCreatureAI {
public:
    void OnSpawn();
};

class CVfxManager {
public:
    void ApplyVfx(int nVfxId, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, const CExoString& sBone1, const CExoString& sBone2, const CVector& vOffset);
};

class CSubController {
public:
    void Reset(int nVal);
};

class CCreature {
public:
    virtual ~CCreature();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* GetCreature();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsPlayer();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void SetPosition(const CVector* pPos, int bFlag);
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CTransform* GetTransform();
    virtual void VFunc78();
    virtual CCreatureAI* GetAI();
    virtual void VFunc80();
    virtual CVfxManager* GetVfxManager();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int IsInArea();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void OnAreaEntered();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CCreatureAppearance* GetAppearance();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetRadius();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void SetAppearance(int nAppearanceId, int nArg2);

    uint32_t m_nFlags;
    CObjectId m_ObjectId;
    int m_nPad0C[411];
    CSubController m_Sub678;

    void SetFacing(const CVector* pFacing);
    void ClearAnimation(int bFlag);
    void SetSpecialFlag(int bVal);
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* GetCreature();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsPlayer();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CTransform* GetTransform();

    uint32_t m_nFlags;
    CObjectId m_ObjectId;
    int m_nPad0C[5];
    CExoString m_sTag;
};

struct CHenchmanEntry {
    CExoString m_sTag;
    int m_nPad0C;
    int m_bAvailable[12];
    uint32_t m_nObjectId;
    int m_nPad44[7];
    uint8_t m_nSpawnMode;
    uint8_t m_nPad61[3];
    int m_nPad64[9];
    int m_nAppearanceOverride;

    int IsAvailable(int nMode) const { return m_bAvailable[nMode]; }
};

class CPlayerCreature {
public:
    virtual ~CPlayerCreature();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetRadius();

    int m_nPad04[255];
    CVector m_vField400;
    int m_nPad40C[270];
    uint16_t m_nPad844;
    uint8_t m_nFlag846;
    uint8_t m_nPad847;
    int m_nPad848[120];
    CHenchmanEntry m_Henchmen[13];
    uint8_t m_nActiveHenchman;
    uint8_t m_nPad1145[3];
    int m_nPad1148[10];
    int m_bFlag1170;

    CExoString GetHenchmanResRef(int nSlot);
    CArea* GetArea();
    uint8_t GetFlag846() const { return m_nFlag846; }
    int GetFlag1170() const { return m_bFlag1170; }
    void UpdateHenchmanState(int nSlot, int nFlag, int nArg3);
    void UpdatePartyUI();
    int SpawnHenchman(int nSlot, int nMode, CVector* pSpawnPos, CVector* pFacing, int bCheckLOS, CObjectId anchorId, int bSkipVfx, int bForceSpawn);
};

int CPlayerCreature::SpawnHenchman(int nSlot, int nMode, CVector* pSpawnPos, CVector* pFacing, int bCheckLOS, CObjectId anchorId, int bSkipVfx, int bForceSpawn) {
    CExoString sResRef;
    CVector vOutPos(0.0f, 0.0f, 0.0f);

    if (nSlot < 0 || nSlot >= 13 || (m_nActiveHenchman != 0xff && GetFlag1170() != 0 && bForceSpawn == 0) || m_Henchmen[nSlot].IsAvailable(nMode) == 0) {
        return 0;
    }

    sResRef = GetHenchmanResRef(nSlot);

    CGameObject* pObj;
    {
        CExoString sTag(m_Henchmen[nSlot].m_sTag.CStr());
        pObj = g_pApp->GetAreaMgr()->GetObjectById(CObjectId(g_pApp->GetAreaMgr()->FindObjectByTag(&sTag, 0, 0)));
    }
    CCreature* pHenchman;

    if (pObj != 0) {
        if (pObj->m_ObjectId.m_nId & g_nStaticObjectMask) {
            g_pLogMgr->m_pWriter->LogError(0x17b0, ".\\cplayercreature.cpp", "GetHenchmanObject: Trying to use a static creature with reserved henchman tag! Henchman should only be dynamic!");
            return 0;
        }
        pHenchman = pObj->GetCreature();
        if (pHenchman->m_ObjectId.m_nId & g_nInactiveObjectMask) {
            pHenchman->m_ObjectId.SetBit(g_nInactiveObjectMask, 0);
        }
    } else {
        pObj = g_pApp->GetAreaMgr()->CreateObject(CResRef(sResRef.CStr()), 2);
        {
            CExoString sTag2(m_Henchmen[nSlot].m_sTag.CStr());
            pObj->m_sTag = sTag2;
        }
        if (pObj == 0) {
            return 0;
        }
        pHenchman = pObj->GetCreature();
    }

    if (pHenchman == 0) {
        return 0;
    }

    CGameObject* pAnchor = g_pApp->GetAreaMgr()->GetObjectById(anchorId);
    if (pAnchor != 0 && pAnchor->GetTransform() != 0) {
        if (pAnchor->IsPlayer() != 0) {
            CVector vOffset = NormalizeVector(-g_pApp->GetAreaMgr()->m_pCamera->GetLookAt()) * 2.0f;
            *pSpawnPos = g_pApp->GetAreaMgr()->m_pCamera->GetLookAt() + vOffset;
            *pFacing = pAnchor->GetTransform()->GetPosition() - *pSpawnPos;
            pFacing->z = 0.0f;
        } else if (pAnchor->GetCreature() != 0) {
            CVector vOffset = NormalizeVector(-pAnchor->GetTransform()->GetFacing()) * 2.0f;
            *pSpawnPos = pAnchor->GetTransform()->GetPosition() + vOffset;
            *pFacing = pAnchor->GetTransform()->GetPosition() - *pSpawnPos;
        } else {
            *pSpawnPos = pAnchor->GetTransform()->GetPosition();
            *pFacing = pAnchor->GetTransform()->GetFacing();
        }
    }

    if (bCheckLOS != 0 && pAnchor->IsPlayer() != 0) {
        float fRadius = GetRadius();
        if (GetArea()->TestLineOfSight(&pAnchor->GetTransform()->GetPosition(), pSpawnPos, &fRadius, 0.5f, 0, g_InvalidObjectId, 0) <= 0) {
            CVector vOffset = NormalizeVector(-pAnchor->GetTransform()->GetFacing()) * 0.5f;
            *pSpawnPos = g_pApp->GetAreaMgr()->m_pCamera->GetLookAt() + vOffset;
            *pFacing = pAnchor->GetTransform()->GetPosition() - *pSpawnPos;
            pFacing->z = 0.0f;
        }
    }

    CPathfindInfo pathInfo;
    pathInfo.m_nField60 = 3;
    if (g_pApp->GetAreaMgr()->GetCurrentArea()->FindNearestPoint(*pSpawnPos, 20.0f, &m_vField400, 0, &vOutPos, &pathInfo, 1, 1, 1) != 0) {
        pHenchman->m_Sub678.Reset(0);
        if (pHenchman->IsInArea() == 0) {
            g_pApp->GetEventMgr()->ClearObjectEvents(&pHenchman->m_ObjectId);
            pHenchman->GetAI()->OnSpawn();
            pHenchman->OnAreaEntered();
            if (sResRef == "j00h_yazhen0") {
                pHenchman->SetSpecialFlag(1);
            }
        }
        pHenchman->SetPosition(&vOutPos, 0);
        pHenchman->SetFacing(pFacing);
        pHenchman->ClearAnimation(0);
        if (m_nActiveHenchman == nSlot) {
            pHenchman->m_nFlags |= 0x40;
        } else {
            pHenchman->m_nFlags &= ~0x40;
        }
        if (bSkipVfx == 0) {
            CExoString sRoot("Root");
            CExoString sHead("HeadBone");
            pHenchman->GetVfxManager()->ApplyVfx(0x1f54, 1, 3, 0xa, 0, -1, sHead, sRoot, CVector(0.0f, 0.0f, 0.0f));
        }
    }

    m_Henchmen[nSlot].m_nObjectId = pHenchman->m_ObjectId.m_nId;
    m_Henchmen[nSlot].m_nSpawnMode = (uint8_t)nMode;
    UpdateHenchmanState(nSlot, GetFlag846(), 0);
    UpdatePartyUI();

    int nAppearance = m_Henchmen[nSlot].m_nAppearanceOverride;
    if (nAppearance != -1) {
        pHenchman->SetAppearance(nAppearance, -1);
        if (pHenchman->GetAppearance() != 0) {
            pHenchman->GetAppearance()->GetAnimController(0xff)->PlayAnimation("pause", 1.0f, 1, 0, -1.0f, 0);
        }
    }

    return 1;
}
