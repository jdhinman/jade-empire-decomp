// Function: je_crt_006951a0
// Address:  0x006951a0 (705 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:41:50.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006951a0
/*
 * Notes:
 * Subsystem & Role:
 * `CVirtualMachineStack::CopyFromStack` (`Engine_Runtime_CRT.cpp`) clones a slice of an NWScript virtual machine stack—both the base-pointer globals section and the top-of-stack locals section—into the destination stack, performing deep copies of `CExoString` values and engine-defined script structures (types `0x10..0x19`) for saved script situations (`DelayCommand`, `AssignCommand`, savegames).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CVirtualMachineStack*`): `int m_nStackPointer` (`+0x00`), `int m_nBasePointer` (`+0x04`), `int m_nTotalSize` (`+0x08`), `char* m_pchStackTypes` (`+0x0c`), `int* m_pStackNodes` (`+0x10`), and `CVirtualMachine* m_pVM` (`+0x14`, pointing to `CVirtualMachineImplementer* m_pCmdImplementer` at `+0x3b8`, vtable `+0x20` = `CopyGameDefinedStructure`).
 * - `pStack` (`CVirtualMachineStack*`): source VM stack.
 * - `nStackSizeToSave`, `nBaseStackSizeToSave` (`int`): byte sizes of top-of-stack and base-stack regions to copy (converted to 4-byte slot counts via arithmetic shift right by 2).
 * 
 * Algorithm & Side Effects:
 * Clears the destination stack via `ClearStack()`, zeroes all five stack fields, and shifts both byte sizes right by 2. If both slot counts are zero, defaults to copying the entire source base and top stack. Clamps both counts to `[0, 0x10000]` and caps `nBaseStackSizeToSave` against `pStack->m_nBasePointer` (twice, preserving the original duplicate clamp). If the combined slot count is zero, returns immediately. Otherwise allocates `nTotal + 16` type bytes and node integers, copies the top and base `m_pchStackTypes` slices via `memcpy`, and runs two loops (base slots, then top slots) copying node values: type `5` allocates `new CExoString()` and copies via `operator=`, types `0x10..0x19` delegate to `m_pVM->m_pCmdImplementer->CopyGameDefinedStructure(type - 0x10, pNode)`, and all other scalar types copy verbatim.
 * 
 * Codegen Notes:
 * Zeroing the five stack fields before `>>= 2`, writing `pStack->m_nBasePointer < nBaseStackSizeToSave` in both clamps, ordering `nStackSizeToSave` before `nBaseStackSizeToSave` in the zero-default branch, parenthesizing `(pStack->m_pchStackTypes - nCount) + nPtr` in `memcpy`, and caching `char cType = m_pchStackTypes[m_nBasePointer + j]` in Loop 2 reproduce all 239 instructions and SEH states (`0..1`) identically.
 */

// CVirtualMachineStack::CopyFromStack - BioWare Aurora Engine NWScript VM Stack Cloning

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString& operator=(const CExoString& rOther);
};

class CVirtualMachineImplementer {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void* CopyGameDefinedStructure(int nEngineType, void* pStruct); // +0x20
};

class CVirtualMachine {
public:
    unsigned char m_nPad00[0x3b8];
    CVirtualMachineImplementer* m_pCmdImplementer; // +0x3b8
};

class CVirtualMachineStack {
public:
    int m_nStackPointer;         // +0x00
    int m_nBasePointer;          // +0x04
    int m_nTotalSize;            // +0x08
    char* m_pchStackTypes;       // +0x0c
    int* m_pStackNodes;          // +0x10
    CVirtualMachine* m_pVM;      // +0x14

    void ClearStack();
    void CopyFromStack(CVirtualMachineStack* pStack, int nStackSizeToSave, int nBaseStackSizeToSave);
};

