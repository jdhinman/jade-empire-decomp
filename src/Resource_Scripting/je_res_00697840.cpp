// Function: je_res_00697840
// Address:  0x00697840 (506 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:07:42.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697840
/*
 * Notes:
 * Executes an NWScript bytecode script on the Aurora virtual machine, managing recursion depth, object-self context, stack preservation, return-value extraction, and debug logging (CVirtualMachine::RunScript, Resource_Scripting.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` (CVirtualMachine*) in ECX, `CExoString* psScriptName` at [esp+0x4], `uint32_t oidObject` at [esp+0x8], and `int bOidValid` at [esp+0xc] (`ret 0xc`), returning 1 on success or 0 on failure.
 * 
 * Key Struct Offsets (CVirtualMachine):
 * - +0x00/+0x04: int m_nReturnValueParameterType, int m_pReturnValue
 * - +0x08: int m_nInstructionsExecuted
 * - +0x0c: int m_nRecursionLevel (-1 when top-level idle; supports up to 8 nested scripts)
 * - +0x10: CVirtualMachineScript m_pVirtualMachineScript[8] (40 bytes each)
 * - +0x150/+0x170: int m_bValidObjectRunScript[8], uint32_t m_oidObjectRunScript[8]
 * - +0x190: CVirtualMachineStack m_cRunTimeStack (SP at +0x190, types at +0x19c, values at +0x1a0, VM back-ptr at +0x1a4)
 * - +0x3b8: CVirtualMachineImplementer* m_pCmdImplementer
 * 
 * Algorithm & Side Effects:
 * 1. If m_nRecursionLevel == -1, initializes the runtime stack (0x006946c0), binds m_pVM = this, and zeroes m_nInstructionsExecuted.
 * 2. Loads the script via SetUpParsingScripts (0x00695600); on failure logs `"[%d] Script %s Couldn't Load\n"` when nested and returns 0.
 * 3. Saves oidObject/bOidValid for the current recursion level, notifies m_pCmdImplementer (vtable +0x0c), runs ExecuteCode(0) (0x00697360), pops the script (0x00695b20), decrements m_nRecursionLevel, and restores the outer recursion level's object context.
 * 4. On nErr == 0, checks whether SP grew by 1 (capturing integer return type 3 into m_nReturnValueParameterType/m_pReturnValue) or stayed unchanged, restores SP via ModifyStackPointer (0x00694770), re-initializes the stack if back at level -1, and returns 1 (or 0 on stack imbalance/execution failure).
 * 
 * Codegen Notes:
 * - Caching `CExoDebug* pDebug = g_pExoBase->m_pcExoDebug;` before calling `pDebug->WriteToLogFile(..., psScriptName->CStr())` keeps the debug pointer live in ebp/edi across CStr(), matching all 164/164 instructions.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    const char* CStr();
};

class CExoDebug {
public:
    void WriteToLogFile(const char* szFmt, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
};
extern CExoBase* g_pExoBase;

struct CVirtualMachineScript {
    unsigned char m_data[0x28];
};

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    unsigned char* m_pchStackTypes;
    int* m_pStackNodes;
    CVirtualMachine* m_pVM;
    int m_nField18;

    void InitializeStack();
    void ModifyStackPointer(int nNewSP);
};

class CVirtualMachineImplementer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void ReportScriptStart(CExoStringObj* psScriptName);

    int m_bValidObject;
    uint32_t m_oidObject;
};

class CVirtualMachine {
public:
    int m_nReturnValueParameterType;
    int m_pReturnValue;
    int m_nInstructionsExecuted;
    int m_nRecursionLevel;
    CVirtualMachineScript m_pVirtualMachineScript[8];
    int m_bValidObjectRunScript[8];
    uint32_t m_oidObjectRunScript[8];
    CVirtualMachineStack m_cRunTimeStack;
    unsigned char m_pad1AC[0x20C];
    CVirtualMachineImplementer* m_pCmdImplementer;

    int SetUpParsingScripts(CExoStringObj* psScriptName);
    int ExecuteCode(int nParam);
    void PopScript(CVirtualMachineScript* pScript);
    int RunScript(CExoStringObj* psScriptName, uint32_t oidObject, int bOidValid);
};

int CVirtualMachine::RunScript(CExoStringObj* psScriptName, uint32_t oidObject, int bOidValid) {
    if (m_nRecursionLevel == -1) {
        m_cRunTimeStack.InitializeStack();
        m_cRunTimeStack.m_pVM = this;
        m_nInstructionsExecuted = 0;
        m_cRunTimeStack.m_nField18 = 0;
    }

    if (SetUpParsingScripts(psScriptName) == 0) {
        m_bValidObjectRunScript[m_nRecursionLevel] = bOidValid;
        m_oidObjectRunScript[m_nRecursionLevel] = oidObject;

        if (m_pCmdImplementer != 0) {
            m_pCmdImplementer->ReportScriptStart(psScriptName);
            m_pCmdImplementer->m_bValidObject = m_bValidObjectRunScript[m_nRecursionLevel];
            m_pCmdImplementer->m_oidObject = m_oidObjectRunScript[m_nRecursionLevel];
        }

        int nSavedSP = m_cRunTimeStack.m_nStackPointer;
        int nErr = ExecuteCode(0);
        PopScript(&m_pVirtualMachineScript[m_nRecursionLevel]);

        m_nRecursionLevel--;
        if (m_nRecursionLevel != -1 && m_pCmdImplementer != 0) {
            m_pCmdImplementer->m_bValidObject = m_bValidObjectRunScript[m_nRecursionLevel];
            m_pCmdImplementer->m_oidObject = m_oidObjectRunScript[m_nRecursionLevel];
        }

        if (nErr == 0) {
            if (m_nRecursionLevel != -1) {
                CExoDebug* pDebug = g_pExoBase->m_pcExoDebug;
                pDebug->WriteToLogFile("[%d] Script %s ran successfully\n", m_nRecursionLevel, psScriptName->CStr());
            }
            if (m_cRunTimeStack.m_nStackPointer == nSavedSP + 1) {
                if (m_cRunTimeStack.m_pchStackTypes[nSavedSP] == 3) {
                    m_nReturnValueParameterType = 3;
                    m_pReturnValue = m_cRunTimeStack.m_pStackNodes[nSavedSP];
                }
                m_cRunTimeStack.ModifyStackPointer(nSavedSP);
                if (m_nRecursionLevel == -1) {
                    m_cRunTimeStack.InitializeStack();
                }
                return 1;
            }
            if (m_cRunTimeStack.m_nStackPointer == nSavedSP) {
                if (m_nRecursionLevel == -1) {
                    m_cRunTimeStack.InitializeStack();
                }
                return 1;
            }
            m_cRunTimeStack.ModifyStackPointer(nSavedSP);
            if (m_nRecursionLevel == -1) {
                m_cRunTimeStack.InitializeStack();
            }
            return 0;
        }

        if (m_nRecursionLevel != -1) {
            CExoDebug* pDebug = g_pExoBase->m_pcExoDebug;
            pDebug->WriteToLogFile("[%d] Script %s Failed\n", m_nRecursionLevel, psScriptName->CStr());
        }
        return 0;
    }

    if (m_nRecursionLevel != -1) {
        CExoDebug* pDebug = g_pExoBase->m_pcExoDebug;
        pDebug->WriteToLogFile("[%d] Script %s Couldn't Load\n", m_nRecursionLevel, psScriptName->CStr());
    }
    return 0;
}
