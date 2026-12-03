// Function: je_game_0048aa70
// Address:  0x0048aa70 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:18:28.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048aa70
/*
 * Notes:
 * Purpose: `sub_0048aa70` is an NWScript virtual machine command handler on `CNWVirtualMachineCommands` (`BioWare_GameLogic.cpp`). It pops an object identifier (initialized to `-1` / `0xFFFFFFFF`) and an integer parameter (initialized to `0`) from the script VM stack, resolves the corresponding game object from the object manager, and invokes a 4-argument member function (`je_crt_004be030`) on the object with arguments `(0x5E, nValue, -1, 2.0f)`. Struct Offsets: The global engine singleton pointer (`g_pGameEngine`) stores `CVirtualMachine* m_pVirtualMachine` at offset `+0x9C` and `CObjectManager* m_pObjectManager` at offset `+0xA0`. ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (`cl.exe 13.10.3077`) using `__thiscall` with two unused 32-bit stack parameters (`ret 0x8`, standard `ExecuteCommand(int32_t nCommandId, int32_t nNumParameters)` VM handler signature) and a 12-byte local stack frame (`[esp]` = `nObjectId`, `[esp+0x4]` = `nValue`, `[esp+0x8]` = compiler-generated `uint32_t` temporary bound to `const uint32_t&` when calling `GetGameObject`). Accessing `m_pVirtualMachine` and `m_pObjectManager` through inline getters causes MSVC 7.1 to match the exact register selection (`eax`/`edx` for the first VM pop and `eax`/`ecx` for the lookup), while combining both pop checks in a single `if (A && B)` tail-places the `-100` (`0xFFFFFF9C`) error return. Passing `2.0f` compiles directly to `push 0x40000000`. Edge Cases: If either VM stack pop fails (returns 0), the function immediately returns `-100` (`0xFFFFFF9C`) without looking up an object. If both pops succeed but `GetGameObject` returns `NULL` (invalid or destroyed object ID), the object method call is skipped cleanly and the handler still returns `0` (success).
 */

#include "je_common.h"

class CGameObject {
public:
    void ApplyCommand(int32_t nType, int32_t nValue, int32_t nFlags, float fParam);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(int32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

class CObjectManager {
public:
    CGameObject* GetGameObject(const uint32_t& nObjectId);
};

struct CGameEngine {
    uint8_t m_pad0[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameEngine* g_pGameEngine;

class CNWVirtualMachineCommands {
public:
    int32_t sub_0048aa70(int32_t nCommandId, int32_t nNumParameters);
};

int32_t CNWVirtualMachineCommands::sub_0048aa70(int32_t nCommandId, int32_t nNumParameters) {
    int32_t nObjectId = -1;
    int32_t nValue = 0;

    if (g_pGameEngine->GetVirtualMachine()->StackPopObject(&nObjectId) &&
        g_pGameEngine->GetVirtualMachine()->StackPopInteger(&nValue)) {
        CGameObject* pObject = g_pGameEngine->GetObjectManager()->GetGameObject(nObjectId);
        if (pObject != 0) {
            pObject->ApplyCommand(0x5E, nValue, -1, 2.0f);
        }
        return 0;
    }
    return -100;
}
