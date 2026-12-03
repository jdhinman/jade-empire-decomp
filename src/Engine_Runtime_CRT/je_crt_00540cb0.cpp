// Function: je_crt_00540cb0
// Address:  0x00540cb0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:47.755Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540cb0
/*
 * Notes:
 * Purpose: Looks up a 32-bit identifier (such as a combat style or item binding ID) in the active player/controller quickslot table and returns its 0-based slot index, or -1 if not currently bound.
 * 
 * Struct Offsets & Globals:
 * - g_pAppManager (global pointer): dereferenced at offset +0xa0 (m_pSubsystem) to obtain the ECX receiver for the zero-argument __thiscall helper je_game_00424700 (GetQuickSlotOwner).
 * - QuickSlotOwner (returned in EAX, moved to ECX): contains a contiguous array of 10 32-bit slot IDs starting at offset +0x810 (m_nQuickSlots[0..9], spanning +0x810 through +0x837).
 * - g_nGamepadMode (32-bit global flag): selects between PC/keyboard 10-slot lookup (when 0) and 4-slot gamepad/D-pad lookup (when non-zero, inspecting offsets +0x810, +0x814, +0x818, and +0x81c).
 * 
 * ABI & Codegen Rationale:
 * - Compiled as a non-static C++ class member function (__thiscall, 1 32-bit stack parameter at [esp+0x4], callee cleanup ret 0x4) without referencing the incoming this pointer.
 * - Under MSVC .NET 2003 (/O2 with /G7 Pentium 4 tuning), the 10-slot loop emits pointer stepping (+0x810, add ecx, 4) with add eax, 1 and shares the final ret 0x4 epilogue via je -> L36. The 4-slot branch lowers the final equality check (slot 3 vs -1) branchlessly via xor edx, edx / cmp / sete dl / lea edx, [edx*4-1] / mov eax, edx.
 * 
 * Edge Cases & Modding Notes:
 * - Performs no null checks on g_pAppManager, m_pSubsystem, or the returned QuickSlotOwner; callers (je_crt_00541da0, je_game_00543030) must ensure the active game state is initialized.
 * - Duplicate IDs resolve to the lowest matching slot index. When g_nGamepadMode is non-zero, slots 4..9 are ignored and return -1. Extending gamepad quickslot count requires replacing the 4-branch path or adjusting the mode flag check.
 */

#include "je_common.h"

struct O2_540cb0 { uint8_t raw[0x820]; };
struct M_540cb0 { O2_540cb0 *get_540cb0(); };
struct S1_540cb0 { uint8_t pad00[0xa0]; M_540cb0 *m; };
extern S1_540cb0 *g_s1_540cb0;
extern int32_t g_flag_540cb0;

struct Q_540cb0 {
    int32_t sub_00540cb0(uint32_t t);
};

int32_t Q_540cb0::sub_00540cb0(uint32_t t)
{
    O2_540cb0 *o = g_s1_540cb0->m->get_540cb0();
    if (g_flag_540cb0 == 0)
    {
        const uint8_t *q = o->raw;
        for (int32_t i = 0; i < 10; i = i + 1)
        {
            if (*(const uint32_t *)(q + 0x810) == t)
                return i;
            q = q + 4;
        }
        return -1;
    }
    const uint8_t *r = o->raw;
    if (*(const uint32_t *)(r + 0x810) == t)
        return 0;
    if (*(const uint32_t *)(r + 0x814) == t)
        return 1;
    if (*(const uint32_t *)(r + 0x818) == t)
        return 2;
    return (*(const uint32_t *)(r + 0x81c) == t) ? 3 : -1;
}
