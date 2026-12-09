// Function: je_render_005f4990
// Address:  0x005f4990 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:47:05.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4990
/*
 * Notes:
 * Role / Subsystem:
 * `CMaterialNode::SetTextureStage` binds a named texture resource onto one of four texture-stage slots (`0..3`) of an Aurora Direct3D 9 material/mesh node (`CMaterialNode`), releasing any previously bound texture on that stage before acquiring the replacement. Invoked from `0x00468820`, `0x0048F5C0`, and `0x005EFDA0`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CMaterialNode`.
 * - `nStage` (`[esp+0x4]`): unsigned 32-bit texture stage selector (`0..3`); values `> 3` are ignored.
 * - `szTextureName` (`[esp+0x8]`): null-terminated texture resource name (`ret 0x8`).
 * - Four `CTextureResource*` slot pointers on `CMaterialNode`:
 *   - `this + 0x3C`: `m_pTexture0` (stage 0)
 *   - `this + 0x40`: `m_pTexture1` (stage 1)
 *   - `this + 0x44`: `m_pTexture2` (stage 2)
 *   - `this + 0x48`: `m_pTexture3` (stage 3)
 * - Callees (`cdecl`): `ReleaseTextureResource` (`0x00599690`) and `AcquireTextureResource` (`0x005F4090`).
 * 
 * Algorithm & Edge Cases:
 * Bounds-checks `nStage <= 3` and jumps through a dense 4-entry jump table at `0x005F4A38`. For the selected stage, checks whether the existing `CTextureResource*` is non-null and calls `ReleaseTextureResource` if so, then calls `AcquireTextureResource(szTextureName)` and stores the returned handle in the stage slot.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` emits a 4-entry direct jump table (`cmp eax, 3; push esi; mov esi, ecx; ja`), tail-duplicates `pop esi; ret 8` across cases 0..2 while letting case 3 fall through after `mov [esi+0x48], eax; add esp, 4`, and cycles `szTextureName` through scratch registers `eax -> ecx -> edx -> eax`, matching all 58 instructions cleanly.
 */

#include "je_common.h"

struct CTextureResource;

extern void ReleaseTextureResource(CTextureResource* pTexture);
extern CTextureResource* AcquireTextureResource(const char* szTextureName);

struct CMaterialNode {
    uint8_t m_pad00[0x3C];
    CTextureResource* m_pTexture0;
    CTextureResource* m_pTexture1;
    CTextureResource* m_pTexture2;
    CTextureResource* m_pTexture3;

    void SetTextureStage(uint32_t nStage, const char* szTextureName);
};

void CMaterialNode::SetTextureStage(uint32_t nStage, const char* szTextureName) {
    switch (nStage) {
    case 0:
        if (m_pTexture0) {
            ReleaseTextureResource(m_pTexture0);
        }
        m_pTexture0 = AcquireTextureResource(szTextureName);
        break;
    case 1:
        if (m_pTexture1) {
            ReleaseTextureResource(m_pTexture1);
        }
        m_pTexture1 = AcquireTextureResource(szTextureName);
        break;
    case 2:
        if (m_pTexture2) {
            ReleaseTextureResource(m_pTexture2);
        }
        m_pTexture2 = AcquireTextureResource(szTextureName);
        break;
    case 3:
        if (m_pTexture3) {
            ReleaseTextureResource(m_pTexture3);
        }
        m_pTexture3 = AcquireTextureResource(szTextureName);
        break;
    }
}
