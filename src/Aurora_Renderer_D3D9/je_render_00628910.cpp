// Function: je_render_00628910
// Address:  0x00628910 (835 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:02:28.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628910
/*
 * Notes:
 * CAuroraModelLoader::LoadModelBinary(CAuroraModel* pModel, void* pVertData, uint32_t nResSize) performs in-place binary pointer relocation, supermodel linkage, and D3D9 vertex buffer allocation/upload for a freshly loaded Aurora binary model resource.
 * 
 * Key struct layout (CAuroraModel):
 * - +0x00 / +0x04: render and destroy function pointers installed at load time
 * - +0x28: CAuroraModelNode* m_pRootNode
 * - +0x48: uint32_t m_nResSize; +0x4c: uint8_t m_nFlags (OR'd with 0x80)
 * - +0x58 / +0x5c: CAuroraAnim** m_ppAnims and int m_nAnimCount
 * - +0x64: CAuroraModel* m_pSuperModel; +0x8c: char m_szSuperModelName[32]
 * - +0xac: optional auxiliary pointer; +0xb0: uint32_t m_nVertDataOffset (replaced with default vertex buffer ID after upload)
 * - +0xb4: int* m_pVertBufIds (12-element 4x3 vertex buffer handle table)
 * - +0xc0 / +0xc4: char** m_ppNames and int m_nNameCount
 * - +0xd0 / +0xd4: CAuroraMeshEntry* m_pMeshEntries (0x24-byte entries) and int m_nMeshEntryCount
 * 
 * Algorithm & side effects:
 * 1. Initializes m_nResSize and flags, resolves m_pSuperModel via FindLoadedModel() when g_bLoadSuperModel is enabled, registers pModel as a child model, and calls ResetBuffers().
 * 2. Zeroes the three global 4x3 staging arrays (g_aVertBufSizes, g_aVertBufOffsets, g_aVertBufPtrs).
 * 3. Relocates relative file offsets to in-memory pointers by adding pModel base for node names, animations (calling FixupAnimation on each), mesh entries (relocating offsets +0x00 and +0x04), auxiliary +0xac pointer, and root node (calling FixupNodeHierarchy, which populates g_aVertBufSizes).
 * 4. Installs render/destroy callbacks, allocates m_pVertBufIds[12], creates and locks D3D9 vertex buffers for each non-zero [4][3] bucket with usage flags {0x40, 0x42, 0x80}, uploads vertices via UploadModelVertices(), unlocks and registers each allocated buffer, calls FinalizeLoadedModel(), and returns pModel.
 * 
 * Compiler notes:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7). The 4x3 zeroing loop fully unrolls across eax/ecx/edx, and capturing nBufId in a local before LockVertexBuffer reproduces the exact scratch register phase through the epilogue.
 */

#include "je_common.h"

struct CAuroraModel;
struct CAuroraModelNode;
struct CAuroraAnim;

struct CAuroraMeshEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    unsigned char m_pad08[0x1c]; // total 0x24

    void Relocate(uint32_t nBase) {
        m_nField00 += nBase;
        m_nField04 += nBase;
    }
};

struct CAuroraModel {
    void (*m_pfnRender)();            // +0x00
    void (*m_pfnDestroy)();           // +0x04
    unsigned char m_pad08[0x20];
    CAuroraModelNode* m_pRootNode;    // +0x28
    unsigned char m_pad2C[0x1c];
    uint32_t m_nResSize;              // +0x48
    uint8_t m_nFlags;                 // +0x4c
    unsigned char m_pad4D[0x0b];
    CAuroraAnim** m_ppAnims;          // +0x58
    int m_nAnimCount;                 // +0x5c
    unsigned char m_pad60[0x04];
    CAuroraModel* m_pSuperModel;      // +0x64
    unsigned char m_pad68[0x24];
    char m_szSuperModelName[0x20];    // +0x8c
    void* m_pFieldAC;                 // +0xac
    uint32_t m_nVertDataOffset;       // +0xb0
    int* m_pVertBufIds;               // +0xb4
    unsigned char m_padB8[0x08];
    char** m_ppNames;                 // +0xc0
    int m_nNameCount;                 // +0xc4
    unsigned char m_padC8[0x08];
    CAuroraMeshEntry* m_pMeshEntries; // +0xd0
    int m_nMeshEntryCount;            // +0xd4

    uint8_t GetInitialFlags();
    void AddChildModel(CAuroraModel* pChild);
    void ResetBuffers();
    void RegisterVertexBuffer(int nBufId);
};

extern int g_bLoadSuperModel;
extern uint32_t g_aVertBufOffsets[4][3];
extern void* g_aVertBufPtrs[4][3];
extern uint32_t g_aVertBufSizes[4][3];

extern "C" {
    CAuroraModel* __cdecl FindLoadedModel(const char* szName);
    void __cdecl CreateVertexBuffer(int nParam0, uint32_t nSize, int nUsage, int nParam3, int* pOutId);
    void* __cdecl LockVertexBuffer(int nBufId, int nParam1, int nParam2, int nParam3);
    void __cdecl UploadModelVertices(CAuroraModelNode* pRoot, void* pVertData);
    void __cdecl UnlockVertexBuffer(int nBufId);
    void __cdecl FinalizeLoadedModel(CAuroraModel* pModel);
    void __cdecl ModelRenderCallback();
    void __cdecl ModelDestroyCallback();
}

