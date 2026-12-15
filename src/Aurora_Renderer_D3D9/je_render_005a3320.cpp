// Function: je_render_005a3320
// Address:  0x005a3320 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:15:09.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3320
/*
 * Notes:
 * Subsystem & Role:
 * D3D9 texture registry lookup helper in Aurora_Renderer_D3D9.cpp (FindTextureByName, __cdecl, 1 stack argument). Used by texture loading and snapshot routines to check whether a named texture is already present in the sorted global texture table.
 * 
 * Parameters & Key Offsets:
 * - pszTextureName (stack +0x4): Null-terminated ASCII texture name (e.g., TGA/DDS resref or snapshot filename) compared case-insensitively.
 * - CAuroraTexture::m_szName (+0x24): Inline null-terminated texture name buffer stored inside each texture descriptor.
 * - Globals: g_apTextureTable (pointer to sorted CAuroraTexture* array) and g_nTextureTableCount (active entry count).
 * 
 * Algorithm & Side Effects:
 * 1. Calls FindTextureIndex(pszTextureName), which performs a binary search over g_apTextureTable[0..g_nTextureTableCount-1] using _stricmp on each entry's m_szName (+0x24), returning the lower-bound index.
 * 2. Verifies nIndex < g_nTextureTableCount and confirms an exact case-insensitive match via _stricmp(g_apTextureTable[nIndex]->m_szName, pszTextureName) == 0.
 * 3. Returns g_apTextureTable[nIndex] on match, or NULL (0) if absent. Pure lookup with no state mutation.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) saves pszTextureName in EDI and nIndex in ESI across both calls, reloads g_apTextureTable into EDX after _stricmp due to aliasing conservatively across external calls, and emits separate return epilogues for hit vs. NULL miss.
 */

#include "je_common.h"
#include <string.h>

struct CAuroraTexture {
    unsigned char m_pad00[0x24];
    char m_szName[64];
};

extern CAuroraTexture** g_apTextureTable;
extern int g_nTextureTableCount;

extern int FindTextureIndex(const char* pszTextureName);

CAuroraTexture* FindTextureByName(const char* pszTextureName) {
    int nIndex = FindTextureIndex(pszTextureName);
    if (nIndex < g_nTextureTableCount && _stricmp(g_apTextureTable[nIndex]->m_szName, pszTextureName) == 0) {
        return g_apTextureTable[nIndex];
    }
    return 0;
}
