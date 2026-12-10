// Function: je_render_00648350
// Address:  0x00648350 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:18:51.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648350
/*
 * Notes:
 * CFontHandleArray::Allocate (0x00648350, 116 B) in Aurora_Renderer_D3D9.cpp is a dynamic 32-bit element array reallocation method in the cached-font subsystem (direct sibling of CIntArrayList::Allocate at 0x005c40e0), resizing the buffer to nNewSize elements while preserving up to min(nNewSize, m_nNum) entries.
 * 
 * Parameters & Key Struct Offsets (CFontHandleArray):
 * - this (ECX -> ESI): CFontHandleArray* instance.
 * - nNewSize (int, [esp+4] -> EDI): target capacity in 4-byte elements.
 * - +0x00 (int* m_pData): heap array buffer (allocated via 0x006b423f, freed via 0x006b423a).
 * - +0x04 (int m_nNum): active element count (unchanged by Allocate).
 * - +0x08 (int m_nArraySize): allocated capacity in elements.
 * 
 * Algorithm & Side Effects:
 * - Snapshots pOldData = m_pData in EBP and computes nCopyCount = min(nNewSize, m_nNum) in EBX.
 * - If nNewSize != 0, allocates nNewSize * 4 bytes (lea eax, [edi*4]); if allocation fails, restores m_pData = pOldData and returns immediately without touching m_nArraySize or freeing the prior buffer. On success updates m_nArraySize = nNewSize.
 * - If nNewSize == 0, zeroes both m_nArraySize and m_pData.
 * - Copies nCopyCount 32-bit values from pOldData to m_pData via an indexed loop, then frees pOldData if non-NULL.
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing nCopyCount via ternary (nNewSize < m_nNum) ? nNewSize : m_nNum before branching on nNewSize != 0 reproduces MSVC 7.1's exact callee-saved coloring (ebx/ebp/esi/edi) and copy loop across all 49 instructions on first attempt.
 * - Useful for tracking dynamic font glyph/handle array growth in the D3D9 font renderer.
 */

extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* ptr);

class CFontHandleArray {
public:
    int* m_pData;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);
};

void CFontHandleArray::Allocate(int nNewSize) {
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
