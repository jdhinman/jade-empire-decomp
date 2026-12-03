// Function: je_anim_00453410
// Address:  0x00453410 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:50:58.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00453410
/*
 * Notes:
 * CModelManager::AttachModel (VA 0x00453410, Animation_Skeleton.cpp) attaches a managed child model entry (pChildName) to a target bone/node (pBoneName) on either another managed model entry or a world game object identified by tag (pParentName).
 * 
 * Capacity and lookup guards: returns 0 if g_pGameApp->GetRenderer()->m_nMaxModels (+0x1ec) is zero, or if FindEntry(pChildName) returns null. Next looks up pParent = FindEntry(pParentName).
 * 
 * World-object fallback (pParent == null): lowercases pParentName via AsLower().CStr(), resolves the object ID via g_pGameApp->GetRenderer()->FindObjectByTag(..., 0, 0), and retrieves the CGameObject via GetObjectByIdPtr(&nObjId). Logs an assertion at line 0x21e if null; otherwise, if pObj->GetModel() (vtable +0xcc) is non-null, caches its root node (vtable +0x0c with flags 0xff) into pChild->m_pParentNode (+0x08), attaches pChild->m_pSubModel->GetNode(0xff) via virtual AttachTo (vtable +0x90) with bone name and flags (0, 3), copies *pBoneName to +0x24, and sets bResult = 1.
 * 
 * Managed-parent branch (pParent != null): attaches to pParent->m_pSubModel->GetNode(0xff) when pParent->m_nLoaded (+0x3c) is non-zero, or to pChild->m_pParentNode otherwise, and records *pBoneName at +0x24.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    const char* CStr() const;
    CExoString AsLower() const;
};

class CAuroraNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void AttachTo(CAuroraNode* pParent, const char* szBone, int32_t nFlag1, int32_t nFlag2); // +0x90 (index 36)
};

class CSubModel {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual CAuroraNode* GetNode(int32_t nFlags); // +0x0c (index 3)
};

class CModelEntry {
public:
    uint32_t m_nField00;          // 0x00
    CSubModel* m_pSubModel;       // 0x04
    CAuroraNode* m_pParentNode;   // 0x08
    uint8_t m_pad0C[0x18];        // 0x0c..0x23
    CExoString m_sBoneName;       // 0x24..0x2f
    uint8_t m_pad30[0x0c];        // 0x30..0x3b
    int32_t m_nLoaded;            // 0x3c
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32();
    virtual CSubModel* GetModel(); // +0xcc (index 51 = 0x33)
};

class CRenderer {
public:
    uint8_t m_pad00[0x1ec];
    uint32_t m_nMaxModels;

    uint32_t FindObjectByTag(const CExoString& sTag, int32_t nIdx, int32_t nFlag);
    CGameObject* GetObjectByIdPtr(uint32_t* pId);
    CGameObject* GetObjectById(uint32_t nId) { return GetObjectByIdPtr(&nId); }
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRenderer* m_pRenderer;

    CRenderer* GetRenderer() { return m_pRenderer; }
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

extern CGameApp* g_pGameApp;
extern CErrorSystem* g_pErrorSystem;

class CModelManager {
public:
    CModelEntry* FindEntry(const CExoString* pName);
    int32_t AttachModel(const CExoString* pChildName, const CExoString* pParentName, const CExoString* pBoneName);
};

int32_t CModelManager::AttachModel(const CExoString* pChildName, const CExoString* pParentName, const CExoString* pBoneName) {
    int32_t bResult = 0;
    if (g_pGameApp->GetRenderer()->m_nMaxModels <= 0) {
        return 0;
    }

    CModelEntry* pChild = FindEntry(pChildName);
    if (pChild != 0) {
        CModelEntry* pParent = FindEntry(pParentName);
        if (pParent == 0) {
            uint32_t nObjId = g_pGameApp->GetRenderer()->FindObjectByTag(pParentName->AsLower().CStr(), 0, 0);
            CGameObject* pObj = g_pGameApp->GetRenderer()->GetObjectByIdPtr(&nObjId);
            if (pObj == 0) {
                g_pErrorSystem->m_pLogger->Log(0x21e, "Animation_Skeleton.cpp", "pObj != NULL");
            } else if (pObj->GetModel() != 0) {
                pChild->m_pParentNode = pObj->GetModel()->GetNode(0xff);
                pChild->m_pSubModel->GetNode(0xff)->AttachTo(pChild->m_pParentNode, pBoneName->CStr(), 0, 3);
                pChild->m_sBoneName = *pBoneName;
                bResult = 1;
            }
        } else if (pParent->m_nLoaded != 0) {
            pChild->m_pSubModel->GetNode(0xff)->AttachTo(pParent->m_pSubModel->GetNode(0xff), pBoneName->CStr(), 0, 3);
            pChild->m_sBoneName = *pBoneName;
        } else {
            pChild->m_pSubModel->GetNode(0xff)->AttachTo(pChild->m_pParentNode, pBoneName->CStr(), 0, 3);
            pChild->m_sBoneName = *pBoneName;
        }
    }

    return bResult;
}
