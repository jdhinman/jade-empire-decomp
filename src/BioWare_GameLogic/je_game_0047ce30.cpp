// Function: je_game_0047ce30
// Address:  0x0047ce30 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:20:08.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ce30
/*
 * Notes:
 * Subsystem: BioWare Jade Empire NWScript Virtual Machine Action Commands (`CVirtualMachineCommands::ExecuteCommandActionRandomWalk(int, int)`). Function je_game_0047ce30 (VA 0x0047CE30, 415 bytes) implements the NWScript `ActionRandomWalk` command, optionally popping a walk-flags integer from the script stack (defaulting to `7`), resolving the current script runner object, and queueing AI action ID `0x19` (`CCreature::AIActionRandomWalk`) with the object's current 3D position, its containing area's object ID, and the walk flags.
 * 
 * ABI & Register Mapping: `__thiscall` with 2 stack arguments (`int nCmdId`, `int nNumParams` at `[esp+0x34]`; callee cleans 8 bytes via `ret 0x8`) and 32-bit int return in EAX (`0` on success/no-op, `-100` / `0xFFFFFF9C` `VM_ERROR_STACK_UNDERFLOW` on stack pop failure). Stack frame is `sub esp, 0x28` protected by an MSVC 7.1 `/GS` security cookie at `[esp+0x24]` (triggered by the 16-byte `CActionResRef` local `m_szResRef[16]` at `[esp+0x1c]`). `this` enters in ECX and is saved in ESI; EDI is shrink-wrapped inside the resolved-object branch to hold `pArea`; ESI is reused inside the inlined `IsActionQueueEnabled()` call to hold `this` across the two virtual `AsCreature()` calls.
 * 
 * Struct Layouts & Callees: `CVirtualMachineCommands` holds `int m_nObjectValid` at `+0x04` and `unsigned int m_nObjectId` at `+0x08`. `CGameRules` (`g_pRules`) holds `CVirtualMachine* m_pVM` at `+0x9C` and `CObjectLookupManager* m_pWorld` at `+0xA0`. `CExoDebugWrapper` (`g_pExoDebug`) holds `void* m_pLog` at `+0x08`. `CActionArea` holds `unsigned int m_nAreaObjectId` at `+0x08`. `CScriptGameObject` exposes virtual `AsCreature()` at vtable slot 31 (`+0x7C`), returning `CCreatureAIState*` with `void* m_pActionQueue` (enabled flag/queue ptr) at `+0xA8`. Callees: `je_game_00654070` (`LogScriptDebug`), `je_crt_006948f0` (`CVirtualMachine::StackPopInteger`), `je_crt_006b2a40` (`__security_check_cookie`), `je_game_004610b0` (`GetGameObject`), `je_game_004123d0` (`GetPosition`), `je_game_004d8180` (`GetArea`), `je_res_00654d20` (`CActionResRef::CActionResRef`), and `je_crt_00479be0` (`AddAction`, 26 arguments).
 * 
 * Algorithm & Edge Cases: Logs `"ActionRandomWalk"`, defaults `nWalkFlags = 7`, pops `nWalkFlags` if `nNumParams > 0` (returning `-100` on failure). When `m_nObjectValid == 1` and `GetGameObject(&nObjId, &pObj) == g_nCreatureObjectType`, captures `*pObj->GetPosition()`, `pArea = pObj->GetArea()`, and default-constructs unused `CActionResRef`. If `pArea != NULL`, checks `pObj->IsActionQueueEnabled()` (returning `0` without logging success if disabled), overwrites `nObjId` with `pArea->m_nAreaObjectId`, enqueues action `(0x19, 0xFFFF, 2, &vPos.x, 2, &vPos.y, 2, &vPos.z, 3, &nObjId, 1, &nWalkFlags, 0..0)`, and logs `"ActionRandomWalk successful."`. Otherwise logs `"ActionRandomWalk failed."` and returns `0`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Implementing BioWare's inline member helper `void* CScriptGameObject::IsActionQueueEnabled()` (matching sibling `je_game_0047c9e0`) binds the inlined `this` pointer to ESI across the two virtual `AsCreature()` calls while leaving the caller's address-taken `pObj` escaped on the stack, so VC7.1 reloads `mov ecx, DWORD PTR [esp+0x54]` at L91 for `pObj->AddAction(...)` instead of reusing ESI, achieving a 100% 127/127 instruction match.
 */

