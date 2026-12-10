// Function: je_render_0059bc20
// Address:  0x0059bc20 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:04:30.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059bc20
/*
 * Notes:
 * RebuildVisibleLightList (0x0059BC20, 287 bytes, Aurora_Renderer_D3D9.cpp) processes queued dirty light-map nodes, sorts the active light-map entry table, and rebuilds the flat array of visible light identifiers along with the maximum active light ID.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl, void).
 * - g_pDirtyLightNodes (0x0076ECAC) / g_nDirtyLightNodeCount (0x0076ECB0): stack of pending dirty CDirtyLightNode* entries processed in LIFO order via CDirtyLightNode::ProcessDirty (0x0059BB40).
 * - g_pLightMapEntries (0x0076ECB8) / g_nLightMapEntryCount (0x0076ECBC): global list of CLightMapEntry* (+0x34 m_pLightIds uint32_t*, +0x96 m_nGridCols int16_t, +0x98 m_nGridRows int16_t, +0xB7 m_bHidden uint8_t), sorted via 0x00598D90.
 * - g_nCurrentLightFrame (0x0076ECA4) -> g_nLastLightRebuildFrame (0x0076EC70): frame-stamp synchronization.
 * - g_aVisibleLights (0x0076EC88 m_pData, 0x0076EC8C m_nLength, 0x0076EC90 m_nCapacity, Allocate at 0x0059A2D0): dynamic array of visible light IDs.
 * - g_nMaxVisibleLightId (0x0076EC20, uint32_t): unsigned maximum light ID observed across all visible entries.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately when g_nDirtyLightNodeCount is zero.
 * 2. Pops each dirty node from the end of g_pDirtyLightNodes and calls ProcessDirty().
 * 3. Sorts g_pLightMapEntries, records g_nLastLightRebuildFrame = g_nCurrentLightFrame, and resets g_aVisibleLights.m_nLength and g_nMaxVisibleLightId to zero.
 * 4. Iterates all non-hidden light-map entries and their m_nGridRows * m_nGridCols cells, appending each uint32_t light ID to g_aVisibleLights (doubling capacity from 8 via Allocate when full) and tracking the unsigned maximum in g_nMaxVisibleLightId.
 * 
 * Codegen Details:
 * - MSVC 7.1 keeps the zero register in ebp for the outer loop counter and shrink-wraps ebx/edi inside the post-sort loop when g_nLightMapEntryCount > 0.
 */

typedef signed short int16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CDirtyLightNode {
public:
    void ProcessDirty();
};

class CLightMapEntry {
public:
    unsigned char m_pad00[0x34];
    uint32_t* m_pLightIds;
    unsigned char m_pad38[0x5E];
    int16_t m_nGridCols;
    int16_t m_nGridRows;
    unsigned char m_pad9A[0x1D];
    uint8_t m_bHidden;
};

struct CVisibleLightArray {
    uint32_t* m_pData;
    int32_t m_nLength;
    int32_t m_nCapacity;

    void Allocate(int32_t nNewCapacity);

    void Add(uint32_t nValue) {
        if (m_nLength == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nLength++] = nValue;
    }
};

extern CDirtyLightNode** g_pDirtyLightNodes;
extern int32_t g_nDirtyLightNodeCount;
extern CLightMapEntry** g_pLightMapEntries;
extern int32_t g_nLightMapEntryCount;
extern int32_t g_nCurrentLightFrame;
extern int32_t g_nLastLightRebuildFrame;
extern uint32_t g_nMaxVisibleLightId;
extern CVisibleLightArray g_aVisibleLights;

void SortLightMapEntries(CLightMapEntry** pEntries, int32_t nCount);

void RebuildVisibleLightList() {
    int32_t nCount = g_nDirtyLightNodeCount;
    if (nCount == 0) {
        return;
    }

    do {
        CDirtyLightNode* pNode = g_pDirtyLightNodes[--nCount];
        pNode->ProcessDirty();
        g_nDirtyLightNodeCount = nCount;
    } while (nCount != 0);

    SortLightMapEntries(g_pLightMapEntries, g_nLightMapEntryCount);
    g_nLastLightRebuildFrame = g_nCurrentLightFrame;
    g_aVisibleLights.m_nLength = 0;
    g_nMaxVisibleLightId = 0;

    for (int32_t i = 0; i < g_nLightMapEntryCount; i++) {
        CLightMapEntry* pEntry = g_pLightMapEntries[i];
        if (!pEntry->m_bHidden) {
            for (int32_t j = 0; j < pEntry->m_nGridRows * pEntry->m_nGridCols; j++) {
                g_aVisibleLights.Add(pEntry->m_pLightIds[j]);
                if (pEntry->m_pLightIds[j] > g_nMaxVisibleLightId) {
                    g_nMaxVisibleLightId = pEntry->m_pLightIds[j];
                }
            }
        }
    }
}
