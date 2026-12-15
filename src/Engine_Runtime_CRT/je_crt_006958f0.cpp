// Function: je_crt_006958f0
// Address:  0x006958f0 (348 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:59:01.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006958f0
/*
 * Notes:
 * CVirtualMachine::SaveVMState (348 B, __thiscall, 1 stack arg, ret 0x4) snapshots the currently executing NWScript recursion frame of the BioWare Aurora virtual machine into a newly allocated CVirtualMachineScript object (used for delayed actions and script state persistence).
 * 
 * Parameters & Layout:
 * - `this` (CVirtualMachine*, ECX -> EBX):
 *   - `+0x0c`: `int m_nRecursionLevel`
 *   - `+0x10`: `CVirtualMachineScript m_pVirtualMachineScript[...]` (stride `0x28`)
 *   - `+0x190`: `CVirtualMachineStack m_cStack` (`0x18` B; `+0x00` `m_nStackPointer`, `+0x14` `m_pVM`)
 *   - `+0x3ac`: `int m_nInstructPtr`, `+0x3b0`: `int m_nStackCopyBase`, `+0x3b4`: `int m_nStackCopySize`
 * - `ppScript` (CVirtualMachineScript**, [esp+0x24]): output pointer receiving the new 0x28-byte `CVirtualMachineScript` (`+0x00` `m_pStack`, `+0x04` `m_nStackSize`, `+0x08` `m_nInstructPtr`, `+0x0c` `m_nSecondaryInstructPtr`, `+0x10` `m_pCode`, `+0x14` `m_nCodeSize`, `+0x18` `m_sScriptName`, `+0x24` `m_nLoadedFromSaveGame`).
 * 
 * Behavior:
 * Allocates `*ppScript = new CVirtualMachineScript()`. If the active frame's `m_nLoadedFromSaveGame` is 0, zeroes `m_nCodeSize` and `m_pCode`; otherwise allocates a `char[]` buffer and `memcpy`s the bytecode. Copies `m_nLoadedFromSaveGame`, zeroes `m_nSecondaryInstructPtr`, stores `m_nInstructPtr` and `m_cStack.m_nStackPointer`, allocates an inline-initialized `CVirtualMachineStack` with `m_pVM = this`, invokes `CopyFromStack(&m_cStack, m_nStackCopyBase, m_nStackCopySize)`, assigns `m_sScriptName`, and returns 1.
 * 
 * Codegen: MSVC 7.1 emits SEH for `new CVirtualMachineScript()`, inlines `memcpy` (`rep movsd`/`rep movsb`) and the 5-dword zeroing `CVirtualMachineStack` constructor, and indexes `m_sScriptName` at `(m_nRecursionLevel + 1) * 0x28`.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nMemoryPool;

    CExoString& operator=(const CExoString& cOther);
};

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pchStackTypes;
    int* m_pStackNodes;
    CVirtualMachine* m_pVM;

    CVirtualMachineStack() {
        m_nStackPointer = 0;
        m_nBasePointer = 0;
        m_nTotalSize = 0;
        m_pchStackTypes = 0;
        m_pStackNodes = 0;
    }

    void CopyFromStack(CVirtualMachineStack* pSource, int nBase, int nSize);
};

class CVirtualMachineScript {
public:
    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructPtr;
    int m_nSecondaryInstructPtr;
    char* m_pCode;
    int m_nCodeSize;
    CExoString m_sScriptName;
    int m_nLoadedFromSaveGame;

    CVirtualMachineScript();
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x0c];
    int m_nRecursionLevel;
    CVirtualMachineScript m_pVirtualMachineScript[8];
    unsigned char m_pad150[0x40];
    CVirtualMachineStack m_cStack;
    unsigned char m_pad1A8[0x204];
    int m_nInstructPtr;
    int m_nStackCopyBase;
    int m_nStackCopySize;

    int SaveVMState(CVirtualMachineScript** ppScript);
};

int CVirtualMachine::SaveVMState(CVirtualMachineScript** ppScript) {
    *ppScript = new CVirtualMachineScript();
    if (m_pVirtualMachineScript[m_nRecursionLevel].m_nLoadedFromSaveGame == 0) {
        (*ppScript)->m_nCodeSize = 0;
        (*ppScript)->m_pCode = 0;
    } else {
        (*ppScript)->m_nCodeSize = m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize;
        (*ppScript)->m_pCode = new char[m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize];
        memcpy((*ppScript)->m_pCode,
               m_pVirtualMachineScript[m_nRecursionLevel].m_pCode,
               m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize);
    }
    (*ppScript)->m_nLoadedFromSaveGame = m_pVirtualMachineScript[m_nRecursionLevel].m_nLoadedFromSaveGame;
    (*ppScript)->m_nSecondaryInstructPtr = 0;
    (*ppScript)->m_nInstructPtr = m_nInstructPtr;
    (*ppScript)->m_nStackSize = m_cStack.m_nStackPointer;
    (*ppScript)->m_pStack = new CVirtualMachineStack();
    (*ppScript)->m_pStack->m_pVM = this;
    (*ppScript)->m_pStack->CopyFromStack(&m_cStack, m_nStackCopyBase, m_nStackCopySize);
    (*ppScript)->m_sScriptName = m_pVirtualMachineScript[m_nRecursionLevel].m_sScriptName;
    return 1;
}
