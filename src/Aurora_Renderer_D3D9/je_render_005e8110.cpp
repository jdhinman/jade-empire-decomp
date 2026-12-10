// Function: je_render_005e8110
// Address:  0x005e8110 (327 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:16:31.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8110
/*
 * Notes:
 * CSceneRoom::IntersectModels (Aurora_Renderer_D3D9.cpp, 0x005E8110) casts a line segment from vStart to vEnd against both scene model lists owned by a room, progressively shortening vEnd to the closest hit point and returning the winning CSceneModel pointer.
 * 
 * Parameters (__thiscall, ret 0x20):
 * - this (ECX): CSceneRoom containing two 12-byte CModelList arrays (m_modelLists[2]) at offsets +0x408 and +0x414.
 * - vStart (esp+0x4, 12 B), vEnd (esp+0x10, 12 B): segment endpoints passed by value as POD CVector3; vEnd is updated in place whenever a closer intersection is found.
 * - pOutHit (esp+0x1C): optional output pointer receiving the final vEnd hit position when a hit occurs.
 * - pCtx (esp+0x20): SRaycastContext with m_ignoreList at +0x4C (pointer at +0x4C, count at +0x50) and m_bSkipTransparent at +0xA0.
 * 
 * Algorithm and filtering:
 * For each of the two model lists and each CSceneModel* entry:
 * 1. If m_pRenderData (+0x44) is non-null, skips models with bit 0 (m_bHidden), virtual HasModelFlag(4) (vtable +0x60), bit 1 (m_bNoCollide), or bit 7 (m_bDisabled) set in the 16-bit flags word at +0x50.
 * 2. If pCtx->m_bSkipTransparent is non-zero and bit 2 (m_bTransparent) is set, skips the model.
 * 3. Skips any model present in pCtx->m_ignoreList (full linear scan counting matches).
 * 4. Invokes virtual IntersectRay(vStart, vEnd, &vEnd, pCtx) (vtable +0xD8); on non-null return, records pHitModel.
 * 5. After scanning both lists, writes *pOutHit = vEnd if pHitModel and pOutHit are both non-null, and returns pHitModel.
 * 
 * Codegen notes:
 * Using uint16_t bitfields with explicit `(bool)` accessors and nesting CSceneModel::GetDisabled() inside the m_pRenderData != 0 block reproduces MSVC 7.1's CSE'd `mov cx, WORD PTR [eax+0x50]`, `shr dl, 1; test dl, 1`, and `shr cl, 7; and cl, 1; test cl, cl` sequence along with POD CVector3 stack copies for a 100% match.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CSceneModel;

struct CModelList {
    CSceneModel** m_pData;
    int m_nCount;
    int m_nAllocated;

    int Contains(CSceneModel* pModel) const
    {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == pModel) {
                ++nMatches;
            }
        }
        return nMatches;
    }
};

struct SModelRenderData {
    uint32_t m_pad00[0x50 / 4];
    uint16_t m_bHidden : 1;
    uint16_t m_bNoCollide : 1;
    uint16_t m_bTransparent : 1;
    uint16_t m_nReserved : 4;
    uint16_t m_bDisabled : 1;

    bool IsHidden() const { return (bool)m_bHidden; }
    bool IsNoCollide() const { return (bool)m_bNoCollide; }
    bool IsTransparent() const { return (bool)m_bTransparent; }
    bool IsDisabled() const { return (bool)m_bDisabled; }
};

struct SRaycastContext {
    uint32_t m_pad00[0x4C / 4];
    CModelList m_ignoreList;     // 0x4C (m_pData at +0x4C, m_nCount at +0x50)
    uint32_t m_pad58[(0xA0 - 0x58) / 4];
    uint8_t m_bSkipTransparent;  // 0xA0
};

class CSceneModel {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual bool HasModelFlag(int nFlag); // +0x60 (slot 24)
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual CSceneModel* IntersectRay(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastContext* pCtx); // +0xD8 (slot 54)

    uint32_t m_pad04[(0x44 - 0x04) / 4];
    SModelRenderData* m_pRenderData; // 0x44

    bool GetDisabled() const
    {
        if (m_pRenderData) {
            return m_pRenderData->IsDisabled();
        }
        return false;
    }
};

class CSceneRoom {
public:
    uint32_t m_pad00[0x408 / 4];
    CModelList m_modelLists[2]; // 0x408, 0x414

    CSceneModel* IntersectModels(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastContext* pCtx);
};

CSceneModel* CSceneRoom::IntersectModels(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastContext* pCtx)
{
    CSceneModel* pHitModel = 0;

    for (int nList = 0; nList < 2; ++nList) {
        for (int i = 0; i < m_modelLists[nList].m_nCount; ++i) {
            CSceneModel* pModel = m_modelLists[nList].m_pData[i];
            if (pModel->m_pRenderData != 0) {
                if (pModel->m_pRenderData->IsHidden()) {
                    continue;
                }
                if (pModel->HasModelFlag(4)) {
                    continue;
                }
                if (pModel->m_pRenderData->IsNoCollide()) {
                    continue;
                }
                if (pModel->GetDisabled()) {
                    continue;
                }
            }
            if (pCtx->m_bSkipTransparent && pModel->m_pRenderData != 0 && pModel->m_pRenderData->IsTransparent()) {
                continue;
            }
            if (pCtx->m_ignoreList.Contains(pModel)) {
                continue;
            }
            CSceneModel* pResult = pModel->IntersectRay(vStart, vEnd, &vEnd, pCtx);
            if (pResult != 0) {
                pHitModel = pResult;
            }
        }
    }

    if (pHitModel != 0 && pOutHit != 0) {
        *pOutHit = vEnd;
    }

    return pHitModel;
}
