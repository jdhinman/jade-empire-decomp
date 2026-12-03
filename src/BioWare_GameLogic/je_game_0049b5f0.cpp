// Function: je_game_0049b5f0
// Address:  0x0049b5f0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:11.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b5f0
/*
 * Notes:
 * Function sub_0049b5f0 (VA 0x0049b5f0, 131 bytes, BioWare_GameLogic.cpp) is a BioWare Odyssey scripting command handler using __thiscall with two unused 32-bit stack parameters (nCommandId, nParameters; callee cleans 8 bytes via ret 0x8). Execution loads the global application/VM manager pointer (ds:<addr>) and calls an inline getter returning the subsystem pointer at offset +0x9c, then invokes callee je_crt_006948f0 (StackPop-style __thiscall taking an out-parameter pointer to a 4-byte local at [esp+0x0]). If the pop returns 0, the function restores the SEH frame and immediately returns -100 (0xffffff9c, BioWare VM error status). On success, it constructs a 4-byte local polymorphic helper object at [esp+0x4] whose vftable pointer is written directly and whose inline virtual destructor is empty, enters EH unwind state 0 right before calling je_crt_005198a0 with arguments (value, value != 0 ? -1 : 8) compiled branchlessly via neg/sbb/and -9/add 8, and returns 0. Because the virtual destructor inlines to no instructions and nothing throws after the call, MSVC /EHsc omits the normal-path destructor call and state reset before restoring fs:0x0. Edge cases: a zero popped value passes flag 8 instead of -1 (0xffffffff), and a failed pop skips object construction entirely without modifying unwind state -1.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int* outValue);
};

struct CAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }
};

extern CAppManager* g_pAppManager;

struct CScriptActionHelper {
    virtual ~CScriptActionHelper() {}
    void Execute(int value, int flags);
};

struct CVirtualMachineCommands {
    int sub_0049b5f0(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::sub_0049b5f0(int nCommandId, int nParameters) {
    int value;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&value)) {
        return -100;
    }
    CScriptActionHelper helper;
    helper.Execute(value, value != 0 ? -1 : 8);
    return 0;
}
