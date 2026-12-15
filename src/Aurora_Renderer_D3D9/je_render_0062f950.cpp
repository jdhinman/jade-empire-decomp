// Function: je_render_0062f950
// Address:  0x0062f950 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:28:35.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f950
/*
 * Notes:
 * Model/animation render cache lookup and acquisition method in Aurora_Renderer_D3D9.cpp (Jade Empire D3D9 Aurora renderer subsystem).
 * 
 * Signature & Parameters:
 * - __thiscall on CRenderCacheList (this in ECX, 2 stack args, ret 0x8, returns CRenderCacheEntry* in EAX).
 * - pInstanceModel (arg1, [esp+0x18]): target model instance whose root node (+0x44) is validated against the cached entry.
 * - pTemplateModel (arg2, [esp+0x1c]): template/source model used to search or construct a CRenderCacheEntry.
 * 
 * Key Struct Offsets:
 * - CRenderCacheList+0x00: CRenderCacheEntry** m_pElements (CExoArrayList backing array).
 * - CRenderCacheEntry (size 0x14): +0x0c CRenderModel* m_pModel, +0x10 int m_nRefCount.
 * - CRenderModel+0x44: CRenderNode* m_pRootNode (node hierarchy pointer compared via IsHierarchyMatch).
 * 
 * Algorithm & Codegen:
 * 1. Calls FindEntry(pTemplateModel); if found (index != -1), retrieves m_pElements[index].
 * 2. Otherwise allocates new CRenderCacheEntry(pTemplateModel) under SEH state 0. If allocation fails or m_pModel is null, frees the entry and returns null; otherwise appends via CExoArrayList::Add(const T&).
 * 3. If both pEntry and pEntry->m_pModel are non-null, validates node hierarchy compatibility via IsHierarchyMatch(pInstanceModel->m_pRootNode, pEntry->m_pModel->m_pRootNode); increments m_nRefCount on match, or clears pEntry to null on mismatch.
 * 4. Scoping pAdded after operator new lets MSVC 7.1 merge both the new temporary and Add reference argument into the dead arg2 slot ([esp+0x1c]) with zero local frame allocation.
 */

struct CRenderNode {
    unsigned char m_pad00[0x64];
    CRenderNode* m_pParent;
};

struct CRenderModel {
    unsigned char m_pad00[0x44];
    CRenderNode* m_pRootNode;
};

class CRenderCacheEntry {
public:
    unsigned char m_pad00[0x0c];
    CRenderModel* m_pModel;
    int m_nRefCount;

    CRenderCacheEntry(CRenderModel* pModel);
    ~CRenderCacheEntry();
};

class CRenderCacheList {
public:
    CRenderCacheEntry** m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    int FindEntry(CRenderModel* pModel);
    void Add(CRenderCacheEntry* const& pEntry);
    bool IsHierarchyMatch(CRenderNode* pNodeA, CRenderNode* pNodeB);

    CRenderCacheEntry* AcquireEntry(CRenderModel* pInstanceModel, CRenderModel* pTemplateModel);
};

CRenderCacheEntry* CRenderCacheList::AcquireEntry(CRenderModel* pInstanceModel, CRenderModel* pTemplateModel) {
    CRenderCacheEntry* pEntry;
    int nIndex = FindEntry(pTemplateModel);
    if (nIndex != -1) {
        pEntry = m_pElements[nIndex];
    } else {
        pEntry = new CRenderCacheEntry(pTemplateModel);
        {
            CRenderCacheEntry* pAdded = pEntry;
            if (pEntry != 0) {
                if (pEntry->m_pModel != 0) {
                    Add(pAdded);
                } else {
                    delete pEntry;
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }

    if (pEntry != 0 && pEntry->m_pModel != 0) {
        if (!IsHierarchyMatch(pInstanceModel->m_pRootNode, pEntry->m_pModel->m_pRootNode)) {
            pEntry = 0;
        } else {
            pEntry->m_nRefCount++;
        }
    }

    return pEntry;
}
