// Function: je_game_00688010
// Address:  0x00688010 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:38.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688010
/*
 * Notes:
 * Purpose: CGameLogicState::sub_00688010 initializes a block of six 32-bit state fields (offsets +0xf4 through +0x108) from an input parameter struct pointer and immediately tail-calls a follow-up __thiscall method on the same object with the same input pointer.
 * 
 * Struct Offsets:
 * - Input struct (SInputParams* arg, stack +0x04):
 *   - +0x0c: uint32_t m_nField0C (copied verbatim to this+0xf4)
 *   - +0x10: float m_fField10 (truncated toward zero to int32_t at this+0xf8)
 *   - +0x14: uint32_t m_nField14 (copied to this+0xfc and mirrored to this+0x104)
 * - Object layout (CGameLogicState* this in ECX):
 *   - +0xf4: uint32_t m_nFieldF4
 *   - +0xf8: int32_t m_nFieldF8
 *   - +0xfc: uint32_t m_nFieldFC
 *   - +0x100: uint32_t m_nField100 (cleared to 0)
 *   - +0x104: uint32_t m_nField104 (initialized from m_nFieldFC)
 *   - +0x108: uint32_t m_nField108 (cleared to 0)
 * 
 * ABI & Codegen Rationale:
 * - Uses implicit __thiscall (this in ECX, one 4-byte pointer argument on the stack). Because the tail-called helper is also a __thiscall method taking one pointer argument, the compiler performs sibling-call optimization (jmp <rel>) after restoring the argument pointer from EDX back into [esp+0x04].
 * - Under /O2, the compiler emits inline x87 truncation for `(int32_t)arg->m_fField10`: it saves the FPU control word via `fnstcw` directly into the dead parameter slot `[esp+0x08]`, sets rounding control bits (`or ah, 0x0c`) in the local 4-byte stack slot, loads `fldcw`, schedules the integer stores (`m_nField104 = m_nFieldFC`, `m_nField108 = 0`, `m_nField100 = 0`) between `fldcw` and `fistp DWORD PTR [ecx+0xf8]`, and then restores the saved FPU control word.
 * - Placing `m_nFieldFC = arg->m_nField14` before the float-to-int cast and writing `m_nField104`, `m_nField108`, `m_nField100` in that exact order forces `eax` to be clobbered by the FPU control-word bitmask and reloaded from `[ecx+0xfc]`, matching all 22 instructions.
 * 
 * Edge Cases:
 * - `arg` is dereferenced unconditionally without a null check, so callers must pass a valid pointer.
 * - Out-of-range or NaN values in `arg->m_fField10` produce the IA-32 `fistp` indefinite integer (`0x80000000`) at `this+0xf8`.
 */

#include "je_common.h"

struct SInputParams {
    uint32_t m_pad00[3];
    uint32_t m_nField0C;
    float m_fField10;
    uint32_t m_nField14;
};

class CGameLogicState {
public:
    uint8_t m_pad00[0xf4];
    uint32_t m_nFieldF4;
    int32_t m_nFieldF8;
    uint32_t m_nFieldFC;
    uint32_t m_nField100;
    uint32_t m_nField104;
    uint32_t m_nField108;

    void Helper(SInputParams* arg);
    void sub_00688010(SInputParams* arg);
};

void CGameLogicState::sub_00688010(SInputParams* arg) {
    m_nFieldF4 = arg->m_nField0C;
    m_nFieldFC = arg->m_nField14;
    m_nFieldF8 = (int32_t)arg->m_fField10;
    m_nField104 = m_nFieldFC;
    m_nField108 = 0;
    m_nField100 = 0;
    Helper(arg);
}
