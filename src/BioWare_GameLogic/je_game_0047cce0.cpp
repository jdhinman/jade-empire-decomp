// Function: je_game_0047cce0
// Address:  0x0047cce0 (332 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:31:17.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047cce0
/*
 * Notes:
 * Role and Subsystem:
 * CVirtualMachineCommands::ExecuteCommandActionJumpToPoint (BioWare_GameLogic.cpp) is a NWScript virtual machine action-command handler that pops a string tag and a 3D position vector from the VM stack and queues action ID `0x0c` (12) on the currently targeted game object.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CVirtualMachineCommands*`) in ECX; `nCommandId` and `nParameters` on stack (`ret 0x8`, unused in handler body).
 * - `+0x04`: `int32_t m_bValidObject` (non-zero when an execution target object is bound).
 * - `+0x08`: `uint32_t m_oidCurrentObject` (object ID of the target).
 * - `g_pGameApp`: `CVirtualMachine* m_pVirtualMachine` at `+0x9c`, `CGameObjectManager* m_pObjectManager` at `+0xa0`.
 * - `CGameObject`: virtual slot 28 (`+0x70`) checks `AsActionSubject()`; `CanQueueActions()` verifies queueability; `AddAction(...)` takes `(actionId, groupId, 12x (type, void*))`.
 * 
 * Algorithm and Side Effects:
 * 1. Default-constructs 12-byte `CExoStringObj sTag` and zeroes `Vector3 vTarget`.
 * 2. Pops `sTag` via `StackPopString` and `vTarget` via `StackPopVector`; if either fails, destroys `sTag` and returns `-100` (`0xffffff9c`).
 * 3. If `m_bValidObject`, resolves `pObject` via `m_pObjectManager->GetGameObject(&oidTarget)`. If `pObject`, `pObject->AsActionSubject()`, and `pObject->CanQueueActions()` are all non-null, calls `pObject->AddAction(0xc, 0xffff, 4, &sTag, 2, &vTarget.x, 2, &vTarget.y, 2, &vTarget.z, 0..0)`.
 * 4. Destroys `sTag` and returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 1-state SEH frame (`sub esp, 0x1c`) for `sTag`. Splitting the two `StackPop*` checks into separate `if` statements keeps the `-100` early-return epilogue inline, and caching `pMgr = g_pGameApp->m_pObjectManager` aligns the `ecx`/`edx` scratch register phase for an exact 102/102 instruction match.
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
    int32_t StackPopString(CExoStringObj* pOutStr);
    int32_t StackPopVector(Vector3* pOutVec);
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
    virtual void* AsActionSubject();

    int32_t CanQueueActions();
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
    unsigned char m_pad00[0x4];
    int32_t m_bValidObject;
    uint32_t m_oidCurrentObject;

    int32_t ExecuteCommandActionJumpToPoint(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandActionJumpToPoint(int32_t nCommandId, int32_t nParameters) {
    CExoStringObj sTag;
    Vector3 vTarget;
    vTarget.x = 0.0f;
    vTarget.y = 0.0f;
    vTarget.z = 0.0f;

    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    if (!pVM->StackPopString(&sTag)) {
        return -100;
    }
    if (!pVM->StackPopVector(&vTarget)) {
        return -100;
    }

    if (m_bValidObject) {
        uint32_t oidTarget = m_oidCurrentObject;
        CGameObjectManager* pMgr = g_pGameApp->m_pObjectManager;
        CGameObject* pObject = pMgr->GetGameObject(&oidTarget);
        if (pObject && pObject->AsActionSubject() && pObject->CanQueueActions()) {
            pObject->AddAction(
                0xc, 0xffff,
                4, &sTag,
                2, &vTarget.x,
                2, &vTarget.y,
                2, &vTarget.z,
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
