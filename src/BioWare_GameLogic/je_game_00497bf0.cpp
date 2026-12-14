// Function: je_game_00497bf0
// Address:  0x00497bf0 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:20:02.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497bf0
/*
 * Notes:
 * CScriptCommandHandler::ExecuteVectorCmd (0x00497bf0, 148 B) implements the NWScript `Vector(float x, float y, float z)` built-in command handler, popping three floats from the BioWare Aurora virtual machine stack and pushing the constructed 3D vector back onto the stack.
 * 
 * Parameters & struct offsets:
 * - `__thiscall` taking `(int nCommandId, int nNumParams)` (both unused by this fixed-arity command; `ret 0x8`).
 * - `g_pWorld` (`0x0076c924`): global world/app singleton whose `CVirtualMachine* m_pVirtualMachine` resides at offset `+0x9c`.
 * - `CVirtualMachine`: exposes `StackPopFloat(float*)` (`0x00694970`) and `StackPushVector(CVector)` (`0x00694a70`), which takes a 12-byte `CVector` by value on the stack.
 * 
 * Algorithm & error codes:
 * 1. Default-constructs a local `CVector vResult` initialized to `(0.0f, 0.0f, 0.0f)`.
 * 2. Fetches `pVM = g_pWorld->m_pVirtualMachine` and sequentially calls `StackPopFloat(&vResult.x)`, `StackPopFloat(&vResult.y)`, and `StackPopFloat(&vResult.z)`. If any pop returns `0`, immediately returns `-100` (`0xffffff9c`, VM stack underflow error).
 * 3. Calls `pVM->StackPushVector(vResult)`. Returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow error) on failure.
 * 
 * Codegen notes:
 * Declaring `CVector vResult` before caching `pVM` places the three zero-initialization stores (`[esp+0x4]`, `[esp+0x8]`, `[esp+0xc]`) before the first `push ecx`, while MSVC 7.1 lowers the ternary/branch on `StackPushVector` to the branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` idiom.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CVirtualMachine {
    int StackPopFloat(float* pfValue);
    int StackPushVector(CVector vValue);
};

struct CGameWorld {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
};

extern CGameWorld* g_pWorld;

struct CScriptCommandHandler {
    int ExecuteVectorCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteVectorCmd(int nCommandId, int nNumParams) {
    CVector vResult;
    CVirtualMachine* pVM = g_pWorld->m_pVirtualMachine;

    if (!pVM->StackPopFloat(&vResult.x) ||
        !pVM->StackPopFloat(&vResult.y) ||
        !pVM->StackPopFloat(&vResult.z)) {
        return -100;
    }

    if (!pVM->StackPushVector(vResult)) {
        return -99;
    }
    return 0;
}
