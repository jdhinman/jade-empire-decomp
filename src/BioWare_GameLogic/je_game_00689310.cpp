// Function: je_game_00689310
// Address:  0x00689310 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:10.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689310
/*
 * Notes:
 * Purpose: GameEntity::sub_00689310 updates a HUD or UI meter widget by passing two integer-scaled entity state values to HudWidget::je_ui_00533d10. If the active HUD widget pointer is null, the function returns early without performing floating-point conversions or invoking the UI update.
 * 
 * Struct offsets:
 * - Global GameManager* (ds:<addr>) -> offset 0xb4: UiManager* pointer.
 * - UiManager -> offset 0x84: HudWidget* pointer (checked for null before calling je_ui_00533d10).
 * - GameEntity (this in ECX) -> offset 0xe0: float m_fValue, truncated to signed int and divided by 100 for the second argument.
 * - GameEntity (this in ECX) -> offset 0x28c: int32_t m_nValue, converted to float, multiplied by a 32-bit float constant (e.g. 0.01f), and truncated to signed int for the first argument.
 * 
 * ABI and codegen rationale: This is a zero-argument __thiscall member method (this in ECX, plain ret). Under MSVC .NET 2003 (/O2 /Oi), both float-to-int truncations inline the x87 control-word manipulation sequence (fnstcw / or ah, 0xc / fldcw / fistp / fldcw) using an 8-byte stack frame, and signed integer division by 100 compiles to the reciprocal magic multiply 0x51eb851f with sar edx, 5 and sign correction. Evaluating arg2 before arg1 matches the interleaved FPU/ALU instruction scheduling and right-to-left stack pushes.
 * 
 * Edge cases: The intermediate pointer at GameManager+0xb4 is dereferenced unconditionally without a null check, while UiManager+0x84 is null-checked before the UI call. Negative values truncate toward zero for both arguments due to the 0x0c00 rounding control bits and signed division adjustment.
 */

#include "je_common.h"

struct HudWidget {
    void je_ui_00533d10(int a, int b);
};

struct UiManager {
    uint8_t pad_00[0x84];
    HudWidget* widget;
};

struct GameManager {
    uint8_t pad_00[0xb4];
    UiManager* uiManager;
};

extern GameManager* g_pGameManager;

struct GameEntity {
    uint8_t pad_00[0xe0];
    float m_fValue;
    uint8_t pad_e4[0x28c - 0xe4];
    int m_nValue;

    void sub_00689310();
};

void GameEntity::sub_00689310() {
    HudWidget* widget = g_pGameManager->uiManager->widget;
    if (widget != 0) {
        int arg2 = (int)m_fValue / 100;
        int arg1 = (int)(m_nValue * 0.01f);
        widget->je_ui_00533d10(arg1, arg2);
    }
}
