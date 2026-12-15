// Function: je_crt_0056a240
// Address:  0x0056a240 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:16:11.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a240
/*
 * Notes:
 * CGuiWorldMapPanel::InitializeMapView populates the 3D world/travel map viewport owned by the world map GUI panel, selects the first valid destination node, or sets a fallback overview camera if no node can be selected.
 * 
 * Key Offsets:
 * - CGuiWorldMapPanel (ECX): +0x1258 m_pMapScene (CWorldMapScene*), +0x125c m_pSelectedNode (CWorldMapNode*).
 * - CWorldMapScene: +0x5c m_pSceneNode (vtable +0x40 SetPosition(CVector)), +0x60 m_pCamera (vtable +0x28 GetPosition() returning CVector by value), +0x70 m_pNodes (stride 0x1b4 / 436 B), +0x78 m_nNumNodes.
 * 
 * Algorithm:
 * 1. Calls BuildAvailableAreaList() returning CExoArrayList<int> by value (SEH state 0 ensures ~CExoArrayList() runs on every exit).
 * 2. Clears m_pSelectedNode = NULL and calls m_pMapScene->PopulateNodes(&areaList).
 * 3. On success, loops i = 0..m_nNumNodes-1 calling SelectNode(GetNode(i)); on first nonzero result, saves GetNode(i) to m_pSelectedNode and returns.
 * 4. Otherwise calls SetCameraTransform(CVector(-15.505f, -28.676f, 13.18f), 0, &vLookAt) with vLookAt = (-28.169f, -29.261f, -15.276f) and syncs m_pSceneNode->SetPosition(m_pCamera->GetPosition()).
 * 
 * Codegen: Early-return null check in GetNode(i) emits the inline test/je skip in the strength-reduced loop (ebx += 0x1b4) and 109*4 shift-sub indexing on match exit; caching pCam/pNode keeps m_pSceneNode in esi across GetPosition().
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    ~CExoArrayList();
};

struct CWorldMapNode {
    unsigned char m_pad[0x1b4];
};

class CWorldMapCamera {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual CVector GetPosition();
};

class CWorldMapSceneNode {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void SetPosition(CVector vPosition);
};

class CWorldMapScene {
public:
    unsigned char m_pad00[0x5c];
    CWorldMapSceneNode* m_pSceneNode;
    CWorldMapCamera* m_pCamera;
    unsigned char m_pad64[0x0c];
    CWorldMapNode* m_pNodes;
    int m_nAllocatedNodes;
    int m_nNumNodes;

    int PopulateNodes(CExoArrayList<int>* pAreaList);
    int SelectNode(CWorldMapNode* pNode);
    void SetCameraTransform(CVector vPosition, int nMode, CVector* pLookAt);

    CWorldMapNode* GetNode(int nIndex) {
        if (!m_pNodes) {
            return 0;
        }
        return &m_pNodes[nIndex];
    }
};

class CGuiWorldMapPanel {
public:
    unsigned char m_pad0000[0x1258];
    CWorldMapScene* m_pMapScene;
    CWorldMapNode* m_pSelectedNode;

    CExoArrayList<int> BuildAvailableAreaList();
    void InitializeMapView();
};

void CGuiWorldMapPanel::InitializeMapView() {
    CExoArrayList<int> areaList = BuildAvailableAreaList();
    m_pSelectedNode = 0;

    CWorldMapScene* pMapScene = m_pMapScene;
    if (pMapScene->PopulateNodes(&areaList)) {
        for (int i = 0; i < pMapScene->m_nNumNodes; ++i) {
            if (pMapScene->SelectNode(pMapScene->GetNode(i))) {
                m_pSelectedNode = pMapScene->GetNode(i);
                return;
            }
        }

        CVector vLookAt(-28.169f, -29.261f, -15.276f);
        pMapScene->SetCameraTransform(CVector(-15.505f, -28.676f, 13.18f), 0, &vLookAt);
        CWorldMapCamera* pCam = pMapScene->m_pCamera;
        CWorldMapSceneNode* pNode = pMapScene->m_pSceneNode;
        pNode->SetPosition(pCam->GetPosition());
    }
}
