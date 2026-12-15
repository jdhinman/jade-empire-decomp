// Function: je_res_00698fd0
// Address:  0x00698fd0 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:47:18.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00698fd0
/*
 * Notes:
 * CVMDebugger::FormatStackValue formats a single NWScript virtual machine runtime stack slot into a display string for the Aurora script debugger, dispatching on the first character of the type descriptor string.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CVMDebugger instance; +0x0 holds CVirtualMachine* m_pVM.
 * - hidden sret ([esp+0x28]): CExoString return value slot (constructed via copy ctor, tracked by hidden constructed flag at [esp+0x8] and EH state).
 * - nStackIndex ([esp+0x2c]): index into CVirtualMachine::m_pStackData (at m_pVM + 0x1a0).
 * - pTypeName ([esp+0x30]): const CExoString* naming the variable type.
 * 
 * Algorithm and Codegen:
 * 1. Initializes local CExoString sResult("{}"). If pTypeName->GetLength() == 0, returns sResult immediately.
 * 2. Reads pTypeName->CStr()[0] and formats sResult via variadic CExoString::Format:
 *    - 'i': integer ("%d")
 *    - 'f': float ("%f", promoted to double on stack via fld/fstp QWORD; taking int* pElem = &pVM->m_pStackData[nStackIndex] reproduces the lea eax, [edx+eax*4] instruction)
 *    - 'o': object ID ("%08x")
 *    - 's': quoted CExoString* ("%c%s%c" with '"' delimiters)
 * 3. Caching CVirtualMachine* pVM = m_pVM per branch causes MSVC to reuse ESI for pVM across all four branches.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* pszText);
    CExoString(const CExoString& sOther);
    ~CExoString();

    int GetLength() const;
    const char* CStr() const;
    void Format(const char* pszFormat, ...);
};

class CVirtualMachine {
public:
    unsigned char m_pad000[0x1a0];
    int* m_pStackData;
};

class CVMDebugger {
public:
    CVirtualMachine* m_pVM;

    CExoString FormatStackValue(int nStackIndex, const CExoString* pTypeName);
};

CExoString CVMDebugger::FormatStackValue(int nStackIndex, const CExoString* pTypeName) {
    CExoString sResult("{}");
    if (pTypeName->GetLength() == 0) {
        return sResult;
    }

    char cType = pTypeName->CStr()[0];
    if (cType == 'i') {
        CVirtualMachine* pVM = m_pVM;
        sResult.Format("%d", pVM->m_pStackData[nStackIndex]);
    } else if (cType == 'f') {
        CVirtualMachine* pVM = m_pVM;
        int* pElem = &pVM->m_pStackData[nStackIndex];
        sResult.Format("%f", *(float*)pElem);
    } else if (cType == 'o') {
        CVirtualMachine* pVM = m_pVM;
        sResult.Format("%08x", pVM->m_pStackData[nStackIndex]);
    } else if (cType == 's') {
        CVirtualMachine* pVM = m_pVM;
        sResult.Format("%c%s%c", '"', ((CExoString*)pVM->m_pStackData[nStackIndex])->CStr(), '"');
    }

    return sResult;
}
