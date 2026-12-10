// Function: je_res_005f50b0
// Address:  0x005f50b0 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:13:24.197Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f50b0
/*
 * Notes:
 * CRenderMaterial::SetTextureNames (VA 0x005f50b0, 264 bytes) releases a render material's currently bound texture references and populates all four material texture slots (__thiscall, `ret 0x10`) by looking up named textures or falling back to a reference-counted default texture.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `ebx`): `CRenderMaterial*`:
 *   - `+0x3c`: `void* m_pTexture0` (diffuse / base texture slot 0)
 *   - `+0x40`: `void* m_pTexture1` (texture slot 1)
 *   - `+0x44`: `void* m_pTexture2` (texture slot 2)
 *   - `+0x48`: `void* m_pTexture3` (texture slot 3)
 * - `szTex0..szTex3` (`[esp+0x4]..[esp+0x10]`): C-string texture resource names for the four slots; `NULL`, empty string `""`, or the literal sentinel `"NULL"` select the default fallback texture.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `ReleaseTextures()` (0x005f4190) to release any previously bound texture handles.
 * 2. For each slot `0..3`, runs an inlined `AcquireTextureByName(szName)`:
 *    - Checks `szName != NULL && szName[0] != '\0' && strcmp("NULL", szName) != 0`.
 *    - If valid, calls `FindOrLoadTexture(szName)` (`__cdecl`, 0x0059cd00).
 *    - Otherwise obtains the default texture via `GetDefaultTexture()` (`__cdecl`, 0x0059cb30) and increments its refcount via `AddRefTexture(pTexture)` (`__cdecl`, 0x00599680).
 * 3. Stores the four acquired handles into `m_pTexture0..m_pTexture3` (`+0x3c..+0x48`).
 * 
 * Compiler Codegen Notes:
 * - Writing `AcquireTextureByName` with a single `void* pTexture` local assigned across `if`/`else` and a single `return pTexture;` makes MSVC 7.1 `/O2` merge intermediate slots 0..2 in `esi` (`mov esi, eax; jmp; mov [ebx+0x3c..0x44], esi`) while tail-duplicating slot 3's final store (`mov [ebx+0x48], eax` vs `mov [ebx+0x48], esi`).
 * - With `/Oi`, `strcmp("NULL", szName) != 0` emits inline `mov ecx, 5; xor edx, edx; repz cmpsb`, matching all 97 instructions.
 */

#include "je_common.h"
#include <string.h>

extern "C" {
    void* FindOrLoadTexture(const char* szName);
    void* GetDefaultTexture();
    void AddRefTexture(void* pTexture);
}

static inline void* AcquireTextureByName(const char* szName) {
    void* pTexture;
    if (szName && szName[0] != '\0' && strcmp("NULL", szName) != 0) {
        pTexture = FindOrLoadTexture(szName);
    } else {
        pTexture = GetDefaultTexture();
        AddRefTexture(pTexture);
    }
    return pTexture;
}

struct CRenderMaterial {
    uint8_t m_pad00[0x3c];
    void* m_pTexture0;
    void* m_pTexture1;
    void* m_pTexture2;
    void* m_pTexture3;

    void ReleaseTextures();
    void SetTextureNames(const char* szTex0, const char* szTex1, const char* szTex2, const char* szTex3);
};

void CRenderMaterial::SetTextureNames(const char* szTex0, const char* szTex1, const char* szTex2, const char* szTex3) {
    ReleaseTextures();
    m_pTexture0 = AcquireTextureByName(szTex0);
    m_pTexture1 = AcquireTextureByName(szTex1);
    m_pTexture2 = AcquireTextureByName(szTex2);
    m_pTexture3 = AcquireTextureByName(szTex3);
}
