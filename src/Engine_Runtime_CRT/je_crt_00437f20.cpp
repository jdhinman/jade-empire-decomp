// Function: je_crt_00437f20
// Address:  0x00437f20 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:06:42.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437f20
/*
 * Notes:
 * CCreatureActionState::ResetCameraIfNotFlagged checks whether the associated creature lacks state flag 7, and if so resets its sub-controller's float parameter to -1.0f.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CCreatureActionState*`, passed in ECX): action-state handler holding a pointer to the owning creature at offset `0x04`.
 * - `this + 0x04` (`CNWSCreature* m_pCreature`): owning creature object.
 * - `m_pCreature + 0x358` (`CCameraController* m_pCameraController`): sub-controller whose `__thiscall` method `SetTargetOffset(float)` (`0x00440730`) accepts a single 32-bit float argument.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and saves `this` in `esi`.
 * 2. Loads `m_pCreature` from `[esi + 0x04]` into `ecx`, pushes `7`, and calls `CNWSCreature::HasStateFlag(7)` (`0x004b81f0`).
 * 3. Tests the integer return value in `eax`; if nonzero, skips directly to restoring `esi` and returning.
 * 4. Otherwise reloads `m_pCreature` from `[esi + 0x04]`, loads `m_pCameraController` from `[eax + 0x358]` into `ecx`, pushes `-1.0f` (`0xBF800000`), and calls `CCameraController::SetTargetOffset(-1.0f)` (`0x00440730`).
 * 5. Restores `esi` and returns.
 * 
 * Edge cases and invariants:
 * - Assumes `m_pCreature` is non-null on entry, and that `m_pCameraController` is non-null whenever `HasStateFlag(7)` returns 0.
 * - `m_pCreature` is reloaded after `HasStateFlag(7)` because the compiler cannot assume `HasStateFlag` leaves `this->m_pCreature` unmodified.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` passes the literal float `-1.0f` directly via immediate `push 0xbf800000` without touching the x87 FPU stack, allocating no local stack frame (38 bytes, 13 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CCameraController {
public:
    void SetTargetOffset(float fOffset);
};

class CNWSCreature {
public:
    uint8_t m_pad000[0x358];
    CCameraController* m_pCameraController;

    int HasStateFlag(int nFlag);
};

class CCreatureActionState {
public:
    uint32_t m_nStateId;
    CNWSCreature* m_pCreature;

    void ResetCameraIfNotFlagged();
};

void CCreatureActionState::ResetCameraIfNotFlagged() {
    if (!m_pCreature->HasStateFlag(7)) {
        m_pCreature->m_pCameraController->SetTargetOffset(-1.0f);
    }
}
