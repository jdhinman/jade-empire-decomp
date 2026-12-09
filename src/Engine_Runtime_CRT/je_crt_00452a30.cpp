// Function: je_crt_00452a30
// Address:  0x00452a30 (1902 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:27.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00452a30
/*
 * Notes:
 * Exact clean-room match for je_crt_00452a30.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    int32_t operator!=(const CExoString& other) const;
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;
__forceinline void LogAssert(int32_t nLine, const char* szFile, const CExoString& sMsg) {
    CLog* pLog = g_pLogHolder->m_pLog;
    pLog->Assert(nLine, szFile, sMsg.CStr());
}
extern uint32_t g_nDefaultMotionArg;

struct CObjectId {
    uint32_t m_id;
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuat {
    float x, y, z, w;
    CQuat() {}
    CQuat(CVector vAxis, float fAngle);
};

struct CModel {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual int32_t PlayAnim(const char* szAnim, float fSpeed, int32_t nFlags, int32_t a, float fBlend, int32_t b);
    virtual void Slot1c();
    virtual void Slot20();
    virtual void FindAnim(const char* szAnim, int32_t* pOut1, int32_t* pOut2);
    virtual void LoadModel(const char* szModel, int32_t bFlag);
    virtual void Reset(int32_t bFlag);
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Method44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7c();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8c();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9c();
    virtual CQuat SetOrientation(CQuat q);
    virtual CVector SetPosition(CVector v);
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14C();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15C();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16C();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17C();
    virtual void Slot180();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Slot18C();
    virtual void Slot190();
    virtual void Slot194();
    virtual void Method198();
    virtual void Slot19C();
    virtual void Slot1A0();
    virtual void Slot1A4();
    virtual void Slot1A8();
    virtual void Slot1AC();
    virtual void Slot1B0();
    virtual void Method1b4();
    virtual void Slot1B8();
    virtual void Method1bc();
    virtual void Slot1C0();
    virtual void Slot1C4();
    virtual void Slot1C8();
    virtual void Slot1CC();
    virtual void Slot1D0();
    virtual void Slot1D4();
    virtual void Slot1D8();
    virtual void Slot1DC();
    virtual void Slot1E0();
    virtual void Slot1E4();
    virtual void Slot1E8();
    virtual void Slot1EC();
    virtual void Slot1F0();
    virtual void Slot1F4();
    virtual void Slot1F8();
    virtual void Slot1FC();
    virtual void Slot200();
    virtual void Slot204();
    virtual void Slot208();
    virtual void Slot20C();
    virtual void Method210(int32_t bFlag);
};

struct CVisual {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual CModel* GetPart(int32_t nPartId);
};

struct CAnimCtrl {
    void Stop();
    void SetBlend(float fVal);
    void Stop2();
    void SetMode(int32_t nMode, int32_t a, int32_t b);
};

struct CAICtrl {
    void StopMotion(uint32_t nArg);
    void ClearQueue();
};

struct CNWSObject {
    uint32_t m_nFlags;
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual CAnimCtrl* GetAnimCtrl();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CAICtrl* GetAI();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8c();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9c();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual CVisual* GetVisual();
};

struct CApp {
    uint32_t m_pad[0x1ec / 4];
    uint32_t m_nState;
    CNWSObject* GetObject(const CObjectId* pOid);
    void NotifyFreeze();
};

struct CAppHolder {
    uint32_t m_pad[0xa0 / 4];
    CApp* m_pApp;
};

extern CAppHolder* g_pAppHolder;

struct CAnimEntry {
    uint32_t m_oid;
    uint32_t m_04;
    CModel* m_pModel;
    CModel* m_pHead;
    int32_t m_nAnimData;
    int32_t m_bFrozen;
    uint32_t m_pad[6];
    CExoString m_sModel;
    uint32_t m_3c;
    int32_t m_bActive;
    CAnimEntry();
};

struct CCutsceneMgr {
    CAnimEntry* FindEntry(CObjectId oid);
    void AddEntry(void* const& pEntry);

    void PlayActorAnim(
        const CObjectId* pOid,
        const CExoString* pModelName,
        const CExoString* pAnimName,
        int32_t bPauseWorld,
        bool bLoop,
        bool bResetTransform,
        bool bFreeze,
        float fScale);
};

void CCutsceneMgr::PlayActorAnim(
    const CObjectId* pOid,
    const CExoString* pModelName,
    const CExoString* pAnimName,
    int32_t bPauseWorld,
    bool bLoop,
    bool bResetTransform,
    bool bFreeze,
    float fScale)
{
    CApp* pApp = g_pAppHolder->m_pApp;
    if (pApp->m_nState <= 0) {
        return;
    }

    CNWSObject* pObj = pApp->GetObject(pOid);
    if (pObj == 0) {
        return;
    }

    if (pObj->GetVisual() == 0) {
        return;
    }

    if (pObj->GetAnimCtrl() != 0 && fScale != 0.0f) {
        pObj->GetAnimCtrl()->Stop();
        pObj->GetAnimCtrl()->SetBlend(fScale);
    }

    CAnimEntry* pEntry = FindEntry(*pOid);
    pObj->GetAI()->StopMotion(g_nDefaultMotionArg);
    pObj->GetAI()->ClearQueue();

    if (pEntry == 0) {
        pEntry = new CAnimEntry();
        AddEntry(pEntry);
        pEntry->m_bActive = 1;
    }

    CModel* pModel = pObj->GetVisual()->GetPart(0xff);
    if (pModel != 0 && pEntry->m_sModel != *pModelName) {
        pModel->Reset(0);
        pModel->LoadModel(pModelName->CStr(), 0);
        pModel->Method198();
        pModel->Method1b4();
        pModel->Method1bc();
        pModel->Method44();
        pModel->Method210(0);

        CModel* pHead = pObj->GetVisual()->GetPart(0xfe);
        if (pHead != 0) {
            pHead->Reset(0);
            pHead->LoadModel(pModelName->CStr(), 0);
            pHead->Method198();
            pHead->Method1b4();
            pHead->Method1bc();
            pHead->Method44();
            pHead->Method210(0);
            pEntry->m_pHead = pHead;
        }
    }

    if (bResetTransform) {
        pModel->SetPosition(CVector(0.0f, 0.0f, 0.0f));
        pModel->SetOrientation(CQuat(CVector(0.0f, 0.0f, 1.0f), 0.0f));
    }

    pEntry->m_oid = pOid->m_id;
    CModel*& rModel = pEntry->m_pModel;
    rModel = pModel;
    pEntry->m_sModel = *pModelName;

    uint32_t& nFlags = pObj->m_nFlags;
    nFlags |= 8;
    if (pObj->GetAnimCtrl() != 0) {
        pObj->GetAnimCtrl()->Stop2();
        pObj->GetAnimCtrl()->SetMode(6, 0, 0);
    }

    int32_t nOut = 0;
    pEntry->m_pModel->FindAnim(pAnimName->CStr(), &nOut, &pEntry->m_nAnimData);

    if (bLoop) {
        pEntry->m_pModel->PlayAnim("default", 1.0f, 0, 0, -1.0f, 0);
        if (!pEntry->m_pModel->PlayAnim(pAnimName->CStr(), 1.0f, 2, 0, -1.0f, 0)) {
            LogAssert(0x17e, "CutsceneMgr.cpp",
                CExoString("a") + *pModelName + CExoString("b") + *pAnimName + CExoString("c"));
        }
        if (*(CModel* volatile*)&pEntry->m_pHead != 0) {
            pEntry->m_pHead->PlayAnim("default", 1.0f, 0, 0, -1.0f, 0);
            pEntry->m_pHead->PlayAnim(pAnimName->CStr(), 1.0f, 2, 0, -1.0f, 0);
        }
    } else {
        pEntry->m_pModel->PlayAnim("default", 1.0f, 0, 0, -1.0f, 0);
        if (!pEntry->m_pModel->PlayAnim(pAnimName->CStr(), 1.0f, 0x43, 0, -1.0f, 0)) {
            LogAssert(0x18b, "CutsceneMgr.cpp",
                CExoString("a") + *pModelName + CExoString("b") + *pAnimName + CExoString("c"));
        }
        if (*(CModel* volatile*)&pEntry->m_pHead != 0) {
            pEntry->m_pHead->PlayAnim("default", 1.0f, 0, 0, -1.0f, 0);
            pEntry->m_pHead->PlayAnim(pAnimName->CStr(), 1.0f, 0x43, 0, -1.0f, 0);
        }
    }

    if (bPauseWorld != 0 && bFreeze) {
        pEntry->m_bFrozen = 1;
        g_pAppHolder->m_pApp->NotifyFreeze();
    }
}
