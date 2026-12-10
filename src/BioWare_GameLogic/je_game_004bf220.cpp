// Function: je_game_004bf220
// Address:  0x004bf220 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:32:33.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bf220
/*
 * Notes:
 * CCreature::IlluminationSet (from .\ccreature.cpp, around lines 16012-16025) configures per-node self-illumination color tinting on a creature's head and body model parts in the Jade Empire game logic subsystem.
 * 
 * Parameters: takes a by-value 12-byte RGB CVector3 vColor and a float fAmount. It first calls IlluminationReset() to release any previously allocated illumination backup arrays. If fAmount <= 0.0f, it clears m_fIlluminationAmount (offset +0x3EC) to 0.0f and zeroes all three components of the local vColor before storing m_vIlluminationColor (offset +0x3F0).
 * 
 * When fAmount > 0.0f and m_pAppearanceModel (offset +0x520) is non-null, it retrieves the head (part ID 254) and body (part ID 255) CModelPart objects via CAppearanceModel::GetPart (vtable +0x0C). For each non-null part, it counts mesh hierarchy nodes from pPart->m_pRootNode (offset +0x6C) using CountModelNodes. When the count is positive, it allocates a CVector3 array of nNodes * 12 bytes via malloc into m_pHeadModelPartIllumination (offset +0x3E8) or m_pBodyModelPartIllumination (offset +0x3E4), invoking CExoErrorHandler::AssertFailed on allocation failure, and traverses the hierarchy via ApplyIlluminationToNodes with a local zero-initialized node index to save/apply colors. Finally it records m_fIlluminationAmount = fAmount and assigns m_vIlluminationColor = vColor. Under MSVC 7.1 /O2, fAmount <= 0.0f emits fcomp 0.0f / fnstsw / test ah, 0x41 / jp, and nNodes * sizeof(CVector3) folds to lea eax, [eax+eax*2]; shl eax, 2.
 */

#include <stdlib.h>

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct CVector3 {
    float x;
    float y;
    float z;
};

struct SModelNode;

class CModelPart {
public:
    int m_nPad0[27];
    SModelNode* m_pRootNode;
};

class CAppearanceModel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CModelPart* GetPart(int nPartId);
};

class CCreature {
public:
    int m_nPad0[249];
    CVector3* m_pBodyModelPartIllumination;
    CVector3* m_pHeadModelPartIllumination;
    float m_fIlluminationAmount;
    CVector3 m_vIlluminationColor;
    int m_nPad3FC[73];
    CAppearanceModel* m_pAppearanceModel;

    void IlluminationReset();
    unsigned int CountModelNodes(SModelNode* pNode);
    void ApplyIlluminationToNodes(SModelNode* pNode, CVector3* pColor, CVector3* pArray, unsigned int* pIndex);
    void IlluminationSet(CVector3 vColor, float fAmount);
};

void CCreature::IlluminationSet(CVector3 vColor, float fAmount) {
    IlluminationReset();
    if (fAmount <= 0.0f) {
        m_fIlluminationAmount = 0.0f;
        vColor.x = 0.0f;
        vColor.y = 0.0f;
        vColor.z = 0.0f;
    } else {
        if (m_pAppearanceModel != 0) {
            CModelPart* pHead = m_pAppearanceModel->GetPart(254);
            CModelPart* pBody = m_pAppearanceModel->GetPart(255);
            if (pHead != 0) {
                unsigned int nHeadNodes = CountModelNodes(pHead->m_pRootNode);
                if (nHeadNodes > 0) {
                    m_pHeadModelPartIllumination = (CVector3*)malloc(nHeadNodes * sizeof(CVector3));
                    if (m_pHeadModelPartIllumination == 0) {
                        g_pExoBase->m_pErrorHandler->AssertFailed(16012, ".\\ccreature.cpp", "CCreature::IlluminationSet : failed to allocate memory for m_pHeadModelPartIllumination");
                    }
                    unsigned int nIdx = 0;
                    ApplyIlluminationToNodes(pHead->m_pRootNode, &vColor, m_pHeadModelPartIllumination, &nIdx);
                }
            }
            if (pBody != 0) {
                unsigned int nBodyNodes = CountModelNodes(pBody->m_pRootNode);
                if (nBodyNodes > 0) {
                    m_pBodyModelPartIllumination = (CVector3*)malloc(nBodyNodes * sizeof(CVector3));
                    if (m_pBodyModelPartIllumination == 0) {
                        g_pExoBase->m_pErrorHandler->AssertFailed(16025, ".\\ccreature.cpp", "CCreature::IlluminationSet : failed to allocate memory for m_pBodyModelPartIllumination");
                    }
                    unsigned int nIdx = 0;
                    ApplyIlluminationToNodes(pBody->m_pRootNode, &vColor, m_pBodyModelPartIllumination, &nIdx);
                }
            }
        }
        m_fIlluminationAmount = fAmount;
    }
    m_vIlluminationColor = vColor;
}
