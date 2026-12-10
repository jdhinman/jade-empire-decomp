// Function: je_render_00608480
// Address:  0x00608480 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:42:21.654Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608480
/*
 * Notes:
 * CRenderSceneManager::CreateAndAddItem (0x00608480, 115 B) in Aurora_Renderer_D3D9.cpp heap-allocates a 20-byte CRenderItemEntry descriptor, initializes its 5 fields, appends the pointer to the manager's dynamically growing pointer array at +0x220, and returns the newly created entry.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CRenderSceneManager* (+0x220 embedded CRenderItemArray: +0x220 m_pElements, +0x224 m_nNum, +0x228 m_nArraySize).
 * - nArg0..nArg3 (int, [esp+4..0x10]), nFlags (unsigned char, [esp+0x14]): descriptor fields.
 * - CRenderItemEntry (20 bytes allocated via operator new, 0x006b27aa): +0x00 m_nField00 = nArg1, +0x04 m_nField04 = nArg0, +0x08 m_nField08 = nArg2, +0x0c m_nField0c = nArg3, +0x10 m_nFlags = nFlags.
 * 
 * Algorithm & Side Effects:
 * - Allocates 0x14 bytes via operator new; if non-NULL, constructs the entry by populating its five fields (note arg0 maps to +0x04 and arg1 maps to +0x00), else yields NULL.
 * - Checks m_aItems.m_nNum == m_aItems.m_nArraySize; if full, calls CRenderItemArray::Allocate (0x0059a2d0) with capacity (m_nArraySize != 0 ? m_nArraySize * 2 : 8).
 * - Appends the new pointer at m_pElements[m_nNum], increments m_nNum, and returns the entry pointer in EAX.
 * 
 * Compiler Codegen & Modding Notes:
 * - Inlining both the CRenderItemEntry constructor and CRenderItemArray::Add() reproduces the exact operator-new NULL check, field write interleaving, and exponential array growth across all 41 instructions.
 * - Modders inspecting or tracking dynamic renderer item registrations can hook this entry point or monitor m_aItems at +0x220.
 */

struct CRenderItemEntry {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
    unsigned char m_nFlags;

    CRenderItemEntry(int nArg0, int nArg1, int nArg2, int nArg3, unsigned char nFlags) {
        m_nField04 = nArg0;
        m_nField00 = nArg1;
        m_nField08 = nArg2;
        m_nField0c = nArg3;
        m_nFlags = nFlags;
    }
};

struct CRenderItemArray {
    CRenderItemEntry** m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);

    void Add(CRenderItemEntry* pItem) {
        if (m_nNum == m_nArraySize) {
            Allocate((m_nArraySize != 0) ? (m_nArraySize * 2) : 8);
        }
        m_pElements[m_nNum] = pItem;
        m_nNum++;
    }
};

class CRenderSceneManager {
public:
    unsigned char m_pad00[0x220];
    CRenderItemArray m_aItems;

    CRenderItemEntry* CreateAndAddItem(int nArg0, int nArg1, int nArg2, int nArg3, unsigned char nFlags);
};

CRenderItemEntry* CRenderSceneManager::CreateAndAddItem(int nArg0, int nArg1, int nArg2, int nArg3, unsigned char nFlags) {
    CRenderItemEntry* pItem = new CRenderItemEntry(nArg0, nArg1, nArg2, nArg3, nFlags);
    m_aItems.Add(pItem);
    return pItem;
}