template <typename T>
inline void RelocateOffset(T*& pPtr, void* pBase) {
    *(uint32_t*)&pPtr += (uint32_t)pBase;
}

struct CAuroraModelLoader {
    void FixupAnimation(CAuroraAnim* pAnim, CAuroraModel* pModel, void* pVertData);
    void FixupNodeHierarchy(CAuroraModelNode* pRoot, CAuroraModel* pModel, void* pVertData);
    CAuroraModel* LoadModelBinary(CAuroraModel* pModel, void* pVertData, uint32_t nResSize);
};

CAuroraModel* CAuroraModelLoader::LoadModelBinary(CAuroraModel* pModel, void* pVertData, uint32_t nResSize) {
    pModel->m_nResSize = nResSize;
    pModel->m_nFlags = pModel->GetInitialFlags() | 0x80;

    if (g_bLoadSuperModel != 0) {
        pModel->m_pSuperModel = FindLoadedModel(pModel->m_szSuperModelName);
        if (pModel->m_pSuperModel != 0) {
            pModel->m_pSuperModel->AddChildModel(pModel);
        }
    } else {
        pModel->m_pSuperModel = 0;
    }

    pModel->ResetBuffers();

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            g_aVertBufSizes[i][j] = 0;
            g_aVertBufOffsets[i][j] = 0;
            g_aVertBufPtrs[i][j] = 0;
        }
    }

    if (pModel->m_nNameCount != 0) {
        pModel->m_ppNames = (char**)((uint32_t)pModel->m_ppNames + (uint32_t)pModel);
    } else {
        pModel->m_ppNames = 0;
    }
    for (int i = 0; i < pModel->m_nNameCount; i++) {
        RelocateOffset(pModel->m_ppNames[i], pModel);
    }

    if (pModel->m_nAnimCount != 0) {
        pModel->m_ppAnims = (CAuroraAnim**)((uint32_t)pModel->m_ppAnims + (uint32_t)pModel);
    } else {
        pModel->m_ppAnims = 0;
    }
    for (int i = 0; i < pModel->m_nAnimCount; i++) {
        *(uint32_t*)&pModel->m_ppAnims[i] += (uint32_t)pModel;
        FixupAnimation(pModel->m_ppAnims[i], pModel, pVertData);
    }

    if (pModel->m_nMeshEntryCount != 0) {
        pModel->m_pMeshEntries = (CAuroraMeshEntry*)((uint32_t)pModel->m_pMeshEntries + (uint32_t)pModel);
    } else {
        pModel->m_pMeshEntries = 0;
    }
    for (int i = 0; i < pModel->m_nMeshEntryCount; i++) {
        pModel->m_pMeshEntries[i].Relocate((uint32_t)pModel);
    }

    if (pModel->m_pFieldAC != 0) {
        pModel->m_pFieldAC = (void*)((uint32_t)pModel->m_pFieldAC + (uint32_t)pModel);
    }

    pModel->m_pRootNode = (CAuroraModelNode*)((uint32_t)pModel->m_pRootNode + (uint32_t)pModel);
    FixupNodeHierarchy(pModel->m_pRootNode, pModel, pVertData);

    pModel->m_pfnRender = ModelRenderCallback;
    pModel->m_pfnDestroy = ModelDestroyCallback;
    pModel->m_pVertBufIds = new int[12];

    int aBufUsage[3];
    aBufUsage[0] = 0x40;
    aBufUsage[1] = 0x42;
    aBufUsage[2] = 0x80;

    int nDefaultIdx = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (g_aVertBufSizes[i][j] == 0) {
                pModel->m_pVertBufIds[i * 3 + j] = -1;
                g_aVertBufPtrs[i][j] = 0;
            } else {
                if (i == 0) {
                    nDefaultIdx = j;
                }
                CreateVertexBuffer(0, g_aVertBufSizes[i][j], aBufUsage[j], 0, &pModel->m_pVertBufIds[i * 3 + j]);
                int nBufId = pModel->m_pVertBufIds[i * 3 + j];
                g_aVertBufPtrs[i][j] = LockVertexBuffer(nBufId, 0, 0, 0);
            }
        }
    }

    int nFirstBuf = pModel->m_pVertBufIds[nDefaultIdx];
    uint32_t nVertOff = pModel->m_nVertDataOffset;
    pModel->m_nVertDataOffset = (uint32_t)nFirstBuf;
    UploadModelVertices(pModel->m_pRootNode, (void*)(nVertOff + (uint32_t)pVertData));

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (g_aVertBufSizes[i][j] > 0) {
                UnlockVertexBuffer(pModel->m_pVertBufIds[i * 3 + j]);
                pModel->RegisterVertexBuffer(pModel->m_pVertBufIds[i * 3 + j]);
            }
        }
    }

    FinalizeLoadedModel(pModel);
    return pModel;
}
