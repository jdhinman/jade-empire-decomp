// Function: je_game_004bf130
// Address:  0x004bf130 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:36:50.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bf130
/*
 * Notes:
 * Restores previously saved mesh-layer override buffers for model layers 0xfe and 0xff on a creature visual object (BioWare_GameLogic.cpp), releases both heap buffers, and resets the saved-layer flag and 3D offset vector.
 * 
 * Parameters and Struct Layout (CCreatureVisual::RestoreSavedLayers, __thiscall, 0 stack args):
 * - +0x3e4: void* m_pSavedLayerFF (saved data buffer for layer 0xff).
 * - +0x3e8: void* m_pSavedLayerFE (saved data buffer for layer 0xfe).
 * - +0x3ec: int m_bHasSavedLayers (cleared to 0).
 * - +0x3f0: CVec3 m_vSavedOffset (12-byte vector reset to (0.0f, 0.0f, 0.0f)).
 * - +0x520: CModelInstance* m_pModel (vtable +0xc GetLayer(int) returns CModelLayer* with CMeshNode* m_pRootNode at +0x6c).
 * 
 * Algorithm and Side Effects:
 * - If m_pModel is non-null: queries layer 0xfe (pLayerFE) and layer 0xff (pLayerFF) via vtable +0xc.
 * - If pLayerFE and m_pSavedLayerFE are both non-null, calls RestoreLayerNodeData(pLayerFE->m_pRootNode, m_pSavedLayerFE, &nIndex) (0x004bf020) starting with nIndex = 0, frees m_pSavedLayerFE via operator delete[] (0x006b450d), and clears m_pSavedLayerFE = NULL.
 * - Repeats the same restore-and-free sequence for pLayerFF and m_pSavedLayerFF.
 * - Unconditionally clears m_bHasSavedLayers = 0 and assigns m_vSavedOffset = CVec3(0.0f, 0.0f, 0.0f).
 * 
 * Compiler Codegen Notes:
 * - Scoping int nIndex = 0 separately in each if block allows MSVC 7.1 (/O2) to coalesce both into [esp+0x0], while assigning temporary CVec3(0.0f, 0.0f, 0.0f) at [esp+0x4..0xf] reproduces the exact 0x10-byte stack frame and add esi, 0x3f0 / dword-by-dword zero-copy epilogue.
 */

struct CVec3 {
    float x, y, z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CMeshNode;

struct CModelLayer {
    unsigned char m_pad00[0x6c];
    CMeshNode* m_pRootNode; // +0x6c
};

struct CModelInstance {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual CModelLayer* GetLayer(int nLayerId);
};

struct CCreatureVisual {
    unsigned char m_pad00[0x3e4];
    void* m_pSavedLayerFF;    // +0x3e4
    void* m_pSavedLayerFE;    // +0x3e8
    int m_bHasSavedLayers;    // +0x3ec
    CVec3 m_vSavedOffset;     // +0x3f0
    unsigned char m_pad3FC[0x124];
    CModelInstance* m_pModel; // +0x520

    void RestoreLayerNodeData(CMeshNode* pNode, void* pSavedData, int* pIndex);
    void RestoreSavedLayers();
};

void CCreatureVisual::RestoreSavedLayers()
{
    if (m_pModel != 0) {
        CModelLayer* pLayerFE = m_pModel->GetLayer(0xfe);
        CModelLayer* pLayerFF = m_pModel->GetLayer(0xff);

        if (pLayerFE != 0 && m_pSavedLayerFE != 0) {
            int nIndex = 0;
            RestoreLayerNodeData(pLayerFE->m_pRootNode, m_pSavedLayerFE, &nIndex);
            delete[] (unsigned char*)m_pSavedLayerFE;
            m_pSavedLayerFE = 0;
        }

        if (pLayerFF != 0 && m_pSavedLayerFF != 0) {
            int nIndex = 0;
            RestoreLayerNodeData(pLayerFF->m_pRootNode, m_pSavedLayerFF, &nIndex);
            delete[] (unsigned char*)m_pSavedLayerFF;
            m_pSavedLayerFF = 0;
        }
    }

    m_bHasSavedLayers = 0;
    m_vSavedOffset = CVec3(0.0f, 0.0f, 0.0f);
}
