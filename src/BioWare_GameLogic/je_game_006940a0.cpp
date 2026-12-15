// Function: je_game_006940a0
// Address:  0x006940a0 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:18:47.367Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006940a0
/*
 * Notes:
 * CVirtualMachineStack::CopyFromStack (BioWare_GameLogic.cpp) copies a typed NWScript VM stack slot from nSourceIndex to nDestIndex, properly destroying any prior heap-allocated string or engine-defined structure at the destination and deep-copying the source value.
 * 
 * Parameters and struct layout:
 * - __thiscall taking two int arguments: nSourceIndex (+0x04) and nDestIndex (+0x08).
 * - CVirtualMachineStack layout: int m_nStackPointer (+0x00), int m_nBasePointer (+0x04), int m_nTotalSize (+0x08), char* m_pchStackTypes (+0x0C), int* m_pStackNodes (+0x10), CVirtualMachine* m_pVM (+0x14).
 * - CVirtualMachine stores CVirtualMachineCmdImplementer* m_pCmdImplementer at +0x3B8, exposing DestroyGameDefinedStructure (vtable +0x18) and CopyGameDefinedStructure (vtable +0x20).
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if nSourceIndex < 0, nDestIndex < 0, or m_pVM is null.
 * 2. If nDestIndex == m_nStackPointer, calls AddToTopOfStack(m_pchStackTypes[nSourceIndex]) to grow/register the top stack slot.
 * 3. Releases the previous value at nDestIndex: deletes CExoString* for type 5, or calls DestroyGameDefinedStructure(type - 0x10, ptr) for engine structure types 0x10..0x19 when non-null.
 * 4. Copies m_pchStackTypes[nSourceIndex] into m_pchStackTypes[nDestIndex].
 * 5. Deep-copies the source value: allocates a new CExoString and assigns *pSrcStr for type 5, calls CopyGameDefinedStructure(type - 0x10, ptr) for types 0x10..0x19, or copies the raw 32-bit slot word for primitive types.
 * 
 * Edge cases and codegen notes:
 * Guards against negative indices, null m_pVM, and null destination pointers before destruction. Under MSVC 7.1 /O2 /EHsc, operator new CExoString() installs an SEH frame (fs:[0], state 0 around the default constructor and -1 before operator=), and passing (void*)m_pStackNodes[nSourceIndex] directly into CopyGameDefinedStructure reproduces the exact EBP/ECX/EBX load scheduling and tail-duplicated epilogues.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CVirtualMachineCmdImplementer {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void DestroyGameDefinedStructure(int nEngineType, void* pStructure);
    virtual void VFunc1C();
    virtual void* CopyGameDefinedStructure(int nEngineType, void* pStructure);
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x3B8];
    CVirtualMachineCmdImplementer* m_pCmdImplementer;
};

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pchStackTypes;
    int* m_pStackNodes;
    CVirtualMachine* m_pVM;

    void AddToTopOfStack(int nType);
    void CopyFromStack(int nSourceIndex, int nDestIndex);
};

void CVirtualMachineStack::CopyFromStack(int nSourceIndex, int nDestIndex) {
    if (nSourceIndex < 0 || nDestIndex < 0 || !m_pVM) {
        return;
    }

    if (nDestIndex == m_nStackPointer) {
        AddToTopOfStack(m_pchStackTypes[nSourceIndex]);
    }

    if (m_pchStackTypes[nDestIndex] == 5) {
        CExoString* pOldStr = (CExoString*)m_pStackNodes[nDestIndex];
        if (pOldStr) {
            delete pOldStr;
        }
    } else if (m_pchStackTypes[nDestIndex] >= 0x10 && m_pchStackTypes[nDestIndex] <= 0x19) {
        void* pOldStruct = (void*)m_pStackNodes[nDestIndex];
        if (pOldStruct) {
            m_pVM->m_pCmdImplementer->DestroyGameDefinedStructure(
                m_pchStackTypes[nDestIndex] - 0x10,
                pOldStruct
            );
        }
    }

    m_pchStackTypes[nDestIndex] = m_pchStackTypes[nSourceIndex];

    if (m_pchStackTypes[nSourceIndex] == 5) {
        CExoString* pSrcStr = (CExoString*)m_pStackNodes[nSourceIndex];
        CExoString* pNewStr = new CExoString();
        *pNewStr = *pSrcStr;
        m_pStackNodes[nDestIndex] = (int)pNewStr;
    } else if (m_pchStackTypes[nSourceIndex] >= 0x10 && m_pchStackTypes[nSourceIndex] <= 0x19) {
        m_pStackNodes[nDestIndex] = (int)m_pVM->m_pCmdImplementer->CopyGameDefinedStructure(
            m_pchStackTypes[nSourceIndex] - 0x10,
            (void*)m_pStackNodes[nSourceIndex]
        );
    } else {
        m_pStackNodes[nDestIndex] = m_pStackNodes[nSourceIndex];
    }
}
