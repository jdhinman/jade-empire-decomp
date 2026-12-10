// Function: je_render_005b31a0
// Address:  0x005b31a0 (699 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:42:15.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b31a0
/*
 * Notes:
 * Role & Subsystem: FinalizeAuroraModel(CAuroraModel* pModel) in BioWare Aurora D3D9 model loader/renderer subsystem. Performs post-load finalization of a CAuroraModel hierarchy: binds node hierarchies, computes metrics and bounds, finalizes emitter mesh nodes, classifies transparency flags, transforms initial origin, and initializes model animation tracks.
 * 
 * Parameters & Key Offsets:
 * - pModel (CAuroraModel*): +0x44 m_pData44 (+0x84 short copied to +0x12a), +0x6c m_pRootNode, +0x70/+0x74 secondary roots, +0x78 m_vPos78 (CVector3), +0x12a m_wField12A, +0x174 m_nField174 (>0 sets flag 0x1000000), +0x17c/+0x180 m_pAnims/m_nAnimCount, +0x188/+0x18c m_pEmitterRoots/m_nEmitterRootCount, +0x1a8/+0x1b4 cached bounds copied from +0x1d0/+0x1dc, +0x24c m_nField24C.
 * - Key vtable slots: +0x58 ClearFlag, +0x5c SetFlag, +0xa4 TransformPoint(CVector3*, CVector3), +0x168 ComputeBoundingBox(CVector3*, CVector3*), +0x224 ResetDynamicState(int). CAuroraNode +0x78 GetMeshData().
 * 
 * Algorithm & Side Effects:
 * Processes primary and optional secondary node roots via ProcessNodeHierarchy, stores ComputeModelMetric, copies metadata word when present, updates flag 0x1000000, updates bounds/mesh lists, collects and finalizes mesh data for all emitter roots into a local CAuroraArray<CAuroraNode*>, toggles transparency flag 0x8000000 via HasTransparentNode, runs UpdateNodeFlags, computes and copies bounding boxes, sets flag 0x10000000, transforms m_vPos78, resets dynamic state, and initializes all animation tracks with zero translation and identity quaternion (1,0,0,0).
 * 
 * Compiler Codegen (MSVC 7.1 /O2 /EHsc):
 * Uses a 0x4c-byte SEH frame with 1 unwind state for CAuroraArray<CAuroraNode*>. Non-extern-C free in ~CAuroraArray emits the EH state -1 reset before cleanup. Uninitialized default CVector3() avoids redundant zero stores for vTransformed, while CQuaternion stores z/y/x/w in reverse field order.
 */

void AuroraFree(void* p);

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion(float fw, float fx, float fy, float fz) {
        z = fz;
        y = fy;
        x = fx;
        w = fw;
    }
};

template <typename T>
struct CAuroraArray {
    T* m_pData;
    int m_nNum;
    int m_nAllocated;

    CAuroraArray() {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
    ~CAuroraArray() {
        if (m_pData) {
            AuroraFree(m_pData);
        }
    }
};

struct CMeshData {
    void Finalize();
};

struct CAuroraNode {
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
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual CMeshData* GetMeshData(); // +0x78 (0x1e * 4)
};

struct CModelAnim {
    void InitPosition(CVector3* pPos, CQuaternion* pQuat);
    void InitOrientation(CVector3* pPos, CQuaternion* pQuat);
};

struct CModelExtraData {
    unsigned char m_pad00[0x84];
    unsigned short m_wField84;
};

struct CAuroraModel {
    unsigned char m_pad04[0x40];
    CModelExtraData* m_pData44;         // +0x44
    unsigned char m_pad48[0x24];
    CAuroraNode* m_pRootNode;           // +0x6c
    CAuroraNode* m_pNode70;             // +0x70
    CAuroraNode* m_pNode74;             // +0x74
    CVector3 m_vPos78;                  // +0x78..+0x83
    unsigned char m_pad84[0xa6];
    unsigned short m_wField12A;         // +0x12a
    unsigned char m_pad12C[0x48];
    int m_nField174;                    // +0x174
    unsigned char m_pad178[0x04];
    CModelAnim** m_pAnims;              // +0x17c
    int m_nAnimCount;                   // +0x180
    unsigned char m_pad184[0x04];
    CAuroraNode** m_pEmitterRoots;      // +0x188
    int m_nEmitterRootCount;            // +0x18c
    unsigned char m_pad190[0x18];
    CVector3 m_vBoundMin1A8;            // +0x1a8
    CVector3 m_vBoundMax1B4;            // +0x1b4
    unsigned char m_pad1C0[0x10];
    CVector3 m_vBoundMin1D0;            // +0x1d0
    CVector3 m_vBoundMax1DC;            // +0x1dc
    unsigned char m_pad1E8[0x64];
    int m_nField24C;                    // +0x24c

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
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void ClearFlag(unsigned int nFlag); // +0x58 (0x16 * 4)
    virtual void SetFlag(unsigned int nFlag);   // +0x5c (0x17 * 4)
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void TransformPoint(CVector3* pOut, CVector3 vIn); // +0xa4 (0x29 * 4)
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc3A();
    virtual void VFunc3B();
    virtual void VFunc3C();
    virtual void VFunc3D();
    virtual void VFunc3E();
    virtual void VFunc3F();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc4A();
    virtual void VFunc4B();
    virtual void VFunc4C();
    virtual void VFunc4D();
    virtual void VFunc4E();
    virtual void VFunc4F();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void ComputeBoundingBox(CVector3* pMax, CVector3* pMin); // +0x168 (0x5a * 4)
    virtual void VFunc5B();
    virtual void VFunc5C();
    virtual void VFunc5D();
    virtual void VFunc5E();
    virtual void VFunc5F();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc6A();
    virtual void VFunc6B();
    virtual void VFunc6C();
    virtual void VFunc6D();
    virtual void VFunc6E();
    virtual void VFunc6F();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc7A();
    virtual void VFunc7B();
    virtual void VFunc7C();
    virtual void VFunc7D();
    virtual void VFunc7E();
    virtual void VFunc7F();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual void VFunc83();
    virtual void VFunc84();
    virtual void VFunc85();
    virtual void VFunc86();
    virtual void VFunc87();
    virtual void VFunc88();
    virtual void ResetDynamicState(int bFlag); // +0x224 (0x89 * 4)

