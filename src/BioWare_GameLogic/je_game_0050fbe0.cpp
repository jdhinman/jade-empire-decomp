// Function: je_game_0050fbe0
// Address:  0x0050fbe0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:53.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fbe0
/*
 * Notes:
 * CGameAreaRegion::GetOriginCoords (VA 0x0050fbe0, 27 bytes) is a `__thiscall` dual-output getter in `BioWare_GameLogic.cpp` that reads two consecutive 32-bit fields from the object at offsets +0xCC and +0xD0 and writes them through two caller-supplied output pointers.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the game object/region instance. Offset +0xCC holds the first 32-bit coordinate/value (`m_nOriginX`) and offset +0xD0 holds the second 32-bit coordinate/value (`m_nOriginY`).
 * - `pOutX` (`[esp+0x4]`, `int*`): Non-null output pointer receiving `this+0xCC`.
 * - `pOutY` (`[esp+0x8]`, `int*`): Non-null output pointer receiving `this+0xD0`.
 * 
 * Algorithm and Side Effects:
 * 1. Loads `this+0xCC` into `eax`, loads `pOutX` into `edx`, and stores `eax` into `*pOutX`.
 * 2. Loads `this+0xD0` into `eax`, loads `pOutY` into `ecx` (reusing `ecx` since `this` is no longer needed), and stores `eax` into `*pOutY`.
 * 
 * Edge Cases and Compiler Codegen:
 * Neither output pointer is checked for NULL; callers must supply valid writable addresses. Under MSVC 7.1 `/O2 /Oy`, the method compiles cleanly to 7 instructions with no stack frame and returns via `ret 0x8`.
 */

class CGameAreaRegion {
public:
    unsigned char m_pad00[0xcc];
    int m_nOriginX;   // +0xcc
    int m_nOriginY;   // +0xd0

    void GetOriginCoords(int* pOutX, int* pOutY);
};

void CGameAreaRegion::GetOriginCoords(int* pOutX, int* pOutY) {
    *pOutX = m_nOriginX;
    *pOutY = m_nOriginY;
}
