// Function: je_render_005ad7c0
// Address:  0x005ad7c0 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:14:48.643Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ad7c0
/*
 * Notes:
 * CAuroraMeshNode::InitSharedSkin(CAuroraArray<CAuroraSharedSkin*>* pSkinList, CAuroraArray<CSkinSourceData*>* pDataList) is a mesh node initialization routine in Aurora_Renderer_D3D9.cpp that deduplicates shared GPU/skin resources across mesh nodes using parallel lookup arrays.
 * 
 * Key structures and offsets:
 * - CAuroraMeshNode: +0x04 CAuroraNodeData* m_pNodeData, +0x70 CAuroraSharedSkin* m_pSharedSkin.
 * - CAuroraNodeData: +0x00 unsigned char m_nNodeType (checked against bitmask 0x21 for skin/mesh node type), +0xF4 CSkinSourceData* m_pSkinData.
 * - CSkinSourceData: +0x120 int m_nDataKey (unique key used to match equivalent source data).
 * - CAuroraSharedSkin (0x60 bytes): +0x5C int m_nRefCount, with Initialize(CSkinSourceData*).
 * - CAuroraArray<T>: +0x00 T* m_pElement, +0x04 int m_nNum, +0x08 int m_nArraySize, with inline Add(const T&) growing capacity via Allocate(m_nArraySize ? m_nArraySize * 2 : 8).
 * 
 * Algorithm and side effects:
 * 1. Type-casts m_pNodeData using ((m_nNodeType & 0x21) == 0x21) and reads m_pSkinData. If NULL, returns false immediately.
 * 2. Scans pDataList for an entry whose m_nDataKey matches pSkinData->m_nDataKey. On a hit, assigns m_pSharedSkin = pSkinList->m_pElement[i], increments m_pSharedSkin->m_nRefCount, and terminates the loop.
 * 3. If no existing entry matches, allocates a new 0x60-byte CAuroraSharedSkin under an MSVC SEH frame, increments its reference count, initializes it with pSkinData, and appends m_pSharedSkin and pSkinData to pSkinList and pDataList respectively.
 * 4. Returns true whenever pSkinData is non-null.
 * 
 * Codegen notes:
 * - Declaring CAuroraArray<T>::Add(const T& elem) by const reference defers loading m_pSharedSkin until after Allocate(), preserving edi for this and esi for pSkinList across the call.
 */

#include <stddef.h>

template <class T>
class CAuroraArray {
public:
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    void Add(const T& elem) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = elem;
        m_nNum++;
    }
};

struct CSkinSourceData {
    unsigned char m_pad00[0x120];
    int m_nDataKey;
};

struct CAuroraNodeData {
    unsigned char m_nNodeType;
    unsigned char m_pad01[0xf3];
    CSkinSourceData* m_pSkinData;
};

class CAuroraSharedSkin {
public:
    unsigned char m_pad00[0x5c];
    int m_nRefCount;

    CAuroraSharedSkin();
    void Initialize(CSkinSourceData* pData);
};

class CAuroraMeshNode {
public:
    unsigned char m_pad00[0x4];
    CAuroraNodeData* m_pNodeData;
    unsigned char m_pad08[0x68];
    CAuroraSharedSkin* m_pSharedSkin;

    bool InitSharedSkin(CAuroraArray<CAuroraSharedSkin*>* pSkinList, CAuroraArray<CSkinSourceData*>* pDataList);
};

bool CAuroraMeshNode::InitSharedSkin(CAuroraArray<CAuroraSharedSkin*>* pSkinList, CAuroraArray<CSkinSourceData*>* pDataList) {
    CAuroraNodeData* pMeshData = ((m_pNodeData->m_nNodeType & 0x21) == 0x21) ? m_pNodeData : NULL;
    CSkinSourceData* pSkinData = pMeshData->m_pSkinData;
    bool bFound = false;

    if (pSkinData != NULL) {
        for (int i = 0; i < pDataList->m_nNum && !bFound; i++) {
            if (pSkinData->m_nDataKey == pDataList->m_pElement[i]->m_nDataKey) {
                m_pSharedSkin = pSkinList->m_pElement[i];
                m_pSharedSkin->m_nRefCount++;
                bFound = true;
            }
        }

        if (!bFound) {
            m_pSharedSkin = new CAuroraSharedSkin();
            m_pSharedSkin->m_nRefCount++;
            m_pSharedSkin->Initialize(pSkinData);
            pSkinList->Add(m_pSharedSkin);
            pDataList->Add(pSkinData);
        }

        bFound = true;
    }

    return bFound;
}
