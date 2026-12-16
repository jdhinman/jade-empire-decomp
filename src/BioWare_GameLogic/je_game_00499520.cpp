// Function: je_game_00499520
// Address:  0x00499520 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:39:52.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499520
/*
 * Notes:
 * Subsystem & Purpose: CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectAnim (BioWare_GameLogic / vmachinecommands.cpp, VA 0x00499520, 178 bytes, 61 x86 instructions) implements the NWScript cutscene virtual machine command that queries the currently playing animation ID for a target game object and pushes that integer ID onto the NWScript VM stack (defaulting to 0 if the object cannot be resolved or has no active animation entry).
 * 
 * ABI & Registers: Non-static C++ __thiscall member method (`this` in `ecx`, unused; two unused stack parameters `nCommandId` and `nParameters` cleaned via `ret 0x8`, returning `int` VM status in `eax`: `0` on success, `-100` / `0xffffff9c` on stack pop underflow, or `-99` / `0xffffff9d` on stack push overflow). Uses an 8-byte local frame (`sub esp, 0x8`) holding `uint32_t oidTarget` at `[esp+0x8]` (after pushing `ebx`/`ebp`) and the temporary `CObjectId` copy at `[esp+0xc]`. Caches `CVirtualMachine*` in `ebp`, `nAnimId` in `ebx` (initialized to 0 via `xor ebx, ebx`), `CGameObject*` in `esi`, and `CAnimationSystem*` in `edi`.
 * 
 * Struct Layouts & Callees:
 * - `g_pAppManager` (`CAppManager*`): `+0x9C` `CVirtualMachine* m_pVirtualMachine`, `+0xA0` `CObjectStorage* m_pObjectStorage`, `+0xEBA0` `CAnimationSystem* m_pAnimationSystem`.
 * - `CObjectStorage`: `+0x1EC` `uint32_t m_nObjectCount`, `GetGameObject(const CObjectId&)` (callee `je_game_00461950`).
 * - `CVirtualMachine`: `StackPopObject(uint32_t*)` (callee `je_crt_00694ca0`), `StackPushInteger(int)` (callee `je_crt_00694940`).
 * - `CAnimationSystem`: `GetCurrentAnimation(CGameObject*)` (callee `je_crt_00406960`), returning `CAnimationEntry*` with `int m_nAnimId` at offset `+0x04`.
 * - `g_pExoBase` (`CExoBase*`): `+0x08` `CExoDebug* m_pDebug`, calling `Assert(0x6751, ".\\vmachinecommands.cpp", 0)` (`je_res_006531f0`) if `m_pAnimationSystem` is null.
 * 
 * Edge Cases & Invariants: Returns `-100` immediately if `StackPopObject` fails. If `m_nObjectCount == 0`, `GetGameObject` returns NULL, or `GetCurrentAnimation` returns NULL, pushes `0`. If `m_pAnimationSystem` is NULL on a resolved object, fires the debug assertion at line 26449 (`0x6751`) and still dereferences `pAnimSystem`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Accessing `m_pObjectStorage` through an inline `CAppManager::GetObjectStorage()` getter inside a single short-circuit `&&` condition while passing a temporary `CObjectId(oidTarget)` by `const CObjectId&` preserves `edx` across the temporary copy (`mov ecx, [esp+0x8]; mov [esp+0xc], ecx; mov ecx, edx`) ahead of shrink-wrapped `push esi`, avoiding a redundant reload of `[eax+0xa0]`. Returning `pVM->StackPushInteger(nAnimId) ? 0 : -99` produces the exact branchless `neg eax; sbb eax, eax; and eax, 0x63; pop ebp; add eax, 0xffffff9d` epilogue across all 61 instructions.
 */

#include "je_common.h"

class CGameObject;

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMessage);
};

class CExoBase {
public:
    unsigned char m_pad000[0x8];
    CExoDebug* m_pDebug;
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pOutObjectId);
    int StackPushInteger(int nValue);
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

struct CAnimationEntry {
    uint32_t m_nHeader;
    int m_nAnimId;
};

class CAnimationSystem {
public:
    CAnimationEntry* GetCurrentAnimation(CGameObject* pObject);
};

class CObjectStorage {
public:
    unsigned char m_pad000[0x1ec];
    uint32_t m_nObjectCount;
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    unsigned char m_pad000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectStorage* m_pObjectStorage;
    unsigned char m_pad0a4[0xeafc];
    CAnimationSystem* m_pAnimationSystem;

    CObjectStorage* GetObjectStorage() { return m_pObjectStorage; }
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CVirtualMachineCommands {
public:
    int ExecuteCommandCutsceneGetObjectAnim(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectAnim(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nAnimId = 0;
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObject;
    if (g_pAppManager->GetObjectStorage()->m_nObjectCount > 0 &&
        (pObject = g_pAppManager->GetObjectStorage()->GetGameObject(CObjectId(oidTarget))) != 0) {
        CAnimationSystem* pAnimSystem = g_pAppManager->m_pAnimationSystem;
        if (pAnimSystem == 0) {
            g_pExoBase->m_pDebug->Assert(0x6751, ".\\vmachinecommands.cpp", 0);
        }
        CAnimationEntry* pEntry = pAnimSystem->GetCurrentAnimation(pObject);
        if (pEntry != 0) {
            nAnimId = pEntry->m_nAnimId;
        }
    }

    return pVM->StackPushInteger(nAnimId) ? 0 : -99;
}
