// Function: je_game_0050fc20
// Address:  0x0050fc20 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:28:24.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fc20
/*
 * Notes:
 * CGameAreaRegion::GetExtentCoords (VA 0x0050fc20, 27 bytes) is a `__thiscall` dual-output getter in `BioWare_GameLogic.cpp` (sibling to `GetOriginCoords` at 0x0050fbe0) that reads two consecutive 32-bit fields from the object at offsets +0xE4 and +0xE8 and writes them through two caller-supplied output pointers.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the game region/object instance. Offset +0xE4 stores the first 32-bit extent/coordinate (`m_nExtentX`) and offset +0xE8 stores the second 32-bit extent/coordinate (`m_nExtentY`).
 * - `pOutX` (`[esp+0x4]`, `int*`): Non-null output pointer receiving `this+0xE4`.
 * - `pOutY` (`[esp+0x8]`, `int*`): Non-null output pointer receiving `this+0xE8`.
 * 
 * Algorithm and Side Effects:
 * 1. Loads `this+0xE4` into `eax`, loads `pOutX` into `edx`, and stores `eax` into `*pOutX`.
 * 2. Loads `this+0xE8` into `eax`, loads `pOutY` into `ecx`, and stores `eax` into `*pOutY`.
 * 
 * Edge Cases and Compiler Codegen:
 * Neither output pointer is null-checked; callers must provide valid writable pointers. Compiled with MSVC 7.1 `/O2 /Oy`, it produces 7 instructions with zero stack frame and returns via `ret 0x8`.
 */

class CGameAreaRegion {
public:
    unsigned char m_pad00[0xe4];
    int m_nExtentX;   // +0xe4
    int m_nExtentY;   // +0xe8

    void GetExtentCoords(int* pOutX, int* pOutY);
};

void CGameAreaRegion::GetExtentCoords(int* pOutX, int* pOutY) {
    *pOutX = m_nExtentX;
    *pOutY = m_nExtentY;
}
