// Function: je_game_0047b910
// Address:  0x0047b910 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:31:47.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b910
/*
 * Notes:
 * CScriptCommands::ExecuteCommandActionTarget (BioWare_GameLogic.cpp, 0x0047b910, 297 bytes) handles virtual-machine scripting commands 0x1E3 and 0x1E4, popping a target object ID from the VM stack and enqueueing a targeted front-of-queue creature action (action ID 0x15 or 0x16) on the script caller.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CScriptCommands* command dispatcher with calling object OID at +0x08 (m_oidCaller).
 * - nCommandId (int32_t): VM opcode (0x1E3 dispatches action 0x15; 0x1E4 dispatches action 0x16).
 * - nNumArgs (int32_t): VM argument count (unused, ret 0x08).
 * - CCreatureActor: virtual GetStats() at vtable +0x7C returning CCreatureStats* with m_bCanAct flag at +0xA8; AddActionToFront takes 26 arguments (actionId, group 0xFFFF, type 3 + &oidTarget, type 1 + &nFlag, and 20 zero padding arguments).
 * 
 * Algorithm & Side Effects:
 * Pops oidTarget via g_pAppManager->GetVM()->StackPopObject(&oidTarget), returning -100 on VM stack underflow. Resolves the caller creature via g_pAppManager->GetObjectArray()->GetCreatureById(&oidCaller). If the creature exists, has stats, and m_bCanAct is non-zero, queues action 0x15 (for 0x1E3) or 0x16 (for 0x1E4) with group 0xFFFF, object parameter &oidTarget (type 3), and flag &nFlag = 1 (type 1), then returns 0.
 * 
 * Compiler Codegen Notes:
 * Binding pVM = g_pAppManager->GetVM() before initializing nFlag = 1 aligns the prologue register phase (g_pAppManager in eax, &oidTarget in edx) and schedules mov DWORD PTR [esp+0x8], 1 immediately after push edx, matching all 108 instructions.
 */

#include "je_common.h"

class CCreatureStats {
public:
    uint8_t m_pad00[0xA8];
    int32_t m_bCanAct;
};

class CCreatureActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {}
    virtual CCreatureStats* GetStats() { return 0; }

    void AddActionToFront(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t nParamType0, void* pParam0,
        uint32_t nParamType1, void* pParam1,
        uint32_t nP2, void* pP2,
        uint32_t nP3, void* pP3,
        uint32_t nP4, void* pP4,
        uint32_t nP5, void* pP5,
        uint32_t nP6, void* pP6,
        uint32_t nP7, void* pP7,
        uint32_t nP8, void* pP8,
        uint32_t nP9, void* pP9,
        uint32_t nP10, void* pP10,
        uint32_t nP11, void* pP11);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOutOid);
};

class CObjectArray {
public:
    CCreatureActor* GetCreatureById(uint32_t* pOid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVM;
    CObjectArray* m_pObjectArray;

    CVirtualMachine* GetVM() { return m_pVM; }
    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_oidCaller;

    int32_t ExecuteCommandActionTarget(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CScriptCommands::ExecuteCommandActionTarget(int32_t nCommandId, int32_t nNumArgs) {
    uint32_t oidTarget;
    CVirtualMachine* pVM = g_pAppManager->GetVM();
    int32_t nFlag = 1;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    uint32_t oidCaller = m_oidCaller;
    CCreatureActor* pActor = g_pAppManager->GetObjectArray()->GetCreatureById(&oidCaller);
    if (!pActor || !pActor->GetStats() || !pActor->GetStats()->m_bCanAct) {
        return 0;
    }

    if (nCommandId == 0x1E3) {
        pActor->AddActionToFront(0x15, 0xFFFF, 3, &oidTarget, 1, &nFlag,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    }

    if (nCommandId == 0x1E4) {
        pActor->AddActionToFront(0x16, 0xFFFF, 3, &oidTarget, 1, &nFlag,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }

    return 0;
}
