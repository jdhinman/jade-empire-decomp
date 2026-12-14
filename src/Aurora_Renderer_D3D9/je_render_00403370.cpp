// Function: je_render_00403370
// Address:  0x00403370 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:31.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403370
/*
 * Notes:
 * Function role and subsystem:
 * Bounds-checked array element accessor `CArtPlaceableMesh::GetEntry` in the Aurora D3D9 renderer subsystem (associated with `artplaceablemesh.cpp`). It returns a pointer to the 16-byte entry at `nIndex` inside the mesh's internal entry array, or `NULL` if the index is out of range.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CArtPlaceableMesh*`) in `ecx` and a single signed 32-bit integer parameter `nIndex` (`[esp+0x4]`, callee-cleaned via `ret 0x4`).
 * - `this + 0xBC`: `CArtPlaceableMeshEntry* m_pEntries` (contiguous array of 16-byte entries).
 * - `this + 0xC0`: `int m_nNumEntries` (current number of valid entries in `m_pEntries`).
 * 
 * Algorithm and side effects:
 * 1. Loads `nIndex` into `eax` and checks `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < m_nNumEntries` (`cmp eax, DWORD PTR [ecx+0xC0]; jge`).
 * 2. If in bounds, multiplies `nIndex` by 16 (`shl eax, 0x4`), adds `m_pEntries` (`add eax, DWORD PTR [ecx+0xBC]`), and returns the element pointer in `eax`.
 * 3. Otherwise zeroes `eax` (`xor eax, eax`) and returns `NULL`.
 * 
 * Edge cases and compiler codegen:
 * Negative indices and indices `>= m_nNumEntries` safely return `NULL` without dereferencing `m_pEntries`. Under MSVC 7.1 `/O2 /Oy`, the method is frameless and emits two separate `ret 0x4` epilogues in 10 instructions.
 */

struct CArtPlaceableMeshEntry {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
};

class CArtPlaceableMesh {
public:
    unsigned char m_pad00[0xBC];
    CArtPlaceableMeshEntry* m_pEntries;
    int m_nNumEntries;

    CArtPlaceableMeshEntry* GetEntry(int nIndex);
};

CArtPlaceableMeshEntry* CArtPlaceableMesh::GetEntry(int nIndex) {
    if (nIndex >= 0 && nIndex < m_nNumEntries) {
        return &m_pEntries[nIndex];
    }
    return 0;
}
