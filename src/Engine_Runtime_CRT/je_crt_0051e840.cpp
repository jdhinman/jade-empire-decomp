// Function: je_crt_0051e840
// Address:  0x0051e840 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:26.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e840
/*
 * Notes:
 * CGuiSlotControl::SetSlotValue (VA 0x0051e840, 27 bytes) is a bounds-checked `__thiscall` indexed setter in `Engine_Runtime_CRT.cpp` that writes a 32-bit value into a 4-element embedded array at offset +0x98..+0xA7 when the signed index falls within `[0, 3]`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the control/object instance. Offset +0x98 holds an inline 4-element 32-bit array `int m_aSlotValues[4]` spanning +0x98..+0xA7.
 * - `nIndex` (`[esp+0x4]`, `int`): Signed 0-based slot index.
 * - `nValue` (`[esp+0x8]`, `int`): 32-bit value to store into `m_aSlotValues[nIndex]`.
 * 
 * Algorithm and Side Effects:
 * 1. Checks `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < 4` (`cmp eax, 4; jge`).
 * 2. If in range, loads `nValue` into `edx` and stores it at `[ecx+eax*4+0x98]`.
 * 3. If out of range, silently ignores the write and returns.
 * 
 * Edge Cases and Compiler Codegen:
 * Out-of-bounds indices (< 0 or >= 4) are safely ignored without modifying object state. Under MSVC 7.1 `/O2 /Oy`, it compiles to 8 instructions with a single `ret 0x8` exit and no stack frame.
 */

class CGuiSlotControl {
public:
    unsigned char m_pad00[0x98];
    int m_aSlotValues[4]; // +0x98

    void SetSlotValue(int nIndex, int nValue);
};

void CGuiSlotControl::SetSlotValue(int nIndex, int nValue) {
    if (nIndex >= 0 && nIndex < 4) {
        m_aSlotValues[nIndex] = nValue;
    }
}
