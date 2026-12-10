// Function: je_crt_00694bd0
// Address:  0x00694bd0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:40:35.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694bd0
/*
 * Notes:
 * CVirtualMachine::StackPopEngineStructure pops a typed engine structure (such as CGameEffect or CEvent) from the top of the NWScript VM stack, clones it via the registered VM implementer, and clears the stack slot.
 * 
 * Parameters: int nStructType (0-based engine structure subtype, encoded on the stack as nStructType + 16) and void** ppOutStruct (receives cloned object pointer; ret 8).
 * 
 * Key fields: CVirtualMachine::m_cStack (+0x190: m_nStackPointer at +0x190, signed char* m_pTypes at +0x19C, void** m_pValues at +0x1A0) and m_pImplementer (+0x3B8, exposing virtual CopyEngineStructure at vtable +0x20).
 * 
 * Algorithm: Returns 0 if m_nStackPointer <= 0. Computes nTop = m_nStackPointer - 1 and verifies m_pTypes[nTop] == nStructType + 16; returns 0 on mismatch. Verifies m_pImplementer != 0; returns 0 if null. Calls *ppOutStruct = m_pImplementer->CopyEngineStructure(nStructType, m_pValues[nTop]), clears the slot via m_cStack.ClearStackEntry(nTop), and returns 1.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push ebx after the non-empty check and shares a single return-0 exit block for both the type-mismatch and null-implementer checks.
 */

class CVirtualMachineImplementer {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void* CopyEngineStructure(int nStructType, void* pSource);
};

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nPad0[2];
    signed char* m_pTypes;
    void** m_pValues;

    void ClearStackEntry(int nIndex);
};

class CVirtualMachine {
public:
    int m_nPad0[100];
    CVirtualMachineStack m_cStack;
    int m_nPad1[133];
    CVirtualMachineImplementer* m_pImplementer;

    int StackPopEngineStructure(int nStructType, void** ppOutStruct);
};

int CVirtualMachine::StackPopEngineStructure(int nStructType, void** ppOutStruct) {
    int nTop = m_cStack.m_nStackPointer;
    if (nTop <= 0) {
        return 0;
    }
    if (m_cStack.m_pTypes[--nTop] != nStructType + 16) {
        return 0;
    }
    void* pVal = m_cStack.m_pValues[nTop];
    if (!m_pImplementer) {
        return 0;
    }
    *ppOutStruct = m_pImplementer->CopyEngineStructure(nStructType, pVal);
    m_cStack.ClearStackEntry(nTop);
    return 1;
}
