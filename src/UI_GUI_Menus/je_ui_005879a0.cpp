// Function: je_ui_005879a0
// Address:  0x005879a0 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:25.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005879a0
/*
 * Notes:
 * UI menu validation/dispatch helper in UI_GUI_Menus.cpp (`sub_005879a0`, 88 bytes, `__thiscall` with 2 stack args `ret 0x8`).
 * 
 * Struct offsets:
 * - `this + 0xd4`: `CResHelper* m_pRes` — pointer to a resource/list helper queried via `__thiscall` `je_res_00658500(arg1, 0, &count)`.
 * - `this + 0x3070`: `CAnimSubObj m_animObj` — embedded subobject passed as `lea ecx, [esi+0x3070]` to `__thiscall` `je_anim_0046b4b0(arg1 + 1, arg2)`.
 * 
 * ABI and codegen rationale:
 * After loading `arg1` from `[esp+0xc]` into callee-saved `edi`, the stack slot `[esp+0xc]` is dead as `arg1`, so MSVC .NET 2003 (`/O2 /Oy`) coalesces the uninitialized local `int count` into `[esp+0xc]` without extra stack allocation (`lea eax, [esp+0xc]`). The signed comparison `cmp edi, [esp+0xc]; jle` corresponds to `if (arg1 > count) return 2;`.
 * 
 * Edge cases and return codes:
 * - Returns `2` if `arg1 > count` (index exceeds upper bound returned by `m_pRes`).
 * - Returns `0` if `arg2 == NULL` or if `m_animObj` returns a non-zero status for `(arg1 + 1, arg2)`.
 * - Returns `1` only when `arg1 <= count`, `arg2 != NULL`, and the `0x3070` subobject call returns `0`.
 */

#include "je_common.h"

struct CResHelper {
    int GetCount(int index, int flag, int* outCount);
};

struct CAnimSubObj {
    int Check(int index, void* data);
};

class CUIMenu {
public:
    uint8_t pad_00[0xd4];
    CResHelper* m_pRes;
    uint8_t pad_d8[0x3070 - 0xd8];
    CAnimSubObj m_animObj;

    int sub_005879a0(int arg1, void* arg2);
};

int CUIMenu::sub_005879a0(int arg1, void* arg2) {
    int count;
    m_pRes->GetCount(arg1, 0, &count);
    if (arg1 > count) {
        return 2;
    }
    if (arg2 != 0 && m_animObj.Check(arg1 + 1, arg2) == 0) {
        return 1;
    }
    return 0;
}
