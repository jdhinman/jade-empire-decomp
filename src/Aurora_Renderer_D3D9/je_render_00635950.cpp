// Function: je_render_00635950
// Address:  0x00635950 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:12:34.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00635950
/*
 * Notes:
 * ReleaseAllRenderResources (Aurora D3D9 renderer / global resource teardown subsystem) destroys every dynamically allocated render resource object stored in two global CExoArrayList pointer arrays and frees both backing buffers.
 * 
 * Globals & Struct Layout:
 * - g_aPrimaryResources (0x7EE110): CExoArrayList<CAurRenderResource*> (m_pElements at 0x7EE110, m_nNumElements at 0x7EE114, m_nArraySize at 0x7EE118).
 * - g_aSecondaryResources (0x7EE1CC): CExoArrayList<CAurRenderResource*> (m_pElements at 0x7EE1CC, m_nNumElements at 0x7EE1D0, m_nArraySize at 0x7EE1D4).
 * - CAurRenderResource: polymorphic class with virtual deleting destructor at vtable slot 0 (invoked with flag 1).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i = 0..g_aPrimaryResources.m_nNumElements - 1 and calls delete on each non-null pointer via its virtual deleting destructor.
 * 2. Calls g_aPrimaryResources.SetSize(0) (which inlines Allocate(0), freeing the old backing array via operator delete[] at 0x6B2306 if non-null, nulling m_pElements, and resetting m_nArraySize and m_nNumElements to 0).
 * 3. Repeats the exact same element-deletion and SetSize(0) teardown for g_aSecondaryResources.
 * 
 * Compiler Codegen Notes:
 * Inlining CExoArrayList::SetSize(0) / Allocate(0) reproduces the exact branchless (m_nNumElements > 0 ? 0 : m_nNumElements) setg/sub/and idiom, dead-copy loop structure, and Pentium 4 (/G7) 16-byte loop alignment padding before the second copy loop.
 */

#include "je_common.h"

class CAurRenderResource {
public:
    virtual ~CAurRenderResource();
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize) {
        T* pOld = m_pElements;
        m_nArraySize = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int32_t nCopy = (m_nNumElements > nSize) ? nSize : m_nNumElements;
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nNumElements = nCopy;
    }

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nNumElements = nSize;
    }
};

extern CExoArrayList<CAurRenderResource*> g_aPrimaryResources;
extern CExoArrayList<CAurRenderResource*> g_aSecondaryResources;

void ReleaseAllRenderResources() {
    for (int32_t i = 0; i < g_aPrimaryResources.m_nNumElements; ++i) {
        delete g_aPrimaryResources.m_pElements[i];
    }
    g_aPrimaryResources.SetSize(0);

    for (int32_t i = 0; i < g_aSecondaryResources.m_nNumElements; ++i) {
        delete g_aSecondaryResources.m_pElements[i];
    }
    g_aSecondaryResources.SetSize(0);
}
