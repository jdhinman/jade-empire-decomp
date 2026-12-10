// Function: je_render_00402bf0
// Address:  0x00402bf0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:48:27.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402bf0
/*
 * Notes:
 * CByteBufferList::Allocate (0x00402bf0, 115 B) in Aurora_Renderer_D3D9.cpp is a dynamic byte-array reallocation method (template instantiation for unsigned char/char buffers), preserving existing contents up to min(nNewSize, m_nNum) bytes and rolling back cleanly if malloc fails.
 * 
 * Parameters & Key Struct Offsets (CByteBufferList):
 * - this (ECX -> ESI): CByteBufferList* container.
 * - nNewSize (int, [esp+4] -> EDI): requested buffer capacity in bytes.
 * - +0x00 (unsigned char* m_pData): heap buffer pointer (or NULL).
 * - +0x04 (int m_nNum): active byte count (preserved unchanged).
 * - +0x08 (int m_nArraySize): allocated capacity in bytes.
 * 
 * Algorithm & Side Effects:
 * - Saves pOldData = m_pData in EBP and computes nCopyCount = min(nNewSize, m_nNum) in EBX.
 * - If nNewSize != 0, calls malloc(nNewSize) (0x006b27aa) and assigns m_pData; if allocation returns NULL, restores m_pData = pOldData and returns immediately without modifying m_nArraySize or freeing the prior buffer. Otherwise updates m_nArraySize = nNewSize.
 * - If nNewSize == 0, clears m_nArraySize and m_pData to 0.
 * - Copies nCopyCount bytes sequentially from pOldData into m_pData via a byte loop, then frees pOldData via free (0x006b2306) if non-NULL.
 * 
 * Compiler Codegen & Modding Notes:
 * - Computing nCopyCount via ternary (nNewSize < m_nNum) ? nNewSize : m_nNum before branching on nNewSize != 0 reproduces MSVC 7.1's exact callee-saved register assignment (ebx/ebp/esi/edi) and aligned copy loop across all 49 instructions.
 * - Modders inspecting serialized renderer/audio byte streams backed by CByteBufferList can track capacity growth or hook OOM fallback behavior here.
 */

extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* ptr);

class CByteBufferList {
public:
    unsigned char* m_pData;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);
};

void CByteBufferList::Allocate(int nNewSize) {
    unsigned char* pOldData = m_pData;
    int nCopyCount = (nNewSize < m_nNum) ? nNewSize : m_nNum;

    if (nNewSize != 0) {
        m_pData = (unsigned char*)malloc(nNewSize);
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
