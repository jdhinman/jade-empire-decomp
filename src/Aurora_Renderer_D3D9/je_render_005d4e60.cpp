// Function: je_render_005d4e60
// Address:  0x005d4e60 (326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:57:23.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4e60
/*
 * Notes:
 * SetSurfaceMaterialTable (0x005d4e60, 326 bytes) replaces the renderer's global surface-material lookup table by freeing any previous buffer, allocating an array of 5-byte material flag entries, populating each entry from five optional source byte arrays with fallback defaults, and recording the global surface scale factor.
 * 
 * Parameters (cdecl):
 * - nCount (int32_t): number of surface material entries to allocate (stored to g_nSurfaceMaterialCount at 0x0079bb54).
 * - fScale (float): surface material scale parameter (stored to g_fSurfaceScale at 0x0075ecc4).
 * - pCol0, pCol1, pCol2 (const uint8_t*): optional byte arrays defaulting to 1 when null.
 * - pCol3, pCol4 (const uint8_t*): optional byte arrays defaulting to 0 when null.
 * 
 * Algorithm and side effects:
 * 1. Frees the existing table at g_pSurfaceMaterials (0x0079bb50) via free (0x006b423a), allocates nCount * 5 bytes via malloc (0x006b423f), and updates g_pSurfaceMaterials and g_nSurfaceMaterialCount.
 * 2. When nCount > 0, loops i = 0..nCount-1, reading pCol0[i]..pCol4[i] (or default 1, 1, 1, 0, 0 when the corresponding array pointer is null) into temporaries and storing them into the 5-byte SSurfaceMaterialEntry at g_pSurfaceMaterials[i].
 * 3. Stores fScale into g_fSurfaceScale (0x0075ecc4) on both the nCount > 0 and nCount <= 0 exit paths.
 * 
 * Codegen notes: MSVC 7.1 (/G7) defers pushing ebx/ebp/esi inside the nCount > 0 guard, precomputes base-pointer deltas relative to pCol1 (esi) so all five arrays share one walking pointer ecx, reloads g_pSurfaceMaterials on each byte write due to char* aliasing, and duplicates the g_fSurfaceScale store across both epilogues.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" void __cdecl free(void* pMem);
extern "C" void* __cdecl malloc(uint32_t nSize);

struct SSurfaceMaterialEntry {
    uint8_t m_nCol0;
    uint8_t m_nCol1;
    uint8_t m_nCol2;
    uint8_t m_nCol3;
    uint8_t m_nCol4;
};

extern SSurfaceMaterialEntry* g_pSurfaceMaterials;
extern int32_t g_nSurfaceMaterialCount;
extern float g_fSurfaceScale;

void __cdecl SetSurfaceMaterialTable(
    int32_t nCount,
    float fScale,
    const uint8_t* pCol0,
    const uint8_t* pCol1,
    const uint8_t* pCol2,
    const uint8_t* pCol3,
    const uint8_t* pCol4
) {
    free(g_pSurfaceMaterials);
    g_pSurfaceMaterials = (SSurfaceMaterialEntry*)malloc(nCount * 5);
    g_nSurfaceMaterialCount = nCount;

    for (int32_t i = 0; i < nCount; ++i) {
        uint8_t c0 = pCol0 ? pCol0[i] : 1;
        uint8_t c1 = pCol1 ? pCol1[i] : 1;
        uint8_t c2 = pCol2 ? pCol2[i] : 1;
        uint8_t c3 = pCol3 ? pCol3[i] : 0;
        uint8_t c4 = pCol4 ? pCol4[i] : 0;

        g_pSurfaceMaterials[i].m_nCol0 = c0;
        g_pSurfaceMaterials[i].m_nCol1 = c1;
        g_pSurfaceMaterials[i].m_nCol2 = c2;
        g_pSurfaceMaterials[i].m_nCol3 = c3;
        g_pSurfaceMaterials[i].m_nCol4 = c4;
    }

    g_fSurfaceScale = fScale;
}
