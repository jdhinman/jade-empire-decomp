// Function: je_render_00629cf0
// Address:  0x00629cf0 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:30:35.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629cf0
/*
 * Notes:
 * CAuroraArrayList<CMeshSection>::CAuroraArrayList (0x00629cf0, 202 bytes) is the copy constructor for the Aurora renderer's dynamic array of 0x34-byte (52-byte) CMeshSection descriptors, allocating storage for rhs.m_nNum elements and deep-copying every element's four owned buffers.
 * 
 * Parameters & Key Offsets:
 * - Takes const CAuroraArrayList<CMeshSection>& rhs and returns `this` in `eax`.
 * - CAuroraArrayList layout: T* m_pElement (+0x00), int m_nNum (+0x04), int m_nArraySize (+0x08).
 * - Calls CAuroraArrayList<CMeshSection>::Allocate(int) (0x005a1f00).
 * - Each 0x34-byte CMeshSection starts with four owned heap buffer pointers m_pBuf0..m_pBuf3 (+0x00, +0x04, +0x08, +0x0c) and defines inline `operator=` calling `operator delete` (0x006b2306), `memcpy` (13 dwords), pointer zeroing, and `CMeshSection::CopyBuffers` (0x006293f0).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nCount = rhs.m_nNum`, initializes `m_nNum`, `m_nArraySize`, and `m_pElement` to 0, calls `Allocate(nCount)`, and sets `m_nNum = nCount`.
 * 2. Loops `i = 0 .. nCount - 1`, executing `m_pElement[i] = rhs.m_pElement[i]`: deletes any existing buffers on the destination slot, copies all 52 bytes via `rep movsd`, clears the four destination pointers to null so CopyBuffers can freshly allocate, and calls `CopyBuffers(rhs.m_pBuf0..3)`.
 * 3. Returns `this`.
 * 
 * Codegen Notes:
 * Reading `int nCount = rhs.m_nNum;` before zeroing the three array-list fields schedules `mov edi, [eax+4]; push edi` ahead of the zero stores, while looping against local `nCount` enables MSVC 7.1 `/G7` countdown strength reduction (`add [esp+0x10], 0x34; sub [esp+0x14], 1; jne`).
 */

#include "je_common.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct CMeshSection {
    char* m_pBuf0;      // +0x00
    char* m_pBuf1;      // +0x04
    char* m_pBuf2;      // +0x08
    char* m_pBuf3;      // +0x0C
    uint8_t m_pad10[0x24]; // total size = 0x34 (52 bytes)

    void CopyBuffers(char* p0, char* p1, char* p2, char* p3);

    CMeshSection& operator=(const CMeshSection& rhs) {
        delete[] m_pBuf0;
        delete[] m_pBuf1;
        delete[] m_pBuf2;
        delete[] m_pBuf3;
        memcpy(this, &rhs, sizeof(CMeshSection));
        m_pBuf0 = 0;
        m_pBuf1 = 0;
        m_pBuf2 = 0;
        m_pBuf3 = 0;
        CopyBuffers(rhs.m_pBuf0, rhs.m_pBuf1, rhs.m_pBuf2, rhs.m_pBuf3);
        return *this;
    }
};

template <typename T>
struct CAuroraArrayList {
    T* m_pElement;    // +0x00
    int m_nNum;       // +0x04
    int m_nArraySize; // +0x08

    void Allocate(int nSize);
    CAuroraArrayList(const CAuroraArrayList<T>& rhs);
};

template <typename T>
CAuroraArrayList<T>::CAuroraArrayList(const CAuroraArrayList<T>& rhs) {
    int nCount = rhs.m_nNum;
    m_nNum = 0;
    m_nArraySize = 0;
    m_pElement = 0;
    Allocate(nCount);
    m_nNum = nCount;
    for (int i = 0; i < nCount; ++i) {
        m_pElement[i] = rhs.m_pElement[i];
    }
}

template CAuroraArrayList<CMeshSection>::CAuroraArrayList(const CAuroraArrayList<CMeshSection>& rhs);
