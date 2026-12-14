// Function: je_render_005ebde0
// Address:  0x005ebde0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:26.487Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebde0
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CAuroraSceneNode::GetMaxValue` in the Aurora D3D9 renderer subsystem (immediately preceding `CAuroraSceneNode`'s scalar deleting destructor at VA 0x005EBE10). It scans an array of unsigned 32-bit integers owned by the node and returns the maximum element, or `0` if the array is empty.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CAuroraSceneNode*`) in `ecx` and no stack parameters (`ret`).
 * - `this + 0x04`: `unsigned int* m_pValues` (pointer to unsigned 32-bit integer array).
 * - `this + 0x08`: `int m_nCount` (number of elements in `m_pValues`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi`, loads `m_nCount` into `esi`, and initializes `nMax = 0` (`xor eax, eax`).
 * 2. If `m_nCount <= 0` (`test esi, esi; jle`), skips the loop and returns `0`.
 * 3. Otherwise loads `m_pValues` into `edx` and iterates `esi` times: reads `ecx = *edx`, updates `eax = ecx` when unsigned `ecx > eax` (`cmp ecx, eax; jbe`), advances `edx += 4`, and decrements `esi` until zero (`sub esi, 1; jne`).
 * 4. Restores `esi` and returns `nMax` in `eax`.
 * 
 * Edge cases and compiler codegen:
 * Empty or non-positive counts (`m_nCount <= 0`) safely return `0` without dereferencing `m_pValues`. Under MSVC 7.1 `/O2 /Oy /G7`, the loop is strength-reduced to a pointer walk with down-counting `sub esi, 0x1; jne` and 16-byte loop alignment (`lea ecx, [ecx+0x0]`).
 */

class CAuroraSceneNode {
public:
    int m_nPad00;
    unsigned int* m_pValues;
    int m_nCount;

    unsigned int GetMaxValue();
};

unsigned int CAuroraSceneNode::GetMaxValue() {
    unsigned int nMax = 0;
    for (int i = 0; i < m_nCount; ++i) {
        if (m_pValues[i] > nMax) {
            nMax = m_pValues[i];
        }
    }
    return nMax;
}
