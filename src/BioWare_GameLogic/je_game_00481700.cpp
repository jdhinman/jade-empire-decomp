// Function: je_game_00481700
// Address:  0x00481700 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:21:25.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481700
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetGlobalNumber (0x00481700, __thiscall, 2 stack args, ret 0x8) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a variable name string from the VM stack, looks up its 16-bit unsigned global value, and pushes the zero-extended integer back onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - nCommandId, nParameters: standard Aurora VM command dispatch arguments (unused in body; 8 bytes cleaned via ret 0x8).
 * - g_pAppManager (0x0076C924): global application manager holding CVirtualMachine* m_pVirtualMachine (+0x9C) and CGlobalVariableTable* m_pGlobalVarTable (+0xA0).
 * - Local sVarName ([esp+0x4]): 12-byte CExoString constructed via 0x00653480 and destroyed via 0x005A1A50 under MSVC fs:0 SEH.
 * 
 * Algorithm & Return Codes:
 * 1. Caches pVM = g_pAppManager->m_pVirtualMachine in esi and constructs sVarName.
 * 2. Calls CVirtualMachine::StackPopString (0x00694AF0); returns -100 (0xFFFFFF9C, VM stack underflow) on failure.
 * 3. Queries CGlobalVariableTable::GetGlobalNumber (0x00429720) via inline GetGlobalVarTable() and zero-extends the uint16_t result (movzx ecx, ax).
 * 4. Calls CVirtualMachine::StackPushInteger (0x00694940); returns -99 (0xFFFFFF9D, VM stack overflow) on failure, or 0 on success.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* psValue);
    int32_t StackPushInteger(int32_t nValue);
};

class CGlobalVariableTable {
public:
    uint16_t GetGlobalNumber(const CExoString* psName);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGlobalVariableTable* m_pGlobalVarTable;

    CGlobalVariableTable* GetGlobalVarTable() {
        return m_pGlobalVarTable;
    }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetGlobalNumber(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetGlobalNumber(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sVarName;

    if (!pVM->StackPopString(&sVarName)) {
        return -100;
    }

    uint16_t nValue = g_pAppManager->GetGlobalVarTable()->GetGlobalNumber(&sVarName);
    if (!pVM->StackPushInteger(nValue)) {
        return -99;
    }

    return 0;
}
