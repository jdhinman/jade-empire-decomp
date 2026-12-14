// Function: je_render_0059a5a0
// Address:  0x0059a5a0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:18:50.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a5a0
/*
 * Notes:
 * CProceduralSurface::ResetSurface (0x0059a5a0, 147 bytes) tears down and resets a procedural render surface's device resources, state flags, vertex buffer, and 2D cell grid allocation.
 * 
 * Parameters & Key Fields:
 * - this (CProceduralSurface*): Surface object with:
 *   - vtable +0xd8: ReleaseDeviceResources() virtual teardown hook.
 *   - m_pCellGrid (+0x34): Dynamically allocated grid of surface cells freed after ReleaseSurfaceCells().
 *   - m_pVertexData (+0x3c): Dynamically allocated vertex buffer freed via operator delete.
 *   - m_nCellCount (+0x4c), m_nState50 (+0x50), m_bState54 (+0x54), m_nState58 (+0x58): Runtime counters/flags cleared to 0.
 *   - m_wDefaultLod (+0x8e), m_wCurrentLod (+0x90), m_wActiveSubdiv (+0x92), m_wGridWidth (+0x96), m_wGridHeight (+0x98), m_wRenderFlags (+0xa0): 16-bit signed geometry/LOD parameters.
 *   - m_bLocked (+0xb6), m_bNeedsRebuild (+0xba), m_bInitialized (+0xbb), m_nRefCounter (+0xbc): Rebuild/lifecycle flags.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes ReleaseDeviceResources() (vtable +0xd8).
 * 2. Resets runtime fields to zero, restores m_wCurrentLod from m_wDefaultLod, and sets m_bNeedsRebuild = 1.
 * 3. If m_pVertexData is non-null, frees it with operator delete and clears the pointer.
 * 4. If m_pCellGrid is non-null, calls ReleaseSurfaceCells(m_wGridHeight * m_wGridWidth, m_pCellGrid) (0x0059a3b0), frees m_pCellGrid with operator delete, and clears both m_pCellGrid and m_nCellCount.
 * 
 * Compiler & Codegen Notes:
 * - ebx=0 is reused for all zero stores and NULL comparisons; MSVC hoists the NULL test of m_pVertexData ahead of the field resets and branches after completing them.
 */

#include "je_common.h"

extern void __cdecl ReleaseSurfaceCells(int nCellCount, void* pCells);

class CProceduralSurface {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4();
    virtual void ReleaseDeviceResources();

    unsigned char m_pad04[0x30];
    void* m_pCellGrid;
    unsigned char m_pad38[0x04];
    void* m_pVertexData;
    unsigned char m_pad40[0x0C];
    int m_nCellCount;
    int m_nState50;
    unsigned char m_bState54;
    unsigned char m_pad55[0x03];
    int m_nState58;
    unsigned char m_pad5C[0x32];
    short m_wDefaultLod;
    short m_wCurrentLod;
    short m_wActiveSubdiv;
    unsigned char m_pad94[0x02];
    short m_wGridWidth;
    short m_wGridHeight;
    unsigned char m_pad9A[0x06];
    short m_wRenderFlags;
    unsigned char m_padA2[0x14];
    unsigned char m_bLocked;
    unsigned char m_padB7[0x03];
    unsigned char m_bNeedsRebuild;
    unsigned char m_bInitialized;
    int m_nRefCounter;

    void ResetSurface();
};

void CProceduralSurface::ResetSurface() {
    ReleaseDeviceResources();
    m_nState50 = 0;
    m_bState54 = 0;
    m_nState58 = 0;
    m_wRenderFlags = 0;
    m_wActiveSubdiv = 0;
    m_wCurrentLod = m_wDefaultLod;
    m_bNeedsRebuild = 1;
    m_bLocked = 0;
    m_bInitialized = 0;
    m_nRefCounter = 0;

    if (m_pVertexData != 0) {
        delete[] (char*)m_pVertexData;
        m_pVertexData = 0;
    }

    if (m_pCellGrid != 0) {
        ReleaseSurfaceCells(m_wGridHeight * m_wGridWidth, m_pCellGrid);
        delete[] (char*)m_pCellGrid;
        m_pCellGrid = 0;
        m_nCellCount = 0;
    }
}