#include "je_common.h"

extern "C" void __cdecl LogScriptDebug(void* pLog, const char* szMsg);

struct CExoDebugWrapper {
    unsigned char m_pad00[0x8];
    void* m_pLog;
};

extern CExoDebugWrapper* g_pExoDebug;
extern unsigned char g_nCreatureObjectType;

struct CActionArea {
    unsigned char m_pad00[0x8];
    unsigned int m_nAreaObjectId;
};

struct CCreatureAIState {
    unsigned char m_pad00[0xa8];
    void* m_pActionQueue;
};

class CActionResRef {
public:
    char m_szResRef[16];
    CActionResRef();
};

class CScriptGameObject {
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
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureAIState* AsCreature() = 0;

    void* IsActionQueueEnabled() {
        if (AsCreature()) {
            return AsCreature()->m_pActionQueue;
        }
        return 0;
    }

    Vector3* GetPosition();
    CActionArea* GetArea();
    void AddAction(
        int nActionId, int nGroupId,
        int nType1, void* pArg1,
        int nType2, void* pArg2,
        int nType3, void* pArg3,
        int nType4, void* pArg4,
        int nType5, void* pArg5,
        int nType6, void* pArg6,
        int nType7, void* pArg7,
        int nType8, void* pArg8,
        int nType9, void* pArg9,
        int nType10, void* pArg10,
        int nType11, void* pArg11,
        int nType12, void* pArg12);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutVal);
};

class CObjectLookupManager {
public:
    unsigned char GetGameObject(unsigned int* pId, CScriptGameObject** ppOutObj);
};

class CGameRules {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CObjectLookupManager* m_pWorld;
};

extern CGameRules* g_pRules;

class CVirtualMachineCmdImplementer {
public:
    unsigned char m_pad00[0x4];
    int m_nObjectValid;
    unsigned int m_nObjectId;

    int ExecuteCommandActionRandomWalk(int nCmdId, int nNumParams);
};

int CVirtualMachineCmdImplementer::ExecuteCommandActionRandomWalk(int nCmdId, int nNumParams) {
    LogScriptDebug(g_pExoDebug->m_pLog, "ActionRandomWalk");
    CVirtualMachine* pVM = g_pRules->m_pVM;
    int nWalkFlags = 7;
    if (nNumParams > 0) {
        if (!pVM->StackPopInteger(&nWalkFlags)) {
            return -100;
        }
    }
    if (m_nObjectValid == 1) {
        unsigned int nObjId = m_nObjectId;
        CScriptGameObject* pObj;
        CObjectLookupManager* pWorld = g_pRules->m_pWorld;
        if (pWorld->GetGameObject(&nObjId, &pObj) == g_nCreatureObjectType) {
            Vector3 vPos = *pObj->GetPosition();
            CActionArea* pArea = pObj->GetArea();
            CActionResRef sUnused;
            if (pArea != 0) {
                if (!pObj->IsActionQueueEnabled()) {
                    return 0;
                }
                nObjId = pArea->m_nAreaObjectId;
                pObj->AddAction(
                    0x19, 0xffff,
                    2, &vPos.x,
                    2, &vPos.y,
                    2, &vPos.z,
                    3, &nObjId,
                    1, &nWalkFlags,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0);
            }
            LogScriptDebug(g_pExoDebug->m_pLog, "ActionRandomWalk successful.");
            return 0;
        }
    }
    LogScriptDebug(g_pExoDebug->m_pLog, "ActionRandomWalk failed.");
    return 0;
}
