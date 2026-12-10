// Function: je_res_0064ec00
// Address:  0x0064ec00 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:36:07.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ec00
/*
 * Notes:
 * CResNodeArray::RemoveAndDeleteSlot (VA 0x0064ec00, 108 bytes, Resource_Scripting.cpp) removes and frees a resource node identified by its slot address within an unsigned-length dynamic array, compacting subsequent entries down by one slot.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): `CResNodeArray` (`m_pElements` at +0x00, `uint32_t m_nNum` at +0x04).
 * - `pSlot` (stack +0x04, `ret 0x4`): Pointer to an element slot `&m_pElements[i]` inside the array.
 * - `CResNode`: Heap-allocated entry containing two owned heap buffers at +0x08 (`m_pBufferA`) and +0x10 (`m_pBufferB`) freed in its inline destructor.
 * 
 * Algorithm & Side Effects:
 * 1. Scans `i` from `0` to `m_nNum - 1` comparing `&m_pElements[i] == pSlot` using unsigned comparisons (`jbe`/`jb`). Returns immediately if not found.
 * 2. When matched, loads `pNode = m_pElements[i]`; if non-null, runs `~CResNode()` (freeing `m_pBufferA` and `m_pBufferB` via `0x6b423a`) and frees `pNode` via `operator delete` (0x6b2306).
 * 3. Decrements `m_nNum` and shifts elements `[i+1 .. m_nNum]` left into `[i .. m_nNum-1]`.
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 combines the three `cdecl` stack cleanups (`free`, `free`, `operator delete`) into a single `add esp, 0xc` and spills `ebx` only along the match path.
 */

#include "je_common.h"
#include <stdlib.h>

struct CResNode {
    unsigned char m_pad00[0x08];
    void* m_pBufferA;
    unsigned char m_pad0C[0x04];
    void* m_pBufferB;

    ~CResNode() {
        free(m_pBufferA);
        free(m_pBufferB);
    }
};

class CResNodeArray {
public:
    CResNode** m_pElements;
    uint32_t m_nNum;

    void RemoveAndDeleteSlot(CResNode** pSlot);
};

void CResNodeArray::RemoveAndDeleteSlot(CResNode** pSlot) {
    uint32_t i = 0;
    while (i < m_nNum) {
        if (&m_pElements[i] == pSlot) {
            CResNode* pNode = m_pElements[i];
            if (pNode) {
                delete pNode;
            }
            m_nNum--;
            while (i < m_nNum) {
                m_pElements[i] = m_pElements[i + 1];
                i++;
            }
            return;
        }
        i++;
    }
}
