// Function: je_crt_00470e40
// Address:  0x00470e40 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:27:35.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470e40
/*
 * Notes:
 * CEngineRuntimeRecord::GetProperties is a leaf `__thiscall` accessor that copies four member fields (three 32-bit scalars and one 8-byte pair) from an engine runtime record into caller-provided output pointers.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CEngineRuntimeRecord*` instance with `uint32_t m_nPrimaryValue` at `0x0C`, `Vector2 m_vRange` (8 bytes) at `0x10..0x17`, `uint32_t m_nSecondaryValue` at `0x20`, and `uint32_t m_nFlags` at `0x24`.
 * - `pOutPrimary` (`[esp+0x4]`): receives the 32-bit value at `this + 0x0C`.
 * - `pOutRange` (`[esp+0x8]`): receives the 8-byte `Vector2` (or 64-bit pair) at `this + 0x10` and `this + 0x14`.
 * - `pOutSecondary` (`[esp+0xC]`): receives the 32-bit value at `this + 0x20`.
 * - `pOutFlags` (`[esp+0x10]`): receives the 32-bit value at `this + 0x24`.
 * 
 * Algorithm & Invariants:
 * - Performs no null-pointer checks on the four output pointers; callers must pass valid writable addresses.
 * - Mutates no state on `this` and cleans its 16-byte argument list via `ret 0x10`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` compiles the function with zero stack frame and zero callee-saved spills, using only `eax`, `edx`, and `ecx` (reusing `ecx` for the final output pointer load from `[esp+0x10]` once the last `this`-relative read at `[ecx+0x24]` completes).
 * - The 8-byte `Vector2` assignment lowers to two consecutive 32-bit `mov` loads/stores through `edx` without invoking `memcpy`.
 */

#include "je_common.h"

class CEngineRuntimeRecord {
public:
    uint8_t m_pad00[0x0C];
    uint32_t m_nPrimaryValue;
    Vector2 m_vRange;
    uint8_t m_pad18[0x08];
    uint32_t m_nSecondaryValue;
    uint32_t m_nFlags;

    void GetProperties(uint32_t* pOutPrimary, Vector2* pOutRange, uint32_t* pOutSecondary, uint32_t* pOutFlags);
};

void CEngineRuntimeRecord::GetProperties(uint32_t* pOutPrimary, Vector2* pOutRange, uint32_t* pOutSecondary, uint32_t* pOutFlags) {
    *pOutPrimary = m_nPrimaryValue;
    *pOutRange = m_vRange;
    *pOutSecondary = m_nSecondaryValue;
    *pOutFlags = m_nFlags;
}
