// Function: je_render_00594ae0
// Address:  0x00594ae0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:13.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594ae0
/*
 * Notes:
 * CInputNameLookup::LookupKeyStrRef (0x00594ae0, 155 bytes) resolves a case-insensitive input binding or key name string to its localized talk-table string reference (StrRef) by scanning three static parallel name/StrRef lookup tables.
 * 
 * Parameters & Key Globals:
 * - this (CInputNameLookup*): Input helper instance (unused; __thiscall with ret 4).
 * - szKeyName (const char*): Input key or control name to look up.
 * - Table A (44 entries): g_aszKeyNamesA (0x0075c330) -> g_anKeyStrRefsA (0x00704bf8).
 * - Table B (20 entries): g_aszKeyNamesB (0x0075c2e0) -> g_anKeyStrRefsB (0x00704ba8).
 * - Table C (21 entries): g_aszKeyNamesC (0x0075cfe8) -> g_anKeyStrRefsC (0x0075cf90).
 * 
 * Algorithm & Side Effects:
 * 1. Scans Table A (0..43) using _stricmp (0x006b56cc); on match, returns g_anKeyStrRefsA[i].
 * 2. Scans Table B (0..19) using _stricmp; on match, returns g_anKeyStrRefsB[i].
 * 3. Scans Table C (0..20) using _stricmp; on match, returns g_anKeyStrRefsC[i].
 * 4. If no table contains szKeyName, returns fallback StrRef 0x1fcef.
 * 
 * Compiler & Codegen Notes:
 * - Keeps szKeyName in edi and loop index i in esi, rotating scratch registers eax/ecx/edx across the three sequential loops and emitting three separate match-return epilogues at the function tail.
 */

#include "je_common.h"
#include <string.h>

extern const char* g_aszKeyNamesA[44];
extern int g_anKeyStrRefsA[44];
extern const char* g_aszKeyNamesB[20];
extern int g_anKeyStrRefsB[20];
extern const char* g_aszKeyNamesC[21];
extern int g_anKeyStrRefsC[21];

class CInputNameLookup {
public:
    int LookupKeyStrRef(const char* szKeyName);
};

int CInputNameLookup::LookupKeyStrRef(const char* szKeyName) {
    int i;
    for (i = 0; i < 44; i++) {
        if (_stricmp(g_aszKeyNamesA[i], szKeyName) == 0) {
            return g_anKeyStrRefsA[i];
        }
    }
    for (i = 0; i < 20; i++) {
        if (_stricmp(g_aszKeyNamesB[i], szKeyName) == 0) {
            return g_anKeyStrRefsB[i];
        }
    }
    for (i = 0; i < 21; i++) {
        if (_stricmp(g_aszKeyNamesC[i], szKeyName) == 0) {
            return g_anKeyStrRefsC[i];
        }
    }
    return 0x1fcef;
}
