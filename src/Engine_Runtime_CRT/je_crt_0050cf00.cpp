// Function: je_crt_0050cf00
// Address:  0x0050cf00 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:51:51.538Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cf00
/*
 * Notes:
 * Role & Subsystem:
 * CRuntimeDispatchEvaluator::EvaluateTarget (Engine_Runtime_CRT.cpp) evaluates whether a polymorphic runtime target object is non-null, passes its virtual validity check, and satisfies a caller-supplied flag, returning one of two global status codes.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with three 32-bit stack parameters (callee-cleaned via ret 0xC):
 * - [esp+0x4] (IRuntimeTarget* pTarget): object pointer with a virtual predicate at vtable slot 6 (+0x18, IsValidTarget returning int32_t).
 * - [esp+0x8] (int32_t bFlag): non-zero flag required to select the matched status.
 * - [esp+0xC] (int32_t nUnused): unused third parameter required by the virtual/callback interface signature.
 * Globals referenced:
 * - g_nDefaultStatus (0x006F4E74, default value 1): fallback status returned when any check fails.
 * - g_nMatchedStatus (0x006F4E70, default value 0): status returned when all three conditions hold.
 * 
 * Algorithm & Side Effects:
 * Initializes a local result variable to g_nDefaultStatus. If pTarget is non-null, calls pTarget->IsValidTarget() (vtable +0x18); if that returns non-zero and bFlag is non-zero, overrides the result with g_nMatchedStatus. No direct state mutation beyond any side effects of the virtual predicate.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, initializing nResult from g_nDefaultStatus before the branch causes the compiler to preserve it in callee-saved ESI across the virtual call, speculatively load g_nMatchedStatus into EAX after testing bFlag, and fall through to `mov eax, esi` on failure in 42 bytes.
 */

#include "je_common.h"

class IRuntimeTarget {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual int32_t IsValidTarget() = 0;
};

extern int32_t g_nMatchedStatus;
extern int32_t g_nDefaultStatus;

class CRuntimeDispatchEvaluator {
public:
    int32_t EvaluateTarget(IRuntimeTarget* pTarget, int32_t bFlag, int32_t nUnused);
};

int32_t CRuntimeDispatchEvaluator::EvaluateTarget(IRuntimeTarget* pTarget, int32_t bFlag, int32_t nUnused) {
    (void)nUnused;
    int32_t nResult = g_nDefaultStatus;
    if (pTarget != 0 && pTarget->IsValidTarget()) {
        if (bFlag != 0) {
            nResult = g_nMatchedStatus;
        }
    }
    return nResult;
}
