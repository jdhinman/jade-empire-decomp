// Function: je_game_00474ae0
// Address:  0x00474ae0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:54:05.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474ae0
/*
 * Notes:
 * CGameWaypointSet::GetSecondaryEntry (VA 0x00474ae0, 30 bytes) is a signed bounds-checked `__thiscall` indexed getter in `BioWare_GameLogic.cpp` that returns a pointer to the `nIndex`-th 24-byte (0x18) `CGameWaypointRecord` in the array at offset +0x14 when `0 <= nIndex < count` (count stored at offset +0x8), or NULL if out of bounds.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the `CGameWaypointSet` container. Offset +0x8 holds the signed 32-bit element count and offset +0x14 holds the `CGameWaypointRecord*` backing array pointer (stride 24 bytes = 0x18).
 * - `nIndex` (`[esp+0x4]`, `int`): Signed 0-based element index.
 * 
 * Algorithm and Side Effects:
 * 1. Validates `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < count` (`cmp eax, [ecx+0x8]; jge`).
 * 2. If in range, computes `&array[nIndex]` by scaling `nIndex` by 24 (`lea eax, [eax+eax*2]; lea eax, [ecx+eax*8]`) and returns it in `eax`.
 * 3. If out of range, returns NULL (`xor eax, eax; ret 0x4`).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, multiplication by 24 (3 * 8) is strength-reduced to two `lea` instructions, producing 11 compact instructions with no stack frame.
 */

struct CGameWaypointRecord {
    unsigned char m_data[0x18]; // 24 bytes
};

class CGameWaypointSet {
public:
    unsigned char m_pad00[0x4];
    int m_nPrimaryCount;                  // +0x04
    int m_nSecondaryCount;                // +0x08
    unsigned char m_pad0c[0x4];
    CGameWaypointRecord* m_pPrimaryList;  // +0x10
    CGameWaypointRecord* m_pSecondaryList;// +0x14

    CGameWaypointRecord* GetSecondaryEntry(int nIndex);
};

CGameWaypointRecord* CGameWaypointSet::GetSecondaryEntry(int nIndex) {
    if (nIndex >= 0 && nIndex < m_nSecondaryCount) {
        return &m_pSecondaryList[nIndex];
    }
    return 0;
}
