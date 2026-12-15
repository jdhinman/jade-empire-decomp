// Function: je_render_005f4a50
// Address:  0x005f4a50 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:05:35.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4a50
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraMaterial::SetTexture` (`Aurora_Renderer_D3D9.cpp`) replaces the texture bound at offset `+0x4C` on an Aurora renderer material/node, releasing any previously assigned texture and loading a new one unless the sentinel string `"NULL"` is passed.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraMaterial`:
 *   - `+0x4C`: `m_pTexture` (`void*`), handle/pointer to the currently loaded texture resource.
 * - `sTextureName` (`[esp+0x4]`, `const char*`): texture asset name to load, or `"NULL"` (case-insensitive) to clear the texture slot (callee-cleaned `ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * If `m_pTexture` is non-null, calls `ReleaseTexture(m_pTexture)` and resets `m_pTexture = NULL`. Next, performs a case-insensitive comparison `_stricmp("NULL", sTextureName)`. When the name is not `"NULL"`, invokes `LoadTexture(sTextureName)` and stores the returned texture pointer in `m_pTexture`.
 * 
 * Edge Cases & Codegen Notes:
 * Passing `"NULL"` (in any case) leaves `m_pTexture` cleared to `NULL` without invoking `LoadTexture`. Passing a `NULL` pointer for `sTextureName` is not guarded before `_stricmp`. MSVC 7.1 `/O2 /Oy` preserves `this` in `ESI` and `sTextureName` in `EDI` across the three cdecl calls, reproducing all 24 instructions verbatim.
 */

#include "je_common.h"

extern "C" int _stricmp(const char* s1, const char* s2);
extern "C" void ReleaseTexture(void* pTexture);
extern "C" void* LoadTexture(const char* sTextureName);

struct CAuroraMaterial {
    uint8_t m_pad00[0x4C];
    void* m_pTexture;

    void SetTexture(const char* sTextureName);
};

void CAuroraMaterial::SetTexture(const char* sTextureName) {
    if (m_pTexture) {
        ReleaseTexture(m_pTexture);
        m_pTexture = 0;
    }
    if (_stricmp("NULL", sTextureName) != 0) {
        m_pTexture = LoadTexture(sTextureName);
    }
}
