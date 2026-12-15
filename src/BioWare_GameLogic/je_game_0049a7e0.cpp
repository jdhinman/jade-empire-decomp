// Function: je_game_0049a7e0
// Address:  0x0049a7e0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:27:10.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a7e0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandApplyVector (BioWare_GameLogic.cpp, VA 0x0049A7E0, 208 bytes, __thiscall ret 8) is an NWScript VM command handler that pops an object ID, a 3D vector, and a float parameter from the VM stack and invokes a vector-based method on the resolved game object.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CNWVirtualMachineCommands instance (unused in body).
 * - `nCommandId`, `nParameters` ([esp+0x20], [esp+0x24]): standard NWScript VM handler arguments (unused).
 * - Global `g_pAppManager` (0x0076C924): CVirtualMachine pointer at +0x9C, CServerExoAppInternal pointer at +0xA0.
 * - `CGameObject::m_oidSelf` at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes a 12-byte CScriptVector on the stack and pops `(oidTarget, vPos, fParam)` via `StackPopObject` (0x00694CA0), `StackPopVector` (0x006949F0), and `StackPopFloat` (0x00694970). Returns `-100` (0xFFFFFF9C, VM stack underflow error) if any pop fails.
 * 2. Resolves `oidTarget` through `CServerExoAppInternal::GetGameObject` (0x004611B0); if null, falls back to `GetModule()` (0x00424700) when `GetModule()->m_oidSelf == oidTarget`.
 * 3. If a valid object is resolved, calls `CGameObject::ApplyVectorEffect(vPos, fParam)` (0x004BF220, passing the 12-byte vector by value plus the float) and returns `0` (success).
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 with 0x18-byte local frame: `CScriptVector` constructor emits three dword zero stores, separate `if` checks keep the `-100` return epilogue inline at L28, and passing `CScriptVector` by value produces `push edx; sub esp, 0xC; mov ecx, esp` with 3 dword copies.
 */

#include "je_common.h"

struct CScriptVector {
    float x, y, z;
    CScriptVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopVector(CScriptVector* pVec);
    int32_t StackPopFloat(float* pfVal);
};

struct CGameObject {
    uint8_t m_pad[0x8];
    uint32_t m_oidSelf;
    void ApplyVectorEffect(CScriptVector vPos, float fParam);
};

struct CServerExoAppInternal {
    CGameObject* GetGameObject(uint32_t* pOid);
    CGameObject* GetModule();
};

struct CAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoAppInternal* m_pServerApp;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandApplyVector(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandApplyVector(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidTarget;
    CScriptVector vPos;
    float fParam;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopVector(&vPos)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fParam)) {
        return -100;
    }

    uint32_t oidLookup = oidTarget;
    CServerExoAppInternal* pServer = g_pAppManager->m_pServerApp;
    CGameObject* pObj = pServer->GetGameObject(&oidLookup);
    if (!pObj) {
        if (pServer->GetModule()->m_oidSelf == oidTarget) {
            pObj = pServer->GetModule();
        }
    }

    if (pObj) {
        pObj->ApplyVectorEffect(vPos, fParam);
    }

    return 0;
}
