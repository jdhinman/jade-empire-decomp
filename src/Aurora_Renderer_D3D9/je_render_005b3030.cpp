// Function: je_render_005b3030
// Address:  0x005b3030 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:22:13.057Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3030
/*
 * Notes:
 * BuildModelHierarchy initializes all scene nodes in a CAuroraNode hierarchy for a CAuroraModel, optionally populates the model's renderable-node list and skin/emitter/light caches, finalizes bounding volumes, and clears model dirty flag 8.
 * 
 * Parameters & Key Offsets:
 * - pRootNode (arg1, CAuroraNode*): +0x38 m_pOwnerModel, vtable +0x44 InitializeNode(), vtable +0x58 IsRenderable().
 * - pModel (arg2, CAuroraModel*): +0x5c m_renderNodes (CExoArrayList<CAuroraNode*>), +0x170 m_lightCache, +0x17c m_skinCache, +0x188 m_emitterCache, vtable +0x230 SetModelFlag(int, int).
 * - bBuildCaches (arg3, bool): enables render-node collection, Pack(), and subsystem cache construction.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pRootNode is NULL.
 * 2. Flattens the hierarchy into a local CExoArrayList<CAuroraNode*> via CollectHierarchyNodes(pRootNode, &nodeList).
 * 3. Sets m_pOwnerModel = pModel on every node, then calls InitializeNode() on every node.
 * 4. If bBuildCaches is true, appends every node where IsRenderable() returns nonzero to pModel->m_renderNodes (growing capacity 8 -> 2x via Allocate), shrinks to fit with Pack(), and calls BuildSkinCache, BuildEmitterCache(..., 0), and BuildLightCache.
 * 5. Calls FinalizeModelBounds(pModel, pRootNode), invokes pModel->SetModelFlag(8, 0), and frees nodeList.m_pElements on exit.
 * 
 * Codegen: Assigning m_nNumElements, m_nArraySize, then m_pElements inside CExoArrayList's constructor body matches the exact store order at [esp+0x14], [esp+0x18], [esp+0x10].
 */

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    CExoArrayList() {
        m_nNumElements = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements] = elem;
        m_nNumElements++;
    }

    void Pack() {
        Allocate(m_nNumElements);
    }
};

class CAuroraModel;

class CAuroraNode {
public:
    unsigned char m_pad04[0x34];
    CAuroraModel* m_pOwnerModel;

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
    virtual void VFunc16();
    virtual void InitializeNode();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual int IsRenderable();
};

class CAuroraModel {
public:
    unsigned char m_pad04[0x58];
    CExoArrayList<CAuroraNode*> m_renderNodes;
    unsigned char m_pad68[0x108];
    int m_lightCache;
    unsigned char m_pad174[0x08];
    int m_skinCache;
    unsigned char m_pad180[0x08];
    int m_emitterCache;

    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual void SetModelFlag(int nFlag, int bValue);
};

void CollectHierarchyNodes(CAuroraNode* pRootNode, CExoArrayList<CAuroraNode*>* pOutNodes);
void BuildSkinCache(CAuroraNode* pRootNode, int* pSkinCache);
void BuildEmitterCache(CAuroraNode* pRootNode, int* pEmitterCache, int nFlags);
void BuildLightCache(CAuroraNode* pRootNode, int* pLightCache);
void FinalizeModelBounds(CAuroraModel* pModel, CAuroraNode* pRootNode);

void BuildModelHierarchy(CAuroraNode* pRootNode, CAuroraModel* pModel, bool bBuildCaches) {
    if (!pRootNode) {
        return;
    }

    CExoArrayList<CAuroraNode*> nodeList;
    CollectHierarchyNodes(pRootNode, &nodeList);

    for (int i = 0; i < nodeList.m_nNumElements; ++i) {
        nodeList.m_pElements[i]->m_pOwnerModel = pModel;
    }

    for (int i = 0; i < nodeList.m_nNumElements; ++i) {
        nodeList.m_pElements[i]->InitializeNode();
    }

    if (bBuildCaches) {
        for (int i = 0; i < nodeList.m_nNumElements; ++i) {
            CAuroraNode* pNode = nodeList.m_pElements[i];
            if (pNode->IsRenderable()) {
                pModel->m_renderNodes.Add(pNode);
            }
        }

        pModel->m_renderNodes.Pack();
        BuildSkinCache(pRootNode, &pModel->m_skinCache);
        BuildEmitterCache(pRootNode, &pModel->m_emitterCache, 0);
        BuildLightCache(pRootNode, &pModel->m_lightCache);
    }

    FinalizeModelBounds(pModel, pRootNode);
    pModel->SetModelFlag(8, 0);
}
