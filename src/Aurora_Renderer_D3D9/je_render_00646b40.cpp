// Function: je_render_00646b40
// Address:  0x00646b40 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:17:36.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646b40
/*
 * Notes:
 * Subsystem & Purpose: UnregisterShaderParam(uint8_t nParamId) (je_render_00646b40, VA 0x00646b40, 157 bytes, Aurora_Renderer_D3D9 subsystem) removes a registered 8-bit shader/material parameter entry from the global Dinkumware std::map<int, SShaderParamEntry>* registry (g_pShaderParamMap, paired with registration at je_render_00646930), frees its heap-allocated name and description strings via delete[], and destroys and nulls g_pShaderParamMap when the map becomes empty.
 * 
 * Calling Convention & Stack Frame: Plain __cdecl free function taking one stack argument `uint8_t nParamId` (zero-extended via movzx edi, BYTE PTR [esp+0x24], caller cleans stack, plain ret). Allocates a 0x18-byte local frame: [esp+0x08] holds the int key temporary for std::map::find, [esp+0x0c] holds the 4-byte std::map::iterator `it` (reused for the erase key temporary once `it` dies), and [esp+0x10..0x1f] holds the 16-byte SShaderParamEntry value copy.
 * 
 * Struct Layout, Callees & Caller: Dinkumware VC7.1 std::map<int, SShaderParamEntry> (12 bytes: +0x04 _Myhead sentinel node, +0x08 _Mysize). Each _Node stores std::pair<const int, SShaderParamEntry> at +0x0c, placing SShaderParamEntry at +0x10: +0x00 char* m_szName, +0x04 char* m_szDescription, +0x08 uint8_t m_nFlag (3B pad), +0x0c int m_nExtra. Calls std::map::find (je_crt_00643730), operator delete (je_crt_006b450d) for both char[] buffers and the map itself, std::map::erase(const int&) (je_render_00645f40), and ~std::map (je_render_00646060). Called in a teardown loop by je_render_00647550.
 * 
 * Edge Cases & Invariants: Returns immediately if g_pShaderParamMap is null. If nParamId is not present in the map, skips deletion and erase, then still checks empty() and deletes/nulls g_pShaderParamMap if size is zero.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc, using authentic VC7.1 `<map>` (`std::map<int, SShaderParamEntry>`) naturally reproduces the exact temporary-slot reuse of `[esp+0x0c]` for `erase(nParamId)` (L31/L33), and writing `g_pShaderParamMap->end() != it` (end on the LHS) produces `cmp DWORD PTR [esi+0x4], eax` at L15, matching all 48/48 instructions 100%.
 */

#include "je_common.h"
#include <map>

struct SShaderParamEntry {
    char* m_szName;
    char* m_szDescription;
    uint8_t m_nFlag;
    int m_nExtra;
};

typedef std::map<int, SShaderParamEntry> ShaderParamMap;

extern ShaderParamMap* g_pShaderParamMap;

void __cdecl UnregisterShaderParam(uint8_t nParamId) {
    if (g_pShaderParamMap == 0) {
        return;
    }

    ShaderParamMap::iterator it = g_pShaderParamMap->find(nParamId);
    if (g_pShaderParamMap->end() != it) {
        SShaderParamEntry entry = it->second;
        delete[] entry.m_szName;
        delete[] entry.m_szDescription;
        g_pShaderParamMap->erase(nParamId);
    }
    if (g_pShaderParamMap->empty()) {
        delete g_pShaderParamMap;
        g_pShaderParamMap = 0;
    }
}
