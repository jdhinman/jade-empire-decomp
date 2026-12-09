// Function: je_game_00497e70
// Address:  0x00497e70 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:18:49.907Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497e70
/*
 * Notes:
 * Implements the NWScript virtual machine `VectorNormalize` command handler (`CNWVirtualMachineCommands::ExecuteCommandVectorNormalize`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x8`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`), `nCommandId`, `nParameters`: standard NWScript VM command dispatch signature (all unused inside this handler).
 * 
 * Key structs & globals:
 * - `g_pAppManager` (`0x0076c924`): global Aurora application/engine manager holding `CVirtualMachine* m_pVirtualMachine` at offset `+0x9c`.
 * - `Vector` (12 bytes: `float x, y, z`) with default zero-initializing constructor and 3-float constructor.
 * 
 * Algorithm & side effects:
 * 1. Default-constructs `vInput` to `(0, 0, 0)`, caches `pVM = g_pAppManager->m_pVirtualMachine` in `ESI`, and default-constructs `vResult` to `(0, 0, 0)`.
 * 2. Pops the input vector from the VM stack via `CVirtualMachine::StackPopVector(&vInput)` (`0x006949f0`). If the pop fails, returns `-100` (`0xffffff9c`, VM stack underflow error).
 * 3. Compares `vInput` against `Vector(0.0f, 0.0f, 0.0f)` via `operator==` (`0x005c2930`). When non-zero, computes the normalized vector via `VectorNormalize(vInput)` (`0x005c0b50`, returning `Vector` by value via sret) and assigns it to `vResult`; zero vectors remain `(0, 0, 0)` to avoid division by zero.
 * 4. Pushes `vResult` by value onto the VM stack via `CVirtualMachine::StackPushVector(vResult)` (`0x00694a70`).
 * 5. Returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow error) on push failure, compiled branchlessly as `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 * 
 * Compiler codegen notes:
 * - Declaring `vInput` before `pVM` and `vResult` after `pVM` reproduces the exact interleaved zero-initialization around `mov esi, [eax+0x9c]` and `push &vInput`, reusing the third 12-byte stack slot (`-0x0c`) for both the temporary zero vector and the sret buffer.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

int operator==(const Vector& a, const Vector& b);
Vector VectorNormalize(const Vector& v);

struct CVirtualMachine {
    int StackPopVector(Vector* pVec);
    int StackPushVector(Vector v);
};

struct CExoApp {
    uint8_t m_aPad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CExoApp* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandVectorNormalize(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandVectorNormalize(int nCommandId, int nParameters)
{
    Vector vInput;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    Vector vResult;

    if (!pVM->StackPopVector(&vInput)) {
        return -100;
    }

    if (!(vInput == Vector(0.0f, 0.0f, 0.0f))) {
        vResult = VectorNormalize(vInput);
    }

    if (!pVM->StackPushVector(vResult)) {
        return -99;
    }
    return 0;
}