void CVirtualMachineStack::CopyFromStack(CVirtualMachineStack* pStack, int nStackSizeToSave, int nBaseStackSizeToSave) {
    ClearStack();

    m_pchStackTypes = 0;
    m_pStackNodes = 0;
    m_nTotalSize = 0;
    m_nBasePointer = 0;
    m_nStackPointer = 0;

    nStackSizeToSave >>= 2;
    nBaseStackSizeToSave >>= 2;

    if (nStackSizeToSave == 0 && nBaseStackSizeToSave == 0) {
        nStackSizeToSave = pStack->m_nStackPointer - pStack->m_nBasePointer;
        nBaseStackSizeToSave = pStack->m_nBasePointer;
    }

    if (nBaseStackSizeToSave > 0x10000) {
        nBaseStackSizeToSave = 0x10000;
    } else if (nBaseStackSizeToSave < 0) {
        nBaseStackSizeToSave = 0;
    }
    if (pStack->m_nBasePointer < nBaseStackSizeToSave) {
        nBaseStackSizeToSave = pStack->m_nBasePointer;
    }

    if (nStackSizeToSave > 0x10000) {
        nStackSizeToSave = 0x10000;
    } else if (nStackSizeToSave < 0) {
        nStackSizeToSave = 0;
    }
    if (pStack->m_nBasePointer < nBaseStackSizeToSave) {
        nBaseStackSizeToSave = pStack->m_nBasePointer;
    }

    if (nStackSizeToSave + nBaseStackSizeToSave == 0) {
        return;
    }

    int nTotal = nStackSizeToSave + nBaseStackSizeToSave;
    int nAlloc = nTotal + 16;
    m_pchStackTypes = new char[nAlloc];
    m_pStackNodes = new int[nAlloc];
    m_nTotalSize = nAlloc;
    m_nStackPointer = nTotal;
    m_nBasePointer = nBaseStackSizeToSave;

    memcpy(m_pchStackTypes + nBaseStackSizeToSave,
           (pStack->m_pchStackTypes - nStackSizeToSave) + pStack->m_nStackPointer,
           nStackSizeToSave);
    memcpy(m_pchStackTypes,
           (pStack->m_pchStackTypes - nBaseStackSizeToSave) + pStack->m_nBasePointer,
           nBaseStackSizeToSave);

    for (int i = 0; i < nBaseStackSizeToSave; i++) {
        int nSrcIdx = pStack->m_nBasePointer - nBaseStackSizeToSave + i;
        if (m_pchStackTypes[i] == 5) {
            CExoString* pSrcStr = (CExoString*)pStack->m_pStackNodes[nSrcIdx];
            CExoString* pNewStr = new CExoString();
            *pNewStr = *pSrcStr;
            m_pStackNodes[i] = (int)pNewStr;
        } else if (m_pchStackTypes[i] >= 0x10 && m_pchStackTypes[i] <= 0x19) {
            m_pStackNodes[i] = (int)m_pVM->m_pCmdImplementer->CopyGameDefinedStructure(
                pStack->m_pchStackTypes[nSrcIdx] - 0x10, (void*)pStack->m_pStackNodes[nSrcIdx]);
        } else {
            m_pStackNodes[i] = pStack->m_pStackNodes[nSrcIdx];
        }
    }

    for (int j = 0; j < nStackSizeToSave; j++) {
        int nSrcIdx = pStack->m_nStackPointer - nStackSizeToSave + j;
        char cType = m_pchStackTypes[m_nBasePointer + j];
        if (cType == 5) {
            CExoString* pSrcStr = (CExoString*)pStack->m_pStackNodes[nSrcIdx];
            CExoString* pNewStr = new CExoString();
            *pNewStr = *pSrcStr;
            m_pStackNodes[m_nBasePointer + j] = (int)pNewStr;
        } else if (cType >= 0x10 && cType <= 0x19) {
            m_pStackNodes[m_nBasePointer + j] = (int)m_pVM->m_pCmdImplementer->CopyGameDefinedStructure(
                pStack->m_pchStackTypes[nSrcIdx] - 0x10, (void*)pStack->m_pStackNodes[nSrcIdx]);
        } else {
            m_pStackNodes[m_nBasePointer + j] = pStack->m_pStackNodes[nSrcIdx];
        }
    }
}
