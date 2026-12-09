// Function: je_render_005a32d0
// Address:  0x005a32d0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:46:53.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a32d0
/*
 * Notes:
 * Binary search over a sorted table of render entries keyed by a case-insensitive name stored at offset 0x24 in each entry. The single stack argument is the __cdecl key pointer; it is held in ebp and pushed as the second argument to the external stricmp-style callee at 0x006b56cc, while the entry name pointer (table[mid] + 0x24) is the first pushed argument. low in ebx starts at 0, high in edi starts at the global entry count minus one, and mid in esi is (low + high) >> 1 using an arithmetic shift. On cmp == 0 the function returns mid from the second epilogue; when the loop exits (cmp > 0 sets high = mid - 1, cmp < 0 sets low = mid + 1) it returns low as the insertion point. An empty table makes high -1, takes the sign branch, and returns 0. Defining the function static __inline (called by CallerDummy so this TU emits its COMDAT copy) reproduces the original TU emission mode: the /G7 scheduler interleaves the key load between push ebp and push esi in that copy, which is the single instruction placement that direct-body spellings could not move from 97.37%. CallerDummy is emission scaffolding only and is not part of the matched function body.
 */

#include "je_common.h"

struct RenderEntry {
    uint8_t m_pad[0x24];
    char m_szName[32];
};

extern "C" int __cdecl crt_stricmp(const char* a, const char* b);

static RenderEntry** g_pEntries = 0;
static int g_nEntryCount = 0;

static __inline int sub_005a32d0(const char* pKey) {
    int low = 0;
    int high = g_nEntryCount - 1;
    while (low <= high) {
        int mid = (low + high) >> 1;
        int cmp = crt_stricmp(g_pEntries[mid]->m_szName, pKey);
        if (cmp > 0) {
            high = mid - 1;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            return mid;
        }
    }
    return low;
}

int __cdecl CallerDummy(const char* pKey) {
    return sub_005a32d0(pKey);
}
