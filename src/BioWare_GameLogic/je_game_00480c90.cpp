// Function: je_game_00480c90
// Address:  0x00480c90 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:54:00.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480c90
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandFloatToInt (0x00480C90, 104 bytes, BioWare_GameLogic.cpp) implements the NWScript FloatToInt(float fFloat) virtual machine command.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachineCmdImplementer*): NWScript command dispatcher (ret 0x8).
 * - nCommandId (int), nParameters (int): standard VM command arguments (unused by body).
 * - Global g_pAppManager (0x0076C924): provides m_pVirtualMachine (+0x9C) with StackPopFloat (0x00694970) and StackPushInteger (0x00694940).
 * 
 * Algorithm & Side Effects:
 * Caches pVM = g_pAppManager->m_pVirtualMachine and pops a single-precision float from the VM stack via StackPopFloat(&fValue). If the pop fails, returns -100 (0xFFFFFF9C, stack underflow). Otherwise truncates fValue toward zero via MSVC 7.1's inline x87 control-word fistp sequence (fnstcw / or ah, 0x0C / fldcw / fistp / fldcw), pushes the resulting 32-bit signed integer onto the VM stack via StackPushInteger, and returns 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Modding & Codegen Notes:
 * Canonical NWScript floating-point truncation opcode. Under MSVC 7.1 /O2, the ternary return pVM->StackPushInteger((int)fValue) ? 0 : -99 lowers branchlessly via neg / sbb / and 0x63 / add -99 while keeping pVM in esi across both VM stack calls.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopFloat(float* pfOutValue);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandFloatToInt(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandFloatToInt(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fValue;
    if (!pVM->StackPopFloat(&fValue)) {
        return -100;
    }
    return pVM->StackPushInteger((int)fValue) ? 0 : -99;
}
