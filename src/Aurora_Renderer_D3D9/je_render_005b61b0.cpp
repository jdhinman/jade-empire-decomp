// Function: je_render_005b61b0
// Address:  0x005b61b0 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:03:17.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b61b0
/*
 * Notes:
 * AurObjectCreate instantiates a renderable CAurObject from either a named model resource or an in-memory model buffer, clones its scene-graph node hierarchies, and registers the object with the Aurora renderer.
 * 
 * Parameters and Key Offsets:
 * - pszModelName: model name passed to AurModelLoad when pBuffer is null.
 * - pszObjectName: optional instance name; falls back to pModel->m_szName (+0x08) if null or empty.
 * - pBuffer, nBufferSize, nFlags: in-memory model data passed to AurModelLoadFromMemory when pBuffer != NULL.
 * - CAurModel: +0x08 m_szName, +0x28 m_pRootNode, +0x54 m_nRefCount.
 * - CAurObject (0x29c bytes): +0x44 m_pModel, +0x48 m_pSuperModel1, +0x4c m_pSuperModel2, +0x6c m_pRootNode, +0x70 m_pSuperNode1, +0x74 m_pSuperNode2.
 * - Global: g_bEnableModelCache (temporarily cleared during load and restored on all return paths).
 * 
 * Algorithm and Codegen:
 * Saves/clears g_bEnableModelCache, loads CAurModel, allocates new CAurObject(pszObjectName) (0x29c bytes, EH-guarded), increments m_nRefCount, clones and initializes root/supermodel node hierarchies via AurNodeClone + CAurNode::InitHierarchy (vtable +0xa8), registers the object, and restores g_bEnableModelCache. An unreferenced local char buffer triggers MSVC /GS cookie emission while optimizing the frame to 0xc bytes.
 */

class CAurNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void InitHierarchy(CAurNode* pRoot);
};

struct CAurModel {
    unsigned char m_pad00[0x8];
    char m_szName[0x20];
    CAurNode* m_pRootNode;
    unsigned char m_pad2c[0x28];
    int m_nRefCount;
};

class CAurObject {
public:
    unsigned char m_pad00[0x44];
    CAurModel* m_pModel;
    CAurModel* m_pSuperModel1;
    CAurModel* m_pSuperModel2;
    unsigned char m_pad50[0x1c];
    CAurNode* m_pRootNode;
    CAurNode* m_pSuperNode1;
    CAurNode* m_pSuperNode2;
    unsigned char m_pad78[0x224];

    CAurObject(const char* pszName);
};

extern bool g_bEnableModelCache;
extern CAurModel* AurModelLoad(const char* pszModelName);
extern CAurModel* AurModelLoadFromMemory(void* pBuffer, int nBufferSize, int nFlags);
extern CAurNode* AurNodeClone(CAurNode* pNode);
extern void AurObjectRegister(CAurObject* pObj);

CAurObject* AurObjectCreate(const char* pszModelName, const char* pszObjectName, void* pBuffer, int nBufferSize, int nFlags) {
    char szDebugName[64];
    bool bSavedCacheFlag = g_bEnableModelCache;
    g_bEnableModelCache = false;

    CAurModel* pModel;
    if (pBuffer == 0) {
        pModel = AurModelLoad(pszModelName);
    } else {
        pModel = AurModelLoadFromMemory(pBuffer, nBufferSize, nFlags);
    }

    if (pModel == 0) {
        g_bEnableModelCache = bSavedCacheFlag;
        return 0;
    }

    if (pszObjectName == 0 || pszObjectName[0] == '\0') {
        pszObjectName = pModel->m_szName;
    }

    CAurObject* pObj = new CAurObject(pszObjectName);
    pObj->m_pModel = pModel;
    pModel->m_nRefCount += 1;
    pObj->m_pSuperModel1 = 0;
    pObj->m_pSuperModel2 = 0;

    if (pModel->m_pRootNode != 0) {
        CAurNode* pNode = AurNodeClone(pModel->m_pRootNode);
        pNode->InitHierarchy(pNode);
        pObj->m_pRootNode = pNode;
    }
    if (pObj->m_pSuperModel1 != 0 && pObj->m_pSuperModel1->m_pRootNode != 0) {
        CAurNode* pNode = AurNodeClone(pObj->m_pSuperModel1->m_pRootNode);
        pNode->InitHierarchy(pNode);
        pObj->m_pSuperNode1 = pNode;
    }
    if (pObj->m_pSuperModel2 != 0 && pObj->m_pSuperModel2->m_pRootNode != 0) {
        CAurNode* pNode = AurNodeClone(pObj->m_pSuperModel2->m_pRootNode);
        pNode->InitHierarchy(pNode);
        pObj->m_pSuperNode2 = pNode;
    }

    AurObjectRegister(pObj);
    g_bEnableModelCache = bSavedCacheFlag;
    return pObj;
}
