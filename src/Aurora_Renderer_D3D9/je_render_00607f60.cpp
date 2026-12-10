// Function: je_render_00607f60
// Address:  0x00607f60 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:07:55.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607f60
/*
 * Notes:
 * Subsystem: 3D Model Mesh Flag Controller (Aurora_Renderer_D3D9.cpp).
 * Role: Searches all mesh instances owned by a renderable model object for meshes whose geometry name matches `szMeshName` (case-insensitive) and either sets or clears the masked subset (`nMask & 0x2803`) of their render flags.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CModelRenderObject*` in `ecx`):
 *   - `+0x268`: `CMeshInstance** m_ppMeshes` (pointer array of child mesh instances).
 *   - `+0x26c`: `int m_nMeshCount` (number of mesh instances).
 * - `CMeshInstance`:
 *   - `+0x0c`: `CMeshGeometry* m_pGeometry` (contains `char m_szName[]` at `+0x08`).
 *   - `+0x14`: `unsigned int m_nRenderFlags` (bitmask modified in place).
 * - `szMeshName` (`const char*`): target mesh name; if null, the function returns immediately without touching `ebp`/`esi` (shrink-wrapped prologue).
 * - `nMask` (`unsigned int`): requested render flag bits, restricted to allowed modifiable bits `0x2803` (`0x2000 | 0x0800 | 0x0002 | 0x0001`).
 * - `bEnable` (`bool`): `true` sets `m_nRenderFlags |= nMask`, `false` clears `m_nRenderFlags &= ~nMask`.
 * 
 * Algorithm & Compiler Codegen Details:
 * Guards against null `szMeshName`, masks `nMask &= 0x2803`, and iterates `i = 0 .. m_nMeshCount - 1`. For each mesh, calls CRT `_stricmp(szMeshName, m_ppMeshes[i]->m_pGeometry->m_szName)` (`0x6b56cc`); on match (`== 0`), updates `m_ppMeshes[i]->m_nRenderFlags` according to `bEnable`. Because `_stricmp` is non-intrinsic, MSVC preserves the exact `call` instead of emitting `repz cmpsb`. Modders toggling sub-mesh visibility, shadows, or alpha flags by node name can inspect the `0x2803` mask to see which render-flag bits are exposed to runtime toggles.
 */

extern "C" int __cdecl _stricmp(const char* szA, const char* szB);

struct CMeshGeometry {
    unsigned char m_pad00[0x8];
    char m_szName[32];                // +0x8
};

struct CMeshInstance {
    unsigned char m_pad00[0xc];
    CMeshGeometry* m_pGeometry;       // +0xc
    unsigned char m_pad10[0x4];
    unsigned int m_nRenderFlags;      // +0x14
};

class CModelRenderObject {
public:
    unsigned char m_pad00[0x268];
    CMeshInstance** m_ppMeshes;       // +0x268
    int m_nMeshCount;                 // +0x26c

    void SetMeshRenderFlags(const char* szMeshName, unsigned int nMask, bool bEnable);
};

void CModelRenderObject::SetMeshRenderFlags(const char* szMeshName, unsigned int nMask, bool bEnable) {
    if (szMeshName != 0) {
        nMask &= 0x2803;
        for (int i = 0; i < m_nMeshCount; i++) {
            if (_stricmp(szMeshName, m_ppMeshes[i]->m_pGeometry->m_szName) == 0) {
                if (bEnable) {
                    m_ppMeshes[i]->m_nRenderFlags |= nMask;
                } else {
                    m_ppMeshes[i]->m_nRenderFlags &= ~nMask;
                }
            }
        }
    }
}
