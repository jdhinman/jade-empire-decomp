// Function: je_game_0047b470
// Address:  0x0047b470 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:33:36.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b470
/*
 * Notes:
 * Role and Subsystem:
 * CVirtualMachineCommands::ExecuteCommandActionInteract (BioWare_GameLogic.cpp) is a NWScript virtual machine command handler that pops an object ID and a string parameter from the VM stack and queues either action `0x12` (when `nCommandId == 0x87`) or action `0x13` (otherwise) on the active creature object.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CVirtualMachineCommands*`) in ECX; `nCommandId` and `nParameters` on stack (`ret 0x8`).
 * - `+0x08`: `uint32_t m_oidCurrentObject` (ID of the script's current target object).
 * - `g_pGameApp`: `CVirtualMachine* m_pVirtualMachine` (`+0x9c`), `CGameObjectManager* m_pObjectManager` (`+0xa0`).
 * - `CGameObject`: virtual slot 31 (`+0x7c`) returns `CCreatureObject*` via `AsCreature()`; `CCreatureObject::m_pActionQueue` is at `+0xa8`.
 * - `CGameObject::AddAction(...)` takes `(actionId, groupId, 12x (type, void*))`.
 * 
 * Algorithm and Side Effects:
 * 1. Default-constructs 12-byte `CExoStringObj sParam` and pops `oidParam` (`StackPopObject`) and `sParam` (`StackPopString`); if either pop fails, destroys `sParam` and returns `-100` (`0xffffff9c`).
 * 2. Resolves `pObject` via `m_pObjectManager->GetGameObject(&oidTarget)`.
 * 3. If `pObject`, `pObject->AsCreature()`, and `pObject->AsCreature()->m_pActionQueue` are non-null, queues `AddAction(0x12, 0xffff, 4, &sParam, 3, &oidParam, 0..0)` when `nCommandId == 0x87` or `AddAction(0x13, ...)` otherwise.
 * 4. Destroys `sParam` and returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 1-state SEH frame (`sub esp, 0x14`) for `sParam`, hoists all 20 shared `push 0` arguments before the `nCommandId == 0x87` branch, and merges the `AddAction` call tail. Splitting the two `StackPop*` checks keeps the `-100` epilogue inline for an exact 107/107 instruction match.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;

    CExoStringObj();
    ~CExoStringObj();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOutObjectId);
    int32_t StackPopString(CExoStringObj* pOutStr);
};

class CCreatureObject {
public:
    unsigned char m_pad00[0xa8];
    void* m_pActionQueue;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CCreatureObject* AsCreature();

    void AddAction(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t nType1, void* pVal1,
        uint32_t nType2, void* pVal2,
        uint32_t nType3, void* pVal3,
        uint32_t nType4, void* pVal4,
        uint32_t nType5, void* pVal5,
        uint32_t nType6, void* pVal6,
        uint32_t nType7, void* pVal7,
        uint32_t nType8, void* pVal8,
        uint32_t nType9, void* pVal9,
        uint32_t nType10, void* pVal10,
        uint32_t nType11, void* pVal11,
        uint32_t nType12, void* pVal12
    );
};

class CGameObjectManager {
public:
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

class CGameApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjectManager;
};

extern CGameApp* g_pGameApp;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_oidCurrentObject;

    int32_t ExecuteCommandActionInteract(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandActionInteract(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    uint32_t oidParam;
    CExoStringObj sParam;

    if (!pVM->StackPopObject(&oidParam)) {
        return -100;
    }
    if (!pVM->StackPopString(&sParam)) {
        return -100;
    }

    uint32_t oidTarget = m_oidCurrentObject;
    CGameObjectManager* pMgr = g_pGameApp->m_pObjectManager;
    CGameObject* pObject = pMgr->GetGameObject(&oidTarget);
    if (pObject && pObject->AsCreature() && pObject->AsCreature()->m_pActionQueue) {
        if (nCommandId == 0x87) {
            pObject->AddAction(
                0x12, 0xffff,
                4, &sParam,
                3, &oidParam,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0
            );
        } else {
            pObject->AddAction(
                0x13, 0xffff,
                4, &sParam,
                3, &oidParam,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0,
                0, 0
            );
        }
    }

    return 0;
}
