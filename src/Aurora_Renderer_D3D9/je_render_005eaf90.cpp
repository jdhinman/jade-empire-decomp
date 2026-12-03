// Function: je_render_005eaf90
// Address:  0x005eaf90 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:12:45.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eaf90
/*
 * Notes:
 * Aurora D3D9 renderer name-lookup: scans a dense pointer array (base +0x48c, count +0x490) for an entry whose embedded name field at +0xb0 matches the caller's key via a CRT string-compare helper (je_crt_006b56cc, strcmp-like, returns 0 on match). Returns the matching element pointer or NULL when count is empty or no entry matches. Frameless __thiscall keeps this in edi, index in esi, key in ebx; the table base is reloaded per iteration and the winner is re-fetched from the table on the taken path, so no element pointer survives the helper call. Callers are material/texture/model resolution paths that map a resource name to the live renderer object; miss returns NULL and the caller falls back to a default. Invariants: count<=0 returns NULL without touching the table; helper arg order is (key, elemfield); match is exact 0-equality, first hit wins.
 */

#include "je_common.h"
extern "C" int my_strcmp(const char* a, const char* b);
struct Elem { char pad[0xb0]; char name[32]; };
struct Renderer {
    char _pad[0x48c];
    Elem** m_list;
    int m_count;
    Elem* Find(const char* key);
};
Elem* Renderer::Find(const char* key) {
    for (int i = 0; i < m_count; i++) {
        if (my_strcmp(key, (const char*)m_list[i] + 0xb0) == 0)
            return m_list[i];
    }
    return 0;
}
