// Function: je_crt_00519090
// Address:  0x00519090 (1647 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:58:38.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519090
/*
 * Notes:
 * CFloatyLabel::Update(unsigned __int64 nCurrentTime) updates the 3D-to-2D world-space projection, line-of-sight occlusion, expiration timing, and screen positioning for floating world labels (interaction prompts, damage numbers, and floating icons) attached to game objects (cfloatylabel.cpp / Engine_Runtime_CRT.cpp).
 * 
 * Structure & Key Offsets:
 * - CFloatyLabel (4-byte packed): m_nExpireTime (+0x10, 64-bit unsigned timestamp), m_sNodeName (+0x18, CExoString), m_pObject (+0x24, CGameObject*), m_pText (+0x28, CGuiFloatyText*), m_pIcon (+0x2c, CGuiFloatyIcon*), m_fHeightOffset (+0x30), m_fRiseSpeed (+0x34), and m_fXOffset (+0x38).
 * - CGamePlaceable exposes m_ModelRef (+0x234) and m_pBounds (+0x454, CPlaceableBounds*).
 * - CCampaign exposes m_pCamera (+0x124); CModel provides GetRotation (+0xb0), GetNodePosition (+0xe4), and GetRaycastSpace (+0x180).
 * 
 * Algorithm & Side Effects:
 * 1. Expiration: if nCurrentTime exceeds m_nExpireTime, clears m_nExpireTime to 0 and returns early.
 * 2. World Anchor Resolution:
 *    - Placeables (AsPlaceable): asserts non-NULL model 0xff (line 283 of cfloatylabel.cpp), sets placeable highlight state based on current player's CanInteractWith(m_oid, 0, 0, 0), and if m_pBounds is present computes the rotated anchor via GetAnchorPoint and nudges it 0.5 units horizontally toward the object's transform center; otherwise uses the object transform position.
 *    - Creatures (AsCreature): resolves the named bone/hook node via GetAttachNodeName().CStr() and GetNodePosition, or hides the floaty via SetVisible(0) if no model container exists.
 *    - Other objects: uses m_pObject->GetTransform()->m_vPos.
 * 3. Vertical Rise & Frustum/LOS Check: adds m_fHeightOffset - (float)(m_nExpireTime - nCurrentTime) * m_fRiseSpeed to Z. Tests vCamForward.Dot(vPos - camPos) >= 0.0f; if in front of the camera and not occluded by a CRayHit segment raycast on the object's raycast space, projects to 640x480 GUI coordinates and applies (int)m_fXOffset; otherwise moves X off-screen to 2 * g_nScreenWidth.
 * 4. Positions m_pText and/or m_pIcon centered on (vScreen.x - rLabel.w/2, vScreen.y - rLabel.h/2).
 * 
 * Compiler Codegen Notes:
 * Uses #pragma pack(push, 4) for 8-byte m_nExpireTime at +0x10, int[] storage in CRayHit (0xac bytes) to avoid triggering /GS cookies, CVector operator- with z=0.0f for exact x87 fadd operand order, and inline GetObject()->GetId() + GetCampaign() getters.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    const char* CStr();
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
    inline CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }

    inline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
    inline float Dot(const CVector& o) const {
        return x * o.x + y * o.y + z * o.z;
    }
};

inline CVector operator*(float fScale, const CVector& v) {
    return CVector(v.x * fScale, v.y * fScale, v.z * fScale);
}
inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;
};

struct CAssertHandler {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CAssertSystem {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pHandler;
};

extern CAssertSystem* g_pAssertSystem;
extern int g_nScreenWidth;

struct CRayHit {
    int m_aData[0x28];          // 0x00..0x9f
    unsigned char m_bPadA0;     // 0xa0
    unsigned char m_bFlagA1;    // 0xa1
    unsigned char m_bPadA2;     // 0xa2
    unsigned char m_bPadA3;     // 0xa3
    int m_nFieldA4;             // 0xa4
    int m_nFieldA8;             // 0xa8 (total 0xac)

    CRayHit(int nArg1, int nArg2);
    ~CRayHit();
};

struct CRaycastSpace {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual int RaycastSegment(CVector vStart, CVector vEnd, int nFlags, CRayHit* pHit); // +0x34
};

struct CModel {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void GetRotation(CQuaternion* pOut); // +0xb0
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void GetNodePosition(const char* szNode, CVector* pOut, int nArg); // +0xe4
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void V114();
    virtual void V118();
    virtual void V11C();
    virtual void V120();
    virtual void V124();
    virtual void V128();
    virtual void V12C();
    virtual void V130();
    virtual void V134();
    virtual void V138();
    virtual void V13C();
    virtual void V140();
    virtual void V144();
    virtual void V148();
    virtual void V14C();
    virtual void V150();
    virtual void V154();
    virtual void V158();
    virtual void V15C();
    virtual void V160();
    virtual void V164();
    virtual void V168();
    virtual void V16C();
    virtual void V170();
    virtual void V174();
    virtual void V178();
    virtual void V17C();
    virtual CRaycastSpace* GetRaycastSpace(); // +0x180
};

struct CModelContainer {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CModel* GetModel(int nSlot); // +0x0c
};

struct CPlaceableBounds {
    CVector* GetAnchorPoint(CVector vObjPos, CQuaternion qRot);
};

struct CObjectTransform {
    int m_nFlags;
    CVector m_vPos; // +0x04
};

struct CGamePlaceable {
    unsigned char m_pad04[0x230];
    CModelContainer m_ModelRef;    // +0x234
    unsigned char m_pad238[0x21c];
    CPlaceableBounds* m_pBounds;   // +0x454

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CModelContainer* GetModelContainer(); // +0xcc
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void SetHighlight(int bHighlight);    // +0xe0
};

struct CGameObject {
    unsigned char m_pad04[0x4];
    unsigned int m_oid; // +0x08
    inline unsigned int GetId() { return m_oid; }

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void* AsCreature();                   // +0x18
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual CGamePlaceable* AsPlaceable();        // +0x3c
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual CObjectTransform* GetTransform();     // +0x74
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CModelContainer* GetModelContainer(); // +0xcc

    CVector* GetPositionPtr();
};

struct CGamePlayer {
    int CanInteractWith(unsigned int oid, int a, int b, int c);
};

struct CCamera {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual CVector GetPosition();                             // +0x28
    virtual void V2C();
    virtual CVector ProjectToScreen(CVector vWorld, int bArg); // +0x30
    virtual CVector GetForward();                              // +0x34
};

struct CCampaign {
    unsigned char m_pad00[0x124];
    CCamera* m_pCamera; // +0x124

    CGamePlayer* GetCurrentPlayer();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CCampaign* m_pCampaign; // +0xa0
    inline CCampaign* GetCampaign() { return m_pCampaign; }
};

extern CAppManager* g_pAppManager;

struct CGuiFloatyText {
    unsigned char m_pad00[0x4];
    CGuiRect m_Rect;

    void SetPosition(int x, int y, int w, int h);
};

struct CGuiFloatyIcon {
    unsigned char m_pad00[0x4];
    CGuiRect m_Rect;

    void SetPosition(int x, int y, int w, int h);
};

#pragma pack(push, 4)
struct CFloatyLabel {
    unsigned char m_pad04[0xc];
    unsigned __int64 m_nExpireTime; // +0x10..0x17
    CExoString m_sNodeName;         // +0x18..0x23
    CGameObject* m_pObject;         // +0x24
    CGuiFloatyText* m_pText;        // +0x28
    CGuiFloatyIcon* m_pIcon;        // +0x2c
    float m_fHeightOffset;          // +0x30
    float m_fRiseSpeed;             // +0x34
    float m_fXOffset;               // +0x38

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void SetVisible(int bVisible); // +0x0c

    CExoString GetAttachNodeName();
    inline CGameObject* GetObject() { return m_pObject; }
    void Update(unsigned __int64 nCurrentTime);
};
#pragma pack(pop)

void CFloatyLabel::Update(unsigned __int64 nCurrentTime)
{
    unsigned __int64 nExpire = m_nExpireTime;
    if (nCurrentTime > nExpire) {
        m_nExpireTime = 0;
        return;
    }

    CVector vPos(0.0f, 0.0f, 0.0f);
    if (m_pObject->AsPlaceable()) {
        if (!m_pObject->AsPlaceable()->GetModelContainer()->GetModel(0xff)) {
            g_pAssertSystem->m_pHandler->AssertFail(
                0x11b,
                ".\\cfloatylabel.cpp",
                "CFloatyLabel::Update(): The placeable this floaty is attached to has a NULL model. See Ernesto.");
        }
        CPlaceableBounds* pBounds = m_pObject->AsPlaceable()->m_pBounds;
        if (g_pAppManager->GetCampaign()->GetCurrentPlayer() &&
            g_pAppManager->GetCampaign()->GetCurrentPlayer()->CanInteractWith(GetObject()->GetId(), 0, 0, 0)) {
            m_pObject->AsPlaceable()->SetHighlight(1);
        } else {
            m_pObject->AsPlaceable()->SetHighlight(0);
        }

        if (pBounds) {
            CQuaternion qRot;
            m_pObject->AsPlaceable()->m_ModelRef.GetModel(0xff)->GetRotation(&qRot);
            vPos = *pBounds->GetAnchorPoint(*m_pObject->GetPositionPtr(), qRot);
            CObjectTransform* pXform = m_pObject->GetTransform();
            CVector vDir = pXform->m_vPos - vPos;
            vDir.z = 0.0f;
            vDir.Normalize();
            vPos = vPos + 0.5f * vDir;
        } else {
            vPos = m_pObject->GetTransform()->m_vPos;
        }
    } else if (m_pObject->AsCreature()) {
        if (m_pObject->GetModelContainer()) {
            m_pObject->GetModelContainer()->GetModel(0xff)->GetNodePosition(GetAttachNodeName().CStr(), &vPos, 0);
        } else {
            SetVisible(0);
        }
    } else {
        vPos = m_pObject->GetTransform()->m_vPos;
    }

    unsigned __int64 nRem = m_nExpireTime - nCurrentTime;
    vPos.z += m_fHeightOffset - (float)nRem * m_fRiseSpeed;

    CVector vScreen;
    vScreen.x = 0.0f;
    vScreen.y = 0.0f;

    CGuiRect rLabel = m_pText ? m_pText->m_Rect : m_pIcon->m_Rect;

    CVector vCamForward = g_pAppManager->GetCampaign()->m_pCamera->GetForward();
    CVector vToLabel = vPos - g_pAppManager->GetCampaign()->m_pCamera->GetPosition();
    if (vCamForward.Dot(vToLabel) >= 0.0f) {
        CRaycastSpace* pSpace = 0;
        if (m_pObject) {
            CModelContainer* pCont = m_pObject->GetModelContainer();
            if (pCont) {
                CModel* pModel = pCont->GetModel(0xff);
                if (pModel) {
                    pSpace = pModel->GetRaycastSpace();
                }
            }
        }
        int bVisible = 1;
        if (pSpace) {
            CRayHit hit(1, 0);
            hit.m_bFlagA1 = 1;
            if (pSpace->RaycastSegment(g_pAppManager->GetCampaign()->m_pCamera->GetPosition(), vPos, 0, &hit)) {
                vScreen.x = (float)(2 * g_nScreenWidth);
                bVisible = 0;
            }
        }
        if (bVisible) {
            vScreen = g_pAppManager->GetCampaign()->m_pCamera->ProjectToScreen(vPos, 1);
            vScreen.x *= 640.0f;
            vScreen.y *= 480.0f;
            vScreen.x += (int)m_fXOffset;
        }
    } else {
        vScreen.x = (float)(2 * g_nScreenWidth);
    }

    if (m_pText) {
        m_pText->SetPosition((int)(vScreen.x - (float)(rLabel.w / 2)), (int)(vScreen.y - (float)(rLabel.h / 2)), -1, -1);
    }
    if (m_pIcon) {
        m_pIcon->SetPosition((int)(vScreen.x - (float)(rLabel.w / 2)), (int)(vScreen.y - (float)(rLabel.h / 2)), -1, -1);
    }
}
