// Function: je_render_00627ed0
// Address:  0x00627ed0 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:18:45.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627ed0
/*
 * Notes:
 * RelocateSkinNode fixes up binary MDL offset pointers for an Aurora skinned mesh node (CAurSkinNode) after loading raw model data into memory, hashes all bone names, and invokes skin buffer initialization.
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora binary MDL loader / rendering subsystem (__stdcall, cleans 0x0C bytes via ret 0xC).
 * - Takes CAurSkinNode* pNode, unsigned int nModelBase (base address of the loaded model buffer), and unsigned int nRawBase (forwarded to RelocateMeshNode).
 * 
 * Key Struct Layout & Offsets:
 * - Five contiguous 12-byte CExoArrayList<T> members starting at +0x40:
 *   - +0x40: m_aBoneHashes (CExoArrayList<unsigned int>)
 *   - +0x4C: m_aQBoneRefInv (quaternion inverse bone refs)
 *   - +0x58: m_aTBoneRefInv (translation inverse bone refs)
 *   - +0x64: m_aBoneMap (bone index map)
 *   - +0x70: m_aBoneNames (CExoArrayList<const char*>)
 * 
 * Algorithm & Side Effects:
 * - Calls RelocateMeshNode(pNode, nModelBase, nRawBase) (0x628490) to fix up base mesh node fields.
 * - For each of the five CExoArrayList members, adds nModelBase to m_pElement if m_nNum != 0, otherwise nulls m_pElement; for m_aBoneNames, also adds nModelBase to each string pointer entry.
 * - Iterates backwards over nIdx from m_aBoneNames.m_nNum - 1 down to 0, populating m_aBoneHashes[nIdx] = HashBoneName(m_aBoneNames[nIdx]) (0x59CD00).
 * - Calls pNode->BuildSkinBuffers(pNode) (0x5AB7B0).
 * 
 * Compiler Codegen Notes:
 * - Indexing m_aBoneHashes and m_aBoneNames through CExoArrayList::operator[] (returning T&) causes MSVC 7.1 (/O2) to evaluate &m_aBoneHashes[nIdx] into edi across HashBoneName, forcing ebp to hold 0 and reproducing all 71 instructions identically.
 */

extern "C" unsigned int HashBoneName(const char* szName);

template <class T>
struct CExoArrayList {
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;

    T& operator[](int nIndex) { return m_pElement[nIndex]; }
};

struct CAurSkinNode {
    unsigned char m_pad00[0x40];
    CExoArrayList<unsigned int> m_aBoneHashes;
    CExoArrayList<unsigned int> m_aQBoneRefInv;
    CExoArrayList<unsigned int> m_aTBoneRefInv;
    CExoArrayList<unsigned int> m_aBoneMap;
    CExoArrayList<const char*> m_aBoneNames;

    void BuildSkinBuffers(CAurSkinNode* pSelf);
};

extern void __stdcall RelocateMeshNode(CAurSkinNode* pNode, unsigned int nModelBase, unsigned int nRawBase);

void __stdcall RelocateSkinNode(CAurSkinNode* pNode, unsigned int nModelBase, unsigned int nRawBase)
{
    RelocateMeshNode(pNode, nModelBase, nRawBase);

    if (pNode->m_aBoneNames.m_nNum != 0)
    {
        pNode->m_aBoneNames.m_pElement = (const char**)((unsigned int)pNode->m_aBoneNames.m_pElement + nModelBase);
        for (int i = 0; i < pNode->m_aBoneNames.m_nNum; ++i)
        {
            pNode->m_aBoneNames.m_pElement[i] = (const char*)((unsigned int)pNode->m_aBoneNames.m_pElement[i] + nModelBase);
        }
    }
    else
    {
        pNode->m_aBoneNames.m_pElement = 0;
    }

    if (pNode->m_aQBoneRefInv.m_nNum != 0)
    {
        pNode->m_aQBoneRefInv.m_pElement = (unsigned int*)((unsigned int)pNode->m_aQBoneRefInv.m_pElement + nModelBase);
    }
    else
    {
        pNode->m_aQBoneRefInv.m_pElement = 0;
    }

    if (pNode->m_aTBoneRefInv.m_nNum != 0)
    {
        pNode->m_aTBoneRefInv.m_pElement = (unsigned int*)((unsigned int)pNode->m_aTBoneRefInv.m_pElement + nModelBase);
    }
    else
    {
        pNode->m_aTBoneRefInv.m_pElement = 0;
    }

    if (pNode->m_aBoneMap.m_nNum != 0)
    {
        pNode->m_aBoneMap.m_pElement = (unsigned int*)((unsigned int)pNode->m_aBoneMap.m_pElement + nModelBase);
    }
    else
    {
        pNode->m_aBoneMap.m_pElement = 0;
    }

    if (pNode->m_aBoneHashes.m_nNum != 0)
    {
        pNode->m_aBoneHashes.m_pElement = (unsigned int*)((unsigned int)pNode->m_aBoneHashes.m_pElement + nModelBase);
    }
    else
    {
        pNode->m_aBoneHashes.m_pElement = 0;
    }

    int nIdx = pNode->m_aBoneNames.m_nNum;
    while (nIdx != 0)
    {
        --nIdx;
        pNode->m_aBoneHashes[nIdx] = HashBoneName(pNode->m_aBoneNames[nIdx]);
    }

    pNode->BuildSkinBuffers(pNode);
}
