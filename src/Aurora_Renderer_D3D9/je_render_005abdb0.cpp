// Function: je_render_005abdb0
// Address:  0x005abdb0 (333 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:31:55.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005abdb0
/*
 * Notes:
 * CAuroraMeshBatch::CAuroraMeshBatch() (VA 0x005abdb0, 333 bytes) is the default constructor for a 0xa0-byte Aurora D3D9 render batch container in Aurora_Renderer_D3D9.cpp. It initializes twelve consecutive 12-byte dynamic array members (offsets 0x00 through 0x84) under an SEH unwind frame (states 0 through 10), followed by four zero-initialized tail fields at offsets 0x90 through 0x9c.
 * 
 * Each of the twelve CAuroraRenderArray<T> members (layout: m_pElements at +0x0, m_nNum at +0x4, m_nArraySize at +0x8) has an inline default constructor that zeroes m_nNum, m_nArraySize, and m_pElements in that order and calls its type-specific Allocate(0) method: offsets 0x00, 0x0c, 0x18, 0x24, 0x30, 0x3c, 0x60, 0x6c, 0x78, and 0x84 call 0x0059a1d0; offset 0x48 calls 0x005a1a60; and offset 0x54 calls 0x005a1cd0. Because each array has a non-trivial destructor, MSVC 7.1 advances the EH unwind state by 1 after each Allocate(0) call so partial construction unwinds cleanly on exception.
 * 
 * After the twelfth array finishes constructing, the constructor body zeroes m_nDeferredNum (+0x94), m_nDeferredSize (+0x98), m_pDeferredElements (+0x90), and m_nBatchFlags (+0x9c) using the cached zero register edi, restores the SEH chain, and returns this in eax.
 */

#include "je_common.h"

template <class T>
class CAuroraRenderArray {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
    ~CAuroraRenderArray();

    CAuroraRenderArray(int32_t nInitialSize = 0) {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
        Allocate(nInitialSize);
    }
};

struct CAuroraMeshBatch {
    CAuroraRenderArray<void*> m_arrOpaque;        // 0x00
    CAuroraRenderArray<void*> m_arrAlphaTest;     // 0x0c
    CAuroraRenderArray<void*> m_arrTransparent;   // 0x18
    CAuroraRenderArray<void*> m_arrAdditive;      // 0x24
    CAuroraRenderArray<void*> m_arrDecals;        // 0x30
    CAuroraRenderArray<void*> m_arrShadowCasters; // 0x3c
    CAuroraRenderArray<uint32_t> m_arrSortKeys;   // 0x48
    CAuroraRenderArray<float> m_arrSortDepths;    // 0x54
    CAuroraRenderArray<void*> m_arrSky;           // 0x60
    CAuroraRenderArray<void*> m_arrWater;         // 0x6c
    CAuroraRenderArray<void*> m_arrParticles;     // 0x78
    CAuroraRenderArray<void*> m_arrOverlays;      // 0x84
    void** m_pDeferredElements;                   // 0x90
    int32_t m_nDeferredNum;                       // 0x94
    int32_t m_nDeferredSize;                      // 0x98
    int32_t m_nBatchFlags;                        // 0x9c

    CAuroraMeshBatch();
};

CAuroraMeshBatch::CAuroraMeshBatch() {
    m_nDeferredNum = 0;
    m_nDeferredSize = 0;
    m_pDeferredElements = 0;
    m_nBatchFlags = 0;
}
