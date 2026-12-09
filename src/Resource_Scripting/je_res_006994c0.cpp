// Function: je_res_006994c0
// Address:  0x006994c0 (644 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:45:38.010Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006994c0
/*
 * Notes:
 * CVirtualMachineDebuggerInstance::GenerateFunctionCallString (0x006994c0, 644 B) builds a human-readable call-stack frame description string (returning 12-byte CExoString by value via hidden sret pointer, __thiscall, 3 explicit int args nFuncIndex, nIP, nBasePtr -> ret 0x10).
 * 
 * Parameters & Key Offsets:
 * - `this` (CVirtualMachineDebuggerInstance): m_pFuncNames (+0x38, CExoString*), m_pFuncParamCounts (+0x44, int*), m_pFuncReturnTypes (+0x48, CExoString*), m_pFuncParamTypes (+0x4c, CExoString**), m_pVarStackOffsets (+0x5c, int*), m_pVarNames (+0x64, CExoString*), and m_pLineNumbers (+0x70, int*).
 * - Local stack frame (0x54 bytes + SEH): two named CExoString locals (sResult, sParams), a return-constructed guard flag, and compiler temporaries spanning 8 nested SEH unwind states (0..8).
 * 
 * Algorithm & Side Effects:
 * - Resolves the source line index via FindLineNumberFromIP(nIP, 0) and function stack base via FindFunctionStackStart(nFuncIndex, nIP).
 * - Iterates i = 0 .. m_pFuncParamCounts[nFuncIndex] - 1, resolving each parameter's variable index via FindLocalVariableIndex(nFuncIndex, i), computing its stack word index `(m_pVarStackOffsets[nVarIdx] >> 2) - (nFuncStart >> 2) + nBasePtr`, appending FormatVariableValue(...) to sParams, and appending ", " between arguments.
 * - If m_pFuncNames[nFuncIndex].MatchesPrefix("#", 1) == 1 (internal/synthetic entry point), formats sResult as "%s" with the function name alone; otherwise formats "%s %s(%s) at line %d" using FormatTypeName(&m_pFuncReturnTypes[nFuncIndex]), function name, formatted parameter list, and m_pLineNumbers[nLineIdx].
 * - Copy-constructs the hidden return value from sResult, destroys sParams and sResult, and returns the sret pointer.
 * 
 * Compiler Codegen Notes:
 * - Computing `int nStackLoc` before calling FormatVariableValue preserves the exact evaluation order and 0x54-byte frame layout.
 * - Relying on implicit `CExoString(const char*)` conversions for `", "` and `"#"` (rather than explicit constructor syntax) causes MSVC 7.1 to coalesce both temporaries into `[esp+0x34]`, matching all 195 instructions identically.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString(const char* szStr);
    CExoString(const CExoString& rOther);
    ~CExoString();

    CExoString& operator=(const CExoString& rOther);
    CExoString operator+(const CExoString& rOther) const;
    int MatchesPrefix(const CExoString& sSub, int nCount) const;
    const char* CStr() const;
    void __cdecl Format(const char* szFmt, ...);
};

struct CVirtualMachineDebuggerInstance {
    unsigned char m_pad00[0x38];
    CExoString* m_pFuncNames;        // +0x38
    unsigned char m_pad3c[0x08];
    int* m_pFuncParamCounts;         // +0x44
    CExoString* m_pFuncReturnTypes;  // +0x48
    CExoString** m_pFuncParamTypes;  // +0x4c
    unsigned char m_pad50[0x0c];
    int* m_pVarStackOffsets;         // +0x5c
    unsigned char m_pad60[0x04];
    CExoString* m_pVarNames;         // +0x64
    unsigned char m_pad68[0x08];
    int* m_pLineNumbers;             // +0x70

    int FindLineNumberFromIP(int nIP, int nFlag);
    int FindFunctionStackStart(int nFuncIndex, int nIP);
    int FindLocalVariableIndex(int nFuncIndex, int nParamIdx);
    CExoString FormatVariableValue(int nStackOffset, const CExoString* pVarName, const CExoString* pVarType);
    CExoString FormatTypeName(const CExoString* pType);
    CExoString GenerateFunctionCallString(int nFuncIndex, int nIP, int nBasePtr);
};

CExoString CVirtualMachineDebuggerInstance::GenerateFunctionCallString(int nFuncIndex, int nIP, int nBasePtr)
{
    int nLineIdx = FindLineNumberFromIP(nIP, 0);
    int nFuncStart = FindFunctionStackStart(nFuncIndex, nIP);
    CExoString sResult;
    CExoString sParams;

    int nParamCount = m_pFuncParamCounts[nFuncIndex];
    for (int i = 0; i < nParamCount; i++) {
        int nVarIdx = FindLocalVariableIndex(nFuncIndex, i);
        int nStackLoc = (m_pVarStackOffsets[nVarIdx] >> 2) - (nFuncStart >> 2) + nBasePtr;
        sParams = sParams + FormatVariableValue(
            nStackLoc,
            &m_pVarNames[nVarIdx],
            &m_pFuncParamTypes[nFuncIndex][i]);
        if (i < nParamCount - 1) {
            sParams = sParams + ", ";
        }
    }

    if (m_pFuncNames[nFuncIndex].MatchesPrefix("#", 1) == 1) {
        sResult.Format("%s", m_pFuncNames[nFuncIndex].CStr());
    } else {
        sResult.Format("%s %s(%s) at line %d",
            FormatTypeName(&m_pFuncReturnTypes[nFuncIndex]).CStr(),
            m_pFuncNames[nFuncIndex].CStr(),
            sParams.CStr(),
            m_pLineNumbers[nLineIdx]);
    }

    return sResult;
}
