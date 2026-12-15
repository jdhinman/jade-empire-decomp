// Function: je_render_005e8050
// Address:  0x005e8050 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:10:40.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8050
/*
 * Notes:
 * AurFindMaterialByName (Aurora_Renderer_D3D9.cpp, VA 0x005e8050, 72 bytes) performs a case-insensitive linear lookup in the global Aurora renderer material/resource table by matching a name string against each entry's embedded name buffer.
 * 
 * Parameters and key globals/offsets (__cdecl):
 * - szName ([esp+0x4], const char*): null-terminated name string to search for.
 * - g_pMaterialList (0x0079e184, CAurMaterial**): global pointer array of registered CAurMaterial entries.
 * - g_nMaterialCount (0x0079e188, int): number of active entries in g_pMaterialList.
 * - CAurMaterial::m_szName (+0x3c1, char[]): inline null-terminated name string within each entry.
 * 
 * Algorithm and side effects:
 * Iterates i from 0 while i < g_nMaterialCount, computing g_pMaterialList[i]->m_szName (+0x3c1) and comparing it against szName via _stricmp (0x006b56cc). On the first zero return (exact case-insensitive match), reloads g_pMaterialList[i] and returns that pointer. Returns NULL if the table is empty or no entry matches. No state is modified.
 * 
 * Edge cases and codegen notes:
 * Assumes szName and every g_pMaterialList[i] pointer within [0, g_nMaterialCount) are non-null. Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning), emitting add esi, 1 for the loop counter and reloading g_pMaterialList and g_nMaterialCount across the _stricmp call due to potential aliasing.
 */

#include "je_common.h"

struct CAurMaterial {
    unsigned char m_pad0000[0x3c1];
    char m_szName[64];
};

extern CAurMaterial** g_pMaterialList;
extern int g_nMaterialCount;

extern "C" int __cdecl _stricmp(const char* szLeft, const char* szRight);

CAurMaterial* __cdecl AurFindMaterialByName(const char* szName) {
    for (int i = 0; i < g_nMaterialCount; ++i) {
        if (_stricmp(szName, g_pMaterialList[i]->m_szName) == 0) {
            return g_pMaterialList[i];
        }
    }
    return 0;
}
