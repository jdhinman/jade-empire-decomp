// Function: je_game_0049ab80
// Address:  0x0049ab80 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:59:53.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049ab80
/*
 * Notes:
 * Implements the NWScript virtual machine command handler `CNWVirtualMachineCommands::ExecuteCommandApplyObjectPair(int32_t nCommandId, int32_t nParameters)` (`__thiscall`, `ret 0x8`, 224 bytes) in `BioWare_GameLogic.cpp`.
 * 
 * Role & Algorithm:
 * Pops two `OBJECT_ID` arguments (`oidFirst`, `oidSecond`, both initialized to `0xFFFFFFFF` / `OBJECT_INVALID`) from the global virtual machine stack (`g_pAppManager->m_pVirtualMachine` at `CAppManager+0x9c`) via `CVirtualMachine::StackPopObject`. If either stack pop fails, returns `-100` (`0xFFFFFF9C`, `VM_ERROR_STACK_UNDERFLOW`). Otherwise resolves `oidFirst` through `g_pAppManager->m_pGameObjectArray->GetGameObject(const uint32_t&)` (`CAppManager+0xa0`). If the target object exists, validates that its `AsCreatureData()` virtual accessor (vtable `+0x24`) is non-null and that its subsystem pointer at `+0x1b8` (`CCreatureData::m_pSubSystem`) is non-null. Next verifies that `oidSecond` also resolves to a valid game object in `m_pGameObjectArray`, and if so invokes `CSubSystem::ApplyObject(const uint32_t&)` on `m_pSubSystem` with `oidSecond`. Returns `0` (`VM_ERROR_NONE`) on all non-underflow paths.
 * 
 * Compiler Codegen Notes:
 * Declaring `int32_t nResult = 0;` and setting `nResult = -100;` in the `else` branch prevents MSVC 7.1 `/O2` from constant-folding `0`, keeping `0` live in callee-saved `edi` (`push edi; xor edi, edi; ...; cmp [eax+0x1b8], edi; ...; mov eax, edi`). Passing by-value copies via `CopyObjectId` into `const uint32_t&` parameters shares the `[esp+0x14]` temporary slot across the second lookup and `ApplyObject`, while routing `m_pSubSystem` through inline `GetSubSystem()` preserves the exact post-call push sequence.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
};

class CSubSystem {
public:
    void ApplyObject(const uint32_t& oidObject);
};

class CCreatureData {
public:
    uint8_t m_pad000[0x1b8];
    CSubSystem* m_pSubSystem;

    CSubSystem* GetSubSystem() {
        return m_pSubSystem;
    }
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual CCreatureData* AsCreatureData() = 0; // +0x24
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CAppManager {
public:
    uint8_t m_pad000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pGameObjectArray;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }

    CGameObjectArray* GetGameObjectArray() {
        return m_pGameObjectArray;
    }
};

extern CAppManager* g_pAppManager;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

inline uint32_t CopyObjectId(uint32_t oidObject) {
    return oidObject;
}

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandApplyObjectPair(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandApplyObjectPair(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidFirst = 0xFFFFFFFF;
    uint32_t oidSecond = 0xFFFFFFFF;
    int32_t nResult = 0;

    if (GetAppManager()->GetVirtualMachine()->StackPopObject(&oidFirst) &&
        GetAppManager()->GetVirtualMachine()->StackPopObject(&oidSecond)) {
        CGameObject* pTarget = GetAppManager()->GetGameObjectArray()->GetGameObject(CopyObjectId(oidFirst));
        if (pTarget != 0) {
            if (pTarget->AsCreatureData() != 0) {
                if (pTarget->AsCreatureData()->GetSubSystem() != 0) {
                    if (GetAppManager()->GetGameObjectArray()->GetGameObject(CopyObjectId(oidSecond)) != 0) {
                        pTarget->AsCreatureData()->GetSubSystem()->ApplyObject(CopyObjectId(oidSecond));
                    }
                }
            }
        }
    } else {
        nResult = -100;
    }
    return nResult;
}
