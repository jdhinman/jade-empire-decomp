// Function: je_crt_004a0020
// Address:  0x004a0020 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:32:23.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0020
/*
 * Notes:
 * `CVirtualMachineCommands::ExecuteCommandAssignCommand` (at `0x004a0020`, 283 bytes) implements the NWScript `AssignCommand(object oActionSubject, action aActionToAssign)` VM intrinsic, popping the target object ID and action closure from the Aurora virtual machine stack and enqueueing an assign-command event onto the server event queue.
 * 
 * ### Parameters & Key Subsystems
 * - `this` (`CVirtualMachineCommands*`):
 *   - `+0x04`: `int32_t m_bHasCaller` — equals `1` when a valid calling script object is active.
 *   - `+0x08`: `uint32_t m_oidCaller` — object ID of the script owner issuing `AssignCommand`.
 * - `g_pAppManager` (`0x0076c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` — popped via `StackPopObject` (`0x00694ca0`) and `StackPopCommand` (`0x006958f0`).
 *   - `+0xa0`: `CGameObjectArray* m_pObjectArray` — resolves `oidTarget` via `GetGameObject` (`0x004610b0`).
 *   - `+0xa8`: `CEventQueue* m_pEventQueue` — accessed via inline `GetEventQueue()`, receives `AddEvent` (`0x00402b20`).
 * - `g_pExoBase` (`0x0076c588`): `+0x08` debug logger used to log `"AssignCommand to %s\n"` (`0x006ec304`, `0x00654070`).
 * 
 * ### Algorithm & Side Effects
 * 1. Pops `nPoppedId` via `StackPopObject`; returns `-100` (`0xffffff9c`, VM stack error) on failure, otherwise stores `oidTarget = nPoppedId`.
 * 2. Pops `pAction` via `StackPopCommand`; returns `-100` on failure.
 * 3. Looks up `pObject` in `m_pObjectArray`:
 *    - If lookup succeeds (`== g_nObjectLookupOk`, `0x006e8470`), logs `"AssignCommand to %s\n"` with `pObject->m_sTag.CStr()` (`0x00653f10`), determines `oidSource` (`m_oidCaller` if `m_bHasCaller == 1`, else `g_oidInvalidCaller` at `0x0075b394`), wraps `pAction` in `CCommandHolder(pAction)` (`0x00401320`), and queues `AddEvent(0, 0, &oidSource, &oidTarget, g_nAssignCommandEvent, cmd)`.
 *    - Otherwise, if `pAction != NULL`, invokes `~CScriptAction()` (`0x00401740`) and `operator delete` (`0x006b2306`) to avoid leaking the action.
 * 4. Returns `0`.
 * 
 * ### Compiler Codegen Notes
 * Declaring `CCommandHolder` with a non-trivial copy constructor and destructor causes MSVC 7.1 `/O2 /EHsc` to construct `CCommandHolder(pAction)` in-place inside `sub esp, 8` and save `esp` into the 4-byte EH slot (`mov [esp+0x24], esp`, exact `sub esp, 0x18`), while `GetEventQueue()` aligns `mov ecx, g_pAppManager; mov ecx, [ecx+0xa8]` ahead of pushing `g_nAssignCommandEvent`.
 */

#include "je_common.h"

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
};

class CScriptAction {
public:
    ~CScriptAction();
};

class CCommandHolder {
public:
    uint32_t m_nField00;
    uint32_t m_nField04;

    CCommandHolder(CScriptAction* pAction);
    CCommandHolder(const CCommandHolder& other);
    ~CCommandHolder();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOutObjectId);
    int32_t StackPopCommand(CScriptAction** ppOutAction);
};

class CGameObject {
public:
    uint8_t m_pad00[0x20];
    CAuroraString m_sTag;
};

class CGameObjectArray {
public:
    uint8_t GetGameObject(uint32_t* pObjectId, CGameObject** ppOutObject);
};

class CEventQueue {
public:
    void AddEvent(uint32_t nArg1, uint32_t nArg2, uint32_t* pCaller, uint32_t* pTarget, uint32_t nEventType, CCommandHolder cmd);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
    uint32_t m_nFieldA4;
    CEventQueue* m_pEventQueue;
    CEventQueue* GetEventQueue() { return m_pEventQueue; }
};

class CExoDebug {
public:
    void WriteToLogFile(const char* szFormat, ...);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;
extern uint32_t g_oidInvalidDefault;
extern uint32_t g_oidInvalidCaller;
extern uint8_t g_nObjectLookupOk;
extern uint32_t g_nAssignCommandEvent;

class CVirtualMachineCommands {
public:
    uint32_t m_nField00;
    int32_t m_bHasCaller;
    uint32_t m_oidCaller;

    int32_t ExecuteCommandAssignCommand(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandAssignCommand(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidTarget = g_oidInvalidDefault;
    uint32_t nPoppedId;

    if (!pVM->StackPopObject(&nPoppedId)) {
        return -100;
    }

    oidTarget = nPoppedId;
    CScriptAction* pAction = 0;
    if (!pVM->StackPopCommand(&pAction)) {
        return -100;
    }

    CGameObject* pObject;
    CGameObjectArray* pObjArr = g_pAppManager->m_pObjectArray;
    if (pObjArr->GetGameObject(&oidTarget, &pObject) == g_nObjectLookupOk) {
        CExoDebug* pDebug = g_pExoBase->m_pDebug;
        pDebug->WriteToLogFile("AssignCommand to %s\n", pObject->m_sTag.CStr());
        uint32_t oidSource = g_oidInvalidCaller;
        if (m_bHasCaller == 1) {
            oidSource = m_oidCaller;
        }
        g_pAppManager->GetEventQueue()->AddEvent(0, 0, &oidSource, &oidTarget, g_nAssignCommandEvent, CCommandHolder(pAction));
    } else if (pAction) {
        delete pAction;
    }

    return 0;
}
