// Function: je_crt_00472720
// Address:  0x00472720 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:34.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472720
/*
 * Notes:
 * BioWare Aurora Engine NWScript command forwarding thunk `CScriptActionDispatcher::ExecuteActionSlot2(int nCommandId, int nNumParams)` (20 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Second entry in the five-function family (`0x00472700`..`0x00472780`) of NWScript virtual machine command handlers that forward standard two-argument command dispatches to a shared parameterized implementation (`0x004724F0`) with a constant slot/type index (`1` through `5`; this thunk passes `2`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CScriptActionDispatcher*` command handler instance, forwarded untouched to the callee.
 * - `nCommandId` (`[esp+0x4]`): NWScript command identifier.
 * - `nNumParams` (`[esp+0x8]`): Number of script parameters supplied on the VM stack.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nNumParams` into `eax` and `nCommandId` into `edx`.
 * 2. Pushes constant `2`, `nNumParams`, and `nCommandId` onto the stack in right-to-left `__thiscall` order.
 * 3. Calls `DispatchIndexedAction(nCommandId, nNumParams, 2)` (`0x004724F0`) and returns its integer VM status code in `eax`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a frameless 7-instruction thunk (`mov eax, [esp+8]; mov edx, [esp+4]; push 2; push eax; push edx; call; ret 8`) without tail-call optimization because the callee takes one more stack argument than the caller (`ret 0xc` vs `ret 0x8`).
 */

class CScriptActionDispatcher
{
public:
    int DispatchIndexedAction(int nCommandId, int nNumParams, int nActionSlot);
    int ExecuteActionSlot2(int nCommandId, int nNumParams);
};

int CScriptActionDispatcher::ExecuteActionSlot2(int nCommandId, int nNumParams)
{
    return DispatchIndexedAction(nCommandId, nNumParams, 2);
}
