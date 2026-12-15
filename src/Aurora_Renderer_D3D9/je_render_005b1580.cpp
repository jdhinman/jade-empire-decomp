// Function: je_render_005b1580
// Address:  0x005b1580 (485 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:26:18.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1580
/*
 * Notes:
 * Replaces override textures across all mesh nodes of an Aurora render model (CAurModel::ReplaceTextures) by matching each mesh's texture ID against a caller-supplied list.
 * 
 * Parameters & Key Offsets:
 * - this (CAurModel*): reads root scene node pointer m_pRootNode at +0x6c.
 * - aOldIds (const CExoArrayList<int>&): texture IDs to match against CAurMeshData+0xfc (via CAurMesh+0x04).
 * - aNewNames (const CExoArrayList<const char*>&): replacement texture names loaded via g_pTextureManager->LoadTexture.
 * 
 * Algorithm & Side Effects:
 * 1. Returns true immediately if aOldIds.m_nNum == 0.
 * 2. Collects all hierarchy nodes starting from m_pRootNode into a local CExoArrayList<CAurNode*> under SEH state 0, and constructs a local CExoArrayList<CTexture*> under SEH state 1.
 * 3. Resolves each non-null name in aNewNames via g_pTextureManager->LoadTexture, clearing bResult to false if any lookup returns null, and appends the pointer (or null) to aNewTextures (doubling capacity from initial size 8).
 * 4. For each node returning non-null from virtual AsMesh() (vtable +0x54), finds the last matching index in aOldIds. When found, decrements refcount (+0x5c) on any existing CAurMesh::m_pOverrideTexture (+0x70), deleting it if zero, installs the replacement texture, and increments its refcount if non-null.
 * 
 * Codegen Notes:
 * - Defining CExoArrayList<T>::Allocate in the same TU enables MSVC 7.1 alias analysis to enregister aNewTextures.m_nNum (esi) and m_nArraySize (edi) across LoadTexture calls; hoisting pMesh->m_pMeshData before the inner scan matches the exact 155-instruction stream and 0x1c stack frame.
 */

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        T* pOld = m_pElements;
        int nCount = (nSize < m_nNum) ? nSize : m_nNum;
        if (nSize != 0) {
            m_pElements = new T[nSize];
            if (m_pElements != 0) {
                m_nArraySize = nSize;
            } else {
                m_pElements = pOld;
                return;
            }
        } else {
            m_nArraySize = 0;
            m_pElements = 0;
        }
        for (int i = 0; i < nCount; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
    }

    void Add(T val) {
        if (m_nNum == m_nArraySize) {
            int nNewSize = m_nArraySize * 2;
            if (m_nArraySize == 0) {
                nNewSize = 8;
            }
            Allocate(nNewSize);
        }
        m_pElements[m_nNum] = val;
        m_nNum++;
    }
};

class CTexture {
public:
    unsigned char m_padHeader[0x5c];
    int m_nRefCount;

    ~CTexture();
};

class CTextureManager {
public:
    CTexture* LoadTexture(const char* szName);
};

extern CTextureManager* g_pTextureManager;

struct CAurMeshData {
    unsigned char m_padHeader[0xfc];
    int m_nTextureId;
};

class CAurMesh {
public:
    unsigned char m_padBase[4];
    CAurMeshData* m_pMeshData;      // +0x04
    unsigned char m_padBody[0x68];
    CTexture* m_pOverrideTexture;   // +0x70
};

class CAurNode {
public:
    virtual void SlotReserved0();
    virtual void SlotReserved1();
    virtual void SlotReserved2();
    virtual void SlotReserved3();
    virtual void SlotReserved4();
    virtual void SlotReserved5();
    virtual void SlotReserved6();
    virtual void SlotReserved7();
    virtual void SlotReserved8();
    virtual void SlotReserved9();
    virtual void SlotReserved10();
    virtual void SlotReserved11();
    virtual void SlotReserved12();
    virtual void SlotReserved13();
    virtual void SlotReserved14();
    virtual void SlotReserved15();
    virtual void SlotReserved16();
    virtual void SlotReserved17();
    virtual void SlotReserved18();
    virtual void SlotReserved19();
    virtual void SlotReserved20();
    virtual CAurMesh* AsMesh();
};

extern void __cdecl CollectModelNodes(CAurNode* pRoot, CExoArrayList<CAurNode*>* pOutNodes);

class CAurModel {
public:
    unsigned char m_padHeader[0x6c];
    CAurNode* m_pRootNode;

    bool ReplaceTextures(const CExoArrayList<int>& aOldIds, const CExoArrayList<const char*>& aNewNames);
};

bool CAurModel::ReplaceTextures(const CExoArrayList<int>& aOldIds, const CExoArrayList<const char*>& aNewNames) {
    bool bResult = true;
    if (aOldIds.m_nNum != 0) {
        CExoArrayList<CAurNode*> aNodes;
        CExoArrayList<CTexture*> aNewTextures;

        CollectModelNodes(m_pRootNode, &aNodes);

        for (int i = 0; i < aNewNames.m_nNum; i++) {
            const char* szName = aNewNames.m_pElements[i];
            if (szName != 0) {
                CTexture* pTex = g_pTextureManager->LoadTexture(szName);
                if (pTex == 0) {
                    bResult = false;
                }
                aNewTextures.Add(pTex);
            } else {
                aNewTextures.Add(0);
            }
        }

        for (int i = 0; i < aNodes.m_nNum; i++) {
            CAurMesh* pMesh = aNodes.m_pElements[i]->AsMesh();
            if (pMesh != 0) {
                CAurMeshData* pMeshData = pMesh->m_pMeshData;
                int nMatchIdx = -1;
                for (int j = 0; j < aOldIds.m_nNum; j++) {
                    if (pMeshData->m_nTextureId == aOldIds.m_pElements[j]) {
                        nMatchIdx = j;
                    }
                }
                if (nMatchIdx != -1) {
                    if (pMesh->m_pOverrideTexture != 0) {
                        pMesh->m_pOverrideTexture->m_nRefCount--;
                        if (pMesh->m_pOverrideTexture->m_nRefCount == 0) {
                            delete pMesh->m_pOverrideTexture;
                        }
                    }
                    pMesh->m_pOverrideTexture = aNewTextures.m_pElements[nMatchIdx];
                    if (pMesh->m_pOverrideTexture != 0) {
                        pMesh->m_pOverrideTexture->m_nRefCount++;
                    }
                }
            }
        }
    }
    return bResult;
}
