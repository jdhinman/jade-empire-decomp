// Function: je_game_0048acb0
// Address:  0x0048acb0 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:24:20.619Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048acb0
/*
 * Notes:
 * Role & Subsystem:
 * CVirtualMachineCommands::ExecuteCommandSetModuleOption(int nCommandId, int nParameters) (BioWare_GameLogic.cpp, NWScript virtual machine command dispatch table) implements a single-integer script command. It pops an integer argument from the script virtual machine stack and forwards it to the active module's subsystem via virtual slot 54 (+0xD8).
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (2 stack arguments nCommandId and nParameters, callee cleans 8 bytes via ret 0x8; ECX/this and both arguments are unused in the body, matching the uniform NWScript command handler signature).
 * - Global singleton g_pAppManager (CAppManager*): holds CVirtualMachine* m_pVirtualMachine at offset +0x9C and CWorldManager* m_pWorldManager at offset +0xA0.
 * - CVirtualMachine::StackPopInteger(int*): pops a 32-bit integer from the VM stack, returning non-zero on success or 0 on stack underflow.
 * - CWorldManager::GetActiveModule(): returns the active CGameModule*.
 * - CGameModule: holds CScriptSubSystem* m_pSubSystem at offset +0x1C8, whose virtual method ApplyScriptParameter(int) sits at vtable offset +0xD8 (slot 54).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Calls g_pAppManager->m_pVirtualMachine->StackPopInteger(&nValue). If the pop fails, returns -100 (0xFFFFFF9C, the Aurora VM stack-underflow error code) immediately. Otherwise, retrieves the active module from g_pAppManager->m_pWorldManager->GetActiveModule(), invokes pModule->m_pSubSystem->ApplyScriptParameter(nValue), and returns 0 (success).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) allocates a single 4-byte stack slot for nValue via push ecx (no callee-saved registers needed). The early return -100 is emitted inline before the success path, reloading g_pAppManager from global memory after StackPopInteger and dispatching the virtual call through [edx+0xd8] before clearing EAX and returning.
 */

struct CScriptSubSystem {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void ApplyScriptParameter(int nValue);
};

struct CGameModule {
    unsigned char m_pad00[0x1C8];
    CScriptSubSystem* m_pSubSystem;
};

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
};

struct CWorldManager {
    CGameModule* GetActiveModule();
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CWorldManager* m_pWorldManager;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCommands {
    int ExecuteCommandSetModuleOption(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetModuleOption(int nCommandId, int nParameters) {
    int nValue;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    CWorldManager* pWorld = g_pAppManager->m_pWorldManager;
    CGameModule* pModule = pWorld->GetActiveModule();
    pModule->m_pSubSystem->ApplyScriptParameter(nValue);
    return 0;
}
