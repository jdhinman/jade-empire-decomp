// Function: je_game_0044d030
// Address:  0x0044d030 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:13.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d030
/*
 * Notes:
 * Purpose: CGameObject::sub_0044d030 (BioWare_GameLogic.cpp, 142 bytes) is a null-guarded forwarding wrapper that checks whether the object owns an AI controller and, if non-null, dispatches an 11-argument action/command call to that AI controller (je_ai_004dd0e0).
 * 
 * Struct & Vtable Offsets:
 * - Object vtable +0x7c (slot 31): virtual CAIController* GetAI(), called via [vtable+0x7c] with `this` in `ecx`.
 * - First argument (`target`): passed by const reference (4-byte pointer on stack) to sub_0044d030, then copy-constructed via je_game_004238c0 into a 0x14-byte (20-byte) by-value argument slot reserved with `sub esp, 0x14`.
 * - Remaining arguments (`arg2`..`arg11`): 10 four-byte stack arguments forwarded in right-to-left order.
 * 
 * ABI & Codegen Rationale:
 * - Standard `__thiscall` member function with 11 four-byte stack arguments (`ret 0x2c`, 44 bytes callee cleanup) and `void` return.
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`), passing a non-trivial 20-byte type with both a copy constructor and destructor by value causes the compiler to install an `fs:0x0` SEH record without allocating a separate local temporary in the prologue. It pipelines loads/pushes for `arg11`..`arg2`, allocates 0x14 bytes on the stack, records `esp` into the dead stack slot at `[esp+0x78]` for unwind cleanup, invokes the copy constructor (je_game_004238c0), resets the SEH trylevel to `-1` at `[esp+0x48]`, re-fetches the AI pointer via `[vtable+0x7c]`, and invokes je_ai_004dd0e0 (which owns destruction of the by-value parameter).
 * 
 * Edge Cases & Modding Notes:
 * - If GetAI() returns NULL, the function returns immediately without invoking the copy constructor or AI method.
 * - Because GetAI() is called twice without caching the returned pointer in a local variable, any subclass override or hook at vtable slot 31 must be side-effect-free and return a consistent non-null pointer across consecutive calls.
 */

#include "je_common.h"

struct ActionTarget {
    int32_t data[5];
    ActionTarget(const ActionTarget& other);
    ~ActionTarget();
};

struct CAIController {
    void QueueAction(ActionTarget target, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6, int32_t arg7, int32_t arg8, int32_t arg9, int32_t arg10, int32_t arg11);
};

struct CGameObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual CAIController* GetAI();

    void sub_0044d030(const ActionTarget& target, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6, int32_t arg7, int32_t arg8, int32_t arg9, int32_t arg10, int32_t arg11);
};

void CGameObject::sub_0044d030(const ActionTarget& target, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6, int32_t arg7, int32_t arg8, int32_t arg9, int32_t arg10, int32_t arg11) {
    if (GetAI() != 0) {
        GetAI()->QueueAction(target, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
}
