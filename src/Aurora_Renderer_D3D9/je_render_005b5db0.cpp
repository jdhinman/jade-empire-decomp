// Function: je_render_005b5db0
// Address:  0x005b5db0 (378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:02:33.802Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5db0
/*
 * Notes:
 * CAurModel::AttachSubModel clones an external model hierarchy and attaches it beneath a named bone node of the current Aurora model. Parameters: implicit this pointer in ecx (CAurModel*), const char* pSubModelName, and const char* pBoneName. First, it resolves pBoneName within m_pRootNode (+0x6c) via FindNodeInHierarchy and resolves pSubModelName via LookupModelData; if either lookup returns NULL, the function exits early returning 0. On success, it increments pModelData->m_nRefCount (+0x54), clones pModelData->m_pRootNode (+0x28) via CloneNodeHierarchy, initializes the cloned root through virtual slot 0xa8 (InitSubtreeRoot), and resets its local m_vPosition (+0x8) to (0, 0, 0) and m_qOrientation (+0x14) to (1, 0, 0, 0). It appends pModelData to m_aAttachedModelData (+0x158) and pSubRoot to m_aAttachedSubRoots (+0x164), grows pAttachBone->m_aChildren (+0x2c) by one slot to link pSubRoot as a child with m_pParent (+0x34) = pAttachBone, flags dirty bit 0x10000000 via virtual slot 0x5c, registers the subtree via BindSubtreeToModel, and returns 1.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;

    SQuaternion(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
};

struct CAurNode;

struct CAurNodeChildArray {
    CAurNode** m_pElement;
    int m_nNum;

    void SetSize(int nNewSize);

    __forceinline void Append(CAurNode* pNode) {
        SetSize(m_nNum + 1);
        m_pElement[m_nNum - 1] = pNode;
    }
};

struct CAurNodePtrArray {
    CAurNode** m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);

    __forceinline void Add(CAurNode* pNode) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = pNode;
        ++m_nNum;
    }
};

struct CAurNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void InitSubtreeRoot(CAurNode* pRoot) = 0;

    unsigned int m_pad04;
    SVector3 m_vPosition;
    SQuaternion m_qOrientation;
    unsigned int m_pad24[2];
    CAurNodeChildArray m_aChildren;
    CAurNode* m_pParent;
};

struct CAurModelData {
    unsigned int m_pad00[10];
    CAurNode* m_pRootNode;
    unsigned int m_pad2C[10];
    int m_nRefCount;

    void AddRef() { ++m_nRefCount; }
    CAurNode* GetRootNode() { return m_pRootNode; }
};

struct CAurModelDataPtrArray {
    CAurModelData** m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);

    __forceinline void Add(CAurModelData* pData) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = pData;
        ++m_nNum;
    }
};

struct CAurModel;

CAurNode* __cdecl FindNodeInHierarchy(CAurNode* pRoot, const char* pNodeName);
CAurModelData* __cdecl LookupModelData(const char* pModelName);
CAurNode* __cdecl CloneNodeHierarchy(CAurNode* pTemplateRoot);
void __cdecl BindSubtreeToModel(CAurNode* pSubRoot, CAurModel* pModel, int nFlags);

struct CAurModel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void MarkDirtyFlags(unsigned int nFlags) = 0;

    unsigned int m_pad04[26];
    CAurNode* m_pRootNode;
    unsigned int m_pad70[58];
    CAurModelDataPtrArray m_aAttachedModelData;
    CAurNodePtrArray m_aAttachedSubRoots;

    int AttachSubModel(const char* pSubModelName, const char* pBoneName);
};

int CAurModel::AttachSubModel(const char* pSubModelName, const char* pBoneName) {
    CAurNode* pAttachBone = FindNodeInHierarchy(m_pRootNode, pBoneName);
    if (pAttachBone == 0) {
        return 0;
    }
    CAurModelData* pModelData = LookupModelData(pSubModelName);
    if (pModelData == 0) {
        return 0;
    }
    pModelData->AddRef();
    CAurNode* pSubRoot = CloneNodeHierarchy(pModelData->GetRootNode());
    pSubRoot->InitSubtreeRoot(pSubRoot);
    pSubRoot->m_vPosition = SVector3(0.0f, 0.0f, 0.0f);
    pSubRoot->m_qOrientation = SQuaternion(1.0f, 0.0f, 0.0f, 0.0f);
    m_aAttachedModelData.Add(pModelData);
    m_aAttachedSubRoots.Add(pSubRoot);
    pAttachBone->m_aChildren.Append(pSubRoot);
    pSubRoot->m_pParent = pAttachBone;
    MarkDirtyFlags(0x10000000);
    BindSubtreeToModel(pSubRoot, this, 0);
    return 1;
}
