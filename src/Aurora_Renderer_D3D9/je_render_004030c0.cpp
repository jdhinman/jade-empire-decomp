// Function: je_render_004030c0
// Address:  0x004030c0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:19.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004030c0
/*
 * Notes:
 * Function role and subsystem:
 * Bounds-checked array accessor `CArtPlaceableMeshList::GetMesh` in the Aurora D3D9 renderer subsystem (associated with `artplaceablemesh.cpp`). It returns a pointer to the 196-byte (`0xC4`-byte) `CArtPlaceableMesh` element at `nIndex`, or `NULL` if out of bounds.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CArtPlaceableMeshList*`) in `ecx` and a single signed 32-bit index parameter `nIndex` (`[esp+0x4]`, callee-cleaned via `ret 0x4`).
 * - `this + 0x00`: `CArtPlaceableMesh* m_pMeshes` (contiguous array of `0xC4`-byte mesh structs).
 * - `this + 0x04`: `int m_nNumMeshes` (element count).
 * 
 * Algorithm and side effects:
 * 1. Loads `nIndex` into `eax` and checks `0 <= nIndex < m_nNumMeshes` via `test eax, eax; jl` and `cmp eax, DWORD PTR [ecx+0x4]; jge`.
 * 2. If in range, computes `nIndex * 0xC4` (`196 = 49 * 4 = (3 * 16 + 1) * 4`) using strength-reduced `lea edx, [eax+eax*2]; shl edx, 4; add edx, eax; lea eax, [base + edx*4]` and returns `&m_pMeshes[nIndex]`.
 * 3. Otherwise zeroes `eax` and returns `NULL`.
 * 
 * Edge cases and compiler codegen:
 * Negative or out-of-range indices safely return `NULL`. Under MSVC 7.1 `/O2 /Oy`, multiplying by constant stride `0xC4` (196) is strength-reduced into shift-and-add instructions with no `imul`, emitting 13 instructions cleanly.
 */

struct CArtPlaceableMesh {
    unsigned char m_data[0xC4];
};

class CArtPlaceableMeshList {
public:
    CArtPlaceableMesh* m_pMeshes;
    int m_nNumMeshes;

    CArtPlaceableMesh* GetMesh(int nIndex);
};

CArtPlaceableMesh* CArtPlaceableMeshList::GetMesh(int nIndex) {
    if (nIndex >= 0 && nIndex < m_nNumMeshes) {
        return &m_pMeshes[nIndex];
    }
    return 0;
}
