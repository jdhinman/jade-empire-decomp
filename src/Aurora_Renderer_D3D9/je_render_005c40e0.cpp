// Function: je_render_005c40e0
// Address:  0x005c40e0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:24:18.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c40e0
/*
 * Notes:
 * CIntArrayList::Allocate (0x005c40e0, 114 B) in Aurora_Renderer_D3D9.cpp is the dynamic capacity reallocation method for an Aurora renderer 32-bit integer array container (CExoArrayList<int>-style template instantiation), direct sibling to CByteArrayList::Allocate (0x005c4160).
 * 
 * Parameters & Key Struct Offsets (CIntArrayList):
 * - this (ECX -> ESI): CIntArrayList* instance.
 * - nNewSize (int, [esp+4] -> EDI): target element capacity.
 * - +0x00 (int* m_pData): heap-allocated array of 4-byte integers (or NULL when empty).
 * - +0x04 (int m_nNum): active element count (unchanged by Allocate; used to bound preserved elements).
 * - +0x08 (int m_nArraySize): allocated capacity in elements.
 * 
 * Algorithm & Side Effects:
 * - Snapshots pOldData = m_pData and computes nCopyCount = min(nNewSize, m_nNum) via signed comparison.
 * - If nNewSize != 0, allocates nNewSize * 4 bytes via malloc (lea eax, [edi*4]). On allocation failure (malloc returns NULL), restores m_pData = pOldData and returns immediately without modifying m_nArraySize or freeing the existing buffer. On success, sets m_nArraySize = nNewSize.
 * - If nNewSize == 0, clears both m_nArraySize and m_pData to 0 (and nCopyCount is <= 0 unless m_nNum was negative, skipping the copy loop).
 * - Copies nCopyCount 32-bit elements from pOldData to m_pData using a simple indexed for-loop, then frees pOldData via free() if non-NULL.
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing nCopyCount as a ternary (nNewSize < m_nNum) ? nNewSize : m_nNum before the nNewSize != 0 branch matches MSVC 7.1's exact callee-saved register assignment (ebx=nCopyCount, ebp=pOldData, esi=this, edi=nNewSize) and loop copy indexing across all 49 instructions.
 * - Modders inspecting renderer vertex/index/attribute buffers that rely on CExoArrayList<int> should note that Allocate preserves m_nNum without clamping it when shrinking capacity, and gracefully preserves the old buffer on OOM.
 */

extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* ptr);

class CIntArrayList {
public:
    int* m_pData;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);
};

void CIntArrayList::Allocate(int nNewSize) {
    int* pOldData = m_pData;
    int nCopyCount = (nNewSize < m_nNum) ? nNewSize : m_nNum;

    if (nNewSize != 0) {
        m_pData = (int*)malloc(nNewSize * 4);
        if (m_pData != 0) {
            m_nArraySize = nNewSize;
        } else {
            m_pData = pOldData;
            return;
        }
    } else {
        m_nArraySize = 0;
        m_pData = 0;
    }

    for (int i = 0; i < nCopyCount; ++i) {
        m_pData[i] = pOldData[i];
    }

    if (pOldData != 0) {
        free(pOldData);
    }
}