    int ComputeModelMetric(CAuroraNode* pNode);
    void UpdateBounds();
    void BuildMeshLists();
};

void ProcessNodeHierarchy(CAuroraNode* pNode, CAuroraModel* pModel, int bPrimary);
void CollectMeshNodes(CAuroraNode* pRoot, CAuroraArray<CAuroraNode*>* pOut);
bool HasTransparentNode(CAuroraNode* pRoot);
void UpdateNodeFlags(CAuroraNode* pRoot);

void FinalizeAuroraModel(CAuroraModel* pModel) {
    ProcessNodeHierarchy(pModel->m_pRootNode, pModel, 1);
    if (pModel->m_pNode70) {
        ProcessNodeHierarchy(pModel->m_pNode70, pModel, 0);
    }
    if (pModel->m_pNode74) {
        ProcessNodeHierarchy(pModel->m_pNode74, pModel, 0);
    }

    pModel->m_nField24C = pModel->ComputeModelMetric(pModel->m_pRootNode);
    if (pModel->m_pData44) {
        pModel->m_wField12A = pModel->m_pData44->m_wField84;
    }

    if (pModel->m_nField174 > 0) {
        pModel->SetFlag(0x1000000);
    } else {
        pModel->ClearFlag(0x1000000);
    }

    pModel->UpdateBounds();
    pModel->BuildMeshLists();

    CAuroraArray<CAuroraNode*> aNodes;
    for (int i = 0; i < pModel->m_nEmitterRootCount; i++) {
        aNodes.m_nNum = 0;
        CollectMeshNodes(pModel->m_pEmitterRoots[i], &aNodes);
        for (int j = 0; j < aNodes.m_nNum; j++) {
            if (aNodes.m_pData[j]->GetMeshData()) {
                aNodes.m_pData[j]->GetMeshData()->Finalize();
            }
        }
    }

    if (pModel->m_pRootNode && HasTransparentNode(pModel->m_pRootNode)) {
        pModel->SetFlag(0x8000000);
    } else {
        pModel->ClearFlag(0x8000000);
    }

    if (pModel->m_pRootNode) {
        UpdateNodeFlags(pModel->m_pRootNode);
    }

    CVector3 vMax(0.0f, 0.0f, 0.0f);
    CVector3 vMin(0.0f, 0.0f, 0.0f);
    pModel->ComputeBoundingBox(&vMax, &vMin);

    pModel->m_vBoundMin1A8 = pModel->m_vBoundMin1D0;
    pModel->m_vBoundMax1B4 = pModel->m_vBoundMax1DC;

    pModel->SetFlag(0x10000000);

    CVector3 vTransformed;
    pModel->TransformPoint(&vTransformed, pModel->m_vPos78);
    pModel->ResetDynamicState(0);

    CVector3 vZero(0.0f, 0.0f, 0.0f);
    CQuaternion qIdent(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < pModel->m_nAnimCount; i++) {
        pModel->m_pAnims[i]->InitPosition(&vZero, &qIdent);
        pModel->m_pAnims[i]->InitOrientation(&vZero, &qIdent);
    }
}
