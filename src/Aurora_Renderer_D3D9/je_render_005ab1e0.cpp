// Function: je_render_005ab1e0
// Address:  0x005ab1e0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:33:54.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab1e0
/*
 * Notes:
 * CExoArrayList<int>::Add(const int& nValue) (VA 0x005ab1e0, 54 bytes, __thiscall, 1 stack arg, ret 0x4) in Aurora_Renderer_D3D9.cpp. Appends a 32-bit face index (passed by const reference) to a BioWare Aurora/Odyssey dynamic array with layout { int* m_pData (+0x00); int m_nCount (+0x04); int m_nCapacity (+0x08); }. When m_nCount == m_nCapacity, computes the new capacity as m_nCapacity ? (m_nCapacity * 2) : 8 (doubling growth starting from an initial capacity of 8 elements) and calls CExoArrayList<int>::Allocate (VA 0x0059a2d0) to grow the backing buffer. Writes *pValue into m_pData[m_nCount] and increments m_nCount. Used directly by the swept-AABB walkmesh traversal sub_005ac160 (called via sub_005adec0) to collect candidate walkmesh face indices for collision queries. Modders adjusting walkmesh density or collision query result buffers should note the 8-element initial allocation and 2x geometric growth policy.
 */

#include "je_common.h"

struct CExoArrayListInt {
    int* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);
    void Add(const int& nValue);
};

void CExoArrayListInt::Add(const int& nValue) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
    }
    m_pData[m_nCount] = nValue;
    m_nCount++;
}
