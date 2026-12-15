// Function: je_crt_00470420
// Address:  0x00470420 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:02:19.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470420
/*
 * Notes:
 * Subsystem & Role: Guarded action dispatcher CActionController::TryExecuteAction in Engine_Runtime_CRT.cpp (VA 0x00470420, 72 bytes, __thiscall with ret 0x8). Conditionally validates an action target against the controller's owning entity before delegating to the core action execution routine, invoked by the higher-level action wrapper at 0x00470470.
 * 
 * Parameters & Key Offsets: Takes pTarget ([esp+0x4]) and a boolean validation flag bValidate ([esp+0x8]). Reads the owning entity pointer m_pOwner from offset +0x28 of this. Delegates to ExecuteAction(pTarget, 0) (VA 0x0046f3a0) and ValidateTarget(m_pOwner, pTarget) (VA 0x0046fd40).
 * 
 * Algorithm & Edge Cases: If bValidate is zero, skips target validation and immediately returns ExecuteAction(pTarget, 0). Otherwise, calls ValidateTarget(m_pOwner, pTarget); if validation succeeds (non-zero), calls and returns ExecuteAction(pTarget, 0), and if validation fails (zero), returns status code 1 without executing the action.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) tests [esp+0x8] before pushing esi and shrink-wraps edi so push edi / pop edi only execute on the bValidate != 0 path. Both ExecuteAction(pTarget, 0) return sites emit separate inline epilogues (ret 0x8), keeping the fast unvalidated path free of edi spills.
 */

#include "je_common.h"

class CActionController {
public:
    uint8_t m_pad00[0x28];
    void* m_pOwner;

    int32_t ExecuteAction(void* pTarget, int32_t bForce);
    int32_t ValidateTarget(void* pOwner, void* pTarget);
    int32_t TryExecuteAction(void* pTarget, int32_t bValidate);
};

int32_t CActionController::TryExecuteAction(void* pTarget, int32_t bValidate) {
    if (!bValidate) {
        return ExecuteAction(pTarget, 0);
    }
    if (ValidateTarget(m_pOwner, pTarget)) {
        return ExecuteAction(pTarget, 0);
    }
    return 1;
}
