// Function: je_crt_00426630
// Address:  0x00426630 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:08:36.674Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426630
/*
 * Notes:
 * DispatchCameraRigCallback (0x00426630, 15 B) is a C-callable trampoline that forwards a callback value to a member method on a target C++ object.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime callback/event bridge. Adapts a 3-argument `__cdecl` callback signature `(pContext, nValue, pRig)` into a 1-argument `__thiscall` member invocation `pRig->ApplyCallbackValue(nValue)` at 0x00425780.
 * 
 * Parameters & Key Offsets:
 * - `pContext` (`[esp+0x04]`): unused caller context token ignored by this adapter.
 * - `nValue` (`[esp+0x08]`): integer argument forwarded on the stack to the target member function.
 * - `pRig` (`[esp+0x0c]`): target object pointer loaded into `ecx` as the implicit `this` parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nValue` from `[esp+0x8]` into `eax` and `pRig` from `[esp+0xc]` into `ecx`.
 * 2. Pushes `nValue` and invokes `CCameraRig::ApplyCallbackValue(int)` via `__thiscall` (which cleans its own 4-byte stack argument).
 * 3. Propagates the return value in `eax` directly back to the `__cdecl` caller with a plain `ret`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits 5 instructions with zero stack frame overhead and no callee-saved register usage; the unused first parameter naturally offsets `nValue` to `[esp+0x8]` and `pRig` to `[esp+0xc]`.
 */

class CCameraRig {
public:
    int ApplyCallbackValue(int nValue);
};

int DispatchCameraRigCallback(void* pContext, int nValue, CCameraRig* pRig) {
    return pRig->ApplyCallbackValue(nValue);
}
