// Function: je_res_00697a60
// Address:  0x00697a60 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:04:08.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697a60
/*
 * Notes:
 * CVirtualMachine::RunScriptSituation resumes a saved NWScript execution context (delayed action/script situation) by restoring its saved stack into the VM, executing bytecode from the saved instruction pointer, and releasing the `CVirtualMachineScript` object.
 * 
 * Parameters and struct layout:
 * - `this` (`CVirtualMachine*`, ECX): Aurora script VM with `m_nInstructionsExecuted` at `+0x08`, `m_nRecursionLevel` at `+0x0C`, `SVirtualMachineCallFrame m_aCallFrames[8]` (stride `0x28`) at `+0x10`, `m_bValidObjectRunScript[8]` at `+0x150`, `m_oidObjectRunScript[8]` at `+0x170`, embedded `CVirtualMachineStack m_cStack` at `+0x190` (`+0x00` `m_nStackPointer`, `+0x08` `m_nBasePointer`, `+0x14` `m_pVM`), `m_nReturnValueType` at `+0x1A8`, and `CVirtualMachineCmdImplementer* m_pCmdImplementer` at `+0x3B8` (`+0x04` `m_bObjectValid`, `+0x08` `m_oidObject`).
 * - `pScript` (`CVirtualMachineScript*`, stack arg 1): saved script situation holding `CVirtualMachineStack* m_pStack` at `+0x00` and `int32_t m_nInstructionPointer` at `+0x08`.
 * - `oidObject` (`uint32_t`, stack arg 2) and `bObjectValid` (`int32_t`, stack arg 3): target object context for the resumed script.
 * 
 * Algorithm and side effects:
 * 1. Clears `m_cStack`, copies `m_nStackPointer` and `m_nBasePointer` from `pScript->m_pStack`, binds `m_cStack.m_pVM = this`, and copies the stack payload via `CopyFromStack(pScript->m_pStack, 0, 0)` (`0x6951a0`).
 * 2. Deletes and nulls `pScript->m_pStack` if non-null, resets `m_nReturnValueType = 0` and `m_nInstructionsExecuted = 0`, and calls `SetUpParsingScript(pScript)` (`0x695820`).
 * 3. If setup succeeds (`== 0`), records `bObjectValid` and `oidObject` at `[m_nRecursionLevel]` (and mirrors them into `m_pCmdImplementer` if present), runs `ExecuteCode(pScript->m_nInstructionPointer)` (`0x697360`), cleans up `&m_aCallFrames[m_nRecursionLevel]` (`0x695b20`), decrements `m_nRecursionLevel`, deletes `pScript`, and returns `nError == 0`.
 * 4. On setup failure, deletes `pScript` and returns `0`.
 * 
 * Compiler codegen notes:
 * - Wrapping the success path in `if (SetUpParsingScript(pScript) == 0)` places the failure `delete pScript; return 0;` block at the function tail (`0x697b61`).
 * - Because `pScript` has already been dereferenced before `delete pScript`, MSVC 7.1 omits redundant null checks around both `delete pScript` calls while keeping the explicit check for `pScript->m_pStack`.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int32_t m_nStackPointer;
    int32_t m_nReserved04;
    int32_t m_nBasePointer;
    int32_t m_nReserved0C;
    int32_t m_nReserved10;
    CVirtualMachine* m_pVM;

    ~CVirtualMachineStack();
    void ClearStack();
    void CopyFromStack(CVirtualMachineStack* pSource, int32_t nOffset, int32_t nCount);
};

class CVirtualMachineScript {
public:
    CVirtualMachineStack* m_pStack;
    int32_t m_nCodeSize;
    int32_t m_nInstructionPointer;

    ~CVirtualMachineScript();
};

struct SVirtualMachineCallFrame {
    unsigned char m_data[0x28];
};

class CVirtualMachineCmdImplementer {
public:
    unsigned char m_pad00[0x04];
    int32_t m_bObjectValid;
    uint32_t m_oidObject;
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x08];
    int32_t m_nInstructionsExecuted;
    int32_t m_nRecursionLevel;
    SVirtualMachineCallFrame m_aCallFrames[8];
    int32_t m_bValidObjectRunScript[8];
    uint32_t m_oidObjectRunScript[8];
    CVirtualMachineStack m_cStack;
    int32_t m_nReturnValueType;
    unsigned char m_pad1AC[0x20C];
    CVirtualMachineCmdImplementer* m_pCmdImplementer;

    int32_t SetUpParsingScript(CVirtualMachineScript* pScript);
    int32_t ExecuteCode(int32_t nInstructionPointer);
    void CleanUpCallFrame(SVirtualMachineCallFrame* pFrame);

    int32_t RunScriptSituation(CVirtualMachineScript* pScript, uint32_t oidObject, int32_t bObjectValid);
};

int32_t CVirtualMachine::RunScriptSituation(CVirtualMachineScript* pScript, uint32_t oidObject, int32_t bObjectValid) {
    m_cStack.ClearStack();
    m_cStack.m_nStackPointer = pScript->m_pStack->m_nStackPointer;
    m_cStack.m_nBasePointer = pScript->m_pStack->m_nBasePointer;
    m_cStack.m_pVM = this;
    m_cStack.CopyFromStack(pScript->m_pStack, 0, 0);

    if (pScript->m_pStack) {
        delete pScript->m_pStack;
        pScript->m_pStack = 0;
    }

    m_nReturnValueType = 0;
    m_nInstructionsExecuted = 0;
    if (SetUpParsingScript(pScript) == 0) {
        m_bValidObjectRunScript[m_nRecursionLevel] = bObjectValid;
        m_oidObjectRunScript[m_nRecursionLevel] = oidObject;

        if (m_pCmdImplementer) {
            m_pCmdImplementer->m_bObjectValid = m_bValidObjectRunScript[m_nRecursionLevel];
            m_pCmdImplementer->m_oidObject = m_oidObjectRunScript[m_nRecursionLevel];
        }

        int32_t nError = ExecuteCode(pScript->m_nInstructionPointer);
        CleanUpCallFrame(&m_aCallFrames[m_nRecursionLevel]);
        m_nRecursionLevel--;

        delete pScript;
        return nError == 0;
    }

    delete pScript;
    return 0;
}
