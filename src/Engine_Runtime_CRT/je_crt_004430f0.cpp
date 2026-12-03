// Function: je_crt_004430f0
// Address:  0x004430f0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:16.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004430f0
/*
 * Notes:
 * Purpose: Guards and dispatches a controller UI/CRT action. It checks whether the state object pointed to at +0x0 satisfies mode/flag 9 or 8 via je_game_004b81f0; if neither is set, it sends message 0xe with (arg1, arg2, 1) to the embedded subobject at +0x14 (je_ui_004362d0), calls je_crt_00440b10() on this, and if arg1 is nonzero and je_crt_00440a50() does not return -1, invokes je_crt_004424d0(0, 0). Struct offsets: CrtController has GameState* m_pState at +0x00, 16 bytes of opaque fields (+0x04..+0x13), and embedded UiDispatcher m_dispatcher at +0x14. ABI & codegen rationale: Non-static member function CrtController::sub_004430f0 uses MSVC __thiscall (this in ECX, callee-clean ret 0x8 for two 32-bit stack arguments). Caching m_pState in local GameState* pState prevents MSVC from reloading [esi] across je_game_004b81f0(9) due to aliasing and places pState in EDI in the prologue, later reusing EDI for arg1. Edge cases: Short-circuiting skips je_game_004b81f0(8) when flag 9 is active. When arg1 == 0, je_ui_004362d0 and je_crt_00440b10 still execute, while je_crt_00440a50 and je_crt_004424d0 are skipped; if je_crt_00440a50 returns -1 (0xffffffff), je_crt_004424d0(0, 0) is skipped. Assumes m_pState is non-null.
 */

#include "je_common.h"

struct GameState {
    int32_t je_game_004b81f0(int32_t flag);
};

struct UiDispatcher {
    void je_ui_004362d0(int32_t msg, int32_t arg1, int32_t arg2, int32_t flag);
};

struct CrtController {
    GameState* m_pState;
    uint32_t m_pad[4];
    UiDispatcher m_dispatcher;

    void je_crt_00440b10();
    int32_t je_crt_00440a50();
    void je_crt_004424d0(int32_t a, int32_t b);
    void sub_004430f0(int32_t arg1, int32_t arg2);
};

void CrtController::sub_004430f0(int32_t arg1, int32_t arg2) {
    GameState* pState = m_pState;
    if (pState->je_game_004b81f0(9) || pState->je_game_004b81f0(8)) {
        return;
    }
    m_dispatcher.je_ui_004362d0(0xe, arg1, arg2, 1);
    je_crt_00440b10();
    if (arg1 != 0 && je_crt_00440a50() != -1) {
        je_crt_004424d0(0, 0);
    }
}
